#pragma once

#include "V2DSPContracts.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <juce_dsp/juce_dsp.h>
#include <algorithm>
#include <array>
#include <cmath>

namespace calibre::v2 {

/**
 * Lock-free audio-tap + background STFT/spectral-match worker for Caliber V2.
 *
 * Audio thread: calls pushAudioSamples() (wait-free, zero allocations).
 * Worker thread: drains AbstractFifo, accumulates Source/Reference profiles,
 * computes smoothed dB deltas and Dynamic EQ band suggestions, and publishes
 * snapshots via TripleBuffer.
 */
class DynamicScanWorker : private juce::Thread {
public:
    static constexpr int kFftOrder      = 12; // 4096-point FFT
    static constexpr int kFftSize       = 1 << kFftOrder;
    static constexpr int kHopSize       = 1024; // 75% overlap
    static constexpr int kRingCapacity  = 65536;

    DynamicScanWorker()
        : juce::Thread("CaliberV2ScanWorker"),
          fifo_(kRingCapacity),
          fft_(kFftOrder),
          window_(static_cast<size_t>(kFftSize), juce::dsp::WindowingFunction<float>::hann) {
        initLogBinEdges();
        resetProfiles();
    }

    ~DynamicScanWorker() override {
        stopThread(2000);
    }

    void prepare(double sampleRate, int targetScanFrames = 128) {
        sampleRate_.store(sampleRate > 1000.0 ? sampleRate : 48000.0, std::memory_order_release);
        targetScanFrames_.store(std::max(16, targetScanFrames), std::memory_order_release);

        fifo_.reset();
        ringBuffer_.setSize(1, kRingCapacity, false, true, false);
        hopWritePos_ = 0;
        std::fill(fifoAccum_.begin(), fifoAccum_.end(), 0.0f);

        if (!isThreadRunning())
            startThread(juce::Thread::Priority::normal);
    }

    void startScan(ScanMode mode, bool resetProfile = false) {
        if (resetProfile) {
            if (mode == ScanMode::Source) {
                sourceProfile_ = {};
                sourceFrameCount_.store(0, std::memory_order_release);
            } else if (mode == ScanMode::Reference) {
                refProfile_ = {};
                refFrameCount_.store(0, std::memory_order_release);
            }
        }
        scanMode_.store(mode, std::memory_order_release);
        notify();
    }

    void stopScan() {
        scanMode_.store(ScanMode::Idle, std::memory_order_release);
        publishSnapshot();
    }

    void resetProfiles() {
        sourceProfile_ = {};
        refProfile_ = {};
        sourceFrameCount_.store(0, std::memory_order_release);
        refFrameCount_.store(0, std::memory_order_release);
        snapshotVersion_.store(0, std::memory_order_release);
        publishSnapshot();
    }

    void setBandFrequencies(const std::array<float, kNumDynBands>& freqsHz) noexcept {
        for (int i = 0; i < kNumDynBands; ++i)
            bandFreqsHz_[static_cast<size_t>(i)].store(freqsHz[static_cast<size_t>(i)], std::memory_order_relaxed);
    }

    // Audio-thread safe: downmixes stereo to mono scratch and pushes to FIFO.
    void pushAudioSamples(const juce::AudioBuffer<float>& buffer) noexcept {
        const auto mode = scanMode_.load(std::memory_order_acquire);
        if (mode == ScanMode::Idle)
            return;

        const int numSamples = buffer.getNumSamples();
        const int numCh = buffer.getNumChannels();
        if (numSamples <= 0 || numCh <= 0 || ringBuffer_.getNumSamples() < kRingCapacity)
            return;

        auto* dst = ringBuffer_.getWritePointer(0);
        const float* ch0 = buffer.getReadPointer(0);
        const float* ch1 = numCh > 1 ? buffer.getReadPointer(1) : nullptr;

        auto writeScope = fifo_.write(numSamples);
        const float invCh = ch1 != nullptr ? 0.5f : 1.0f;

        if (writeScope.blockSize1 > 0) {
            for (int i = 0; i < writeScope.blockSize1; ++i) {
                const float s = ch1 != nullptr ? (ch0[i] + ch1[i]) * invCh : ch0[i];
                dst[writeScope.startIndex1 + i] = s;
            }
        }
        if (writeScope.blockSize2 > 0) {
            for (int i = 0; i < writeScope.blockSize2; ++i) {
                const int srcIdx = writeScope.blockSize1 + i;
                const float s = ch1 != nullptr ? (ch0[srcIdx] + ch1[srcIdx]) * invCh : ch0[srcIdx];
                dst[writeScope.startIndex2 + i] = s;
            }
        }

        notify();
    }

    const SpectralMatchSnapshot& getLatestSnapshot() const noexcept {
        return snapshots_.acquireLatest();
    }

    bool hasValidSourceProfile() const noexcept { return sourceProfile_.valid; }
    bool hasValidRefProfile() const noexcept    { return refProfile_.valid; }

    void ingestReferenceBufferDirect(const juce::AudioBuffer<float>& refBuf, double refSr) {
        const int numCh = refBuf.getNumChannels();
        const int total = refBuf.getNumSamples();
        if (numCh <= 0 || total < kFftSize) return;

        scanMode_.store(ScanMode::Idle, std::memory_order_release);
        const double prevSr = sampleRate_.load(std::memory_order_acquire);
        if (refSr > 1000.0) sampleRate_.store(refSr, std::memory_order_release);

        refProfile_ = {};
        refFrameCount_.store(0, std::memory_order_release);

        std::array<float, kFftSize * 2> fftData {};
        std::array<float, kFftSize> frameBuf {};
        const float* ch0 = refBuf.getReadPointer(0);
        const float* ch1 = numCh > 1 ? refBuf.getReadPointer(1) : nullptr;
        const int stride = std::max(kHopSize, total / 96);

        for (int pos = 0; pos + kFftSize <= total; pos += stride) {
            double sumSq = 0.0;
            for (int i = 0; i < kFftSize; ++i) {
                const float s = ch1 != nullptr ? 0.5f * (ch0[pos + i] + ch1[pos + i]) : ch0[pos + i];
                frameBuf[static_cast<size_t>(i)] = s;
                sumSq += static_cast<double>(s) * static_cast<double>(s);
            }
            const float rmsDb = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSq / kFftSize)), -120.0f);
            if (rmsDb < -65.0f) continue;

            std::fill(fftData.begin(), fftData.end(), 0.0f);
            std::memcpy(fftData.data(), frameBuf.data(), kFftSize * sizeof(float));
            window_.multiplyWithWindowingTable(fftData.data(), kFftSize);
            fft_.performFrequencyOnlyForwardTransform(fftData.data());

            std::array<float, kNumSpectralBins> binDb {};
            mapFftToLogBins(fftData.data(), binDb);
            accumulateProfile(refProfile_, refFrameCount_, binDb);
        }

        sampleRate_.store(prevSr, std::memory_order_release);
        publishSnapshot();
    }

private:
    void run() override {
        std::array<float, kFftSize * 2> fftData {};
        std::array<float, kFftSize> ringFrame {};

        while (!threadShouldExit()) {
            const int available = fifo_.getNumReady();
            if (available <= 0) {
                wait(25);
                continue;
            }

            const auto mode = scanMode_.load(std::memory_order_acquire);
            if (mode == ScanMode::Idle) {
                // Drain stale audio so resuming starts on fresh material
                auto readScope = fifo_.read(available);
                juce::ignoreUnused(readScope);
                continue;
            }

            const auto* src = ringBuffer_.getReadPointer(0);
            auto readScope = fifo_.read(available);

            auto consumeSpan = [&](int start, int count) {
                for (int i = 0; i < count; ++i) {
                    fifoAccum_[static_cast<size_t>(hopWritePos_++)] = src[start + i];
                    if (hopWritePos_ >= kHopSize) {
                        hopWritePos_ = 0;
                        shiftAndRunFft(fifoAccum_.data(), kHopSize, fftData, ringFrame, mode);
                    }
                }
            };

            if (readScope.blockSize1 > 0) consumeSpan(readScope.startIndex1, readScope.blockSize1);
            if (readScope.blockSize2 > 0) consumeSpan(readScope.startIndex2, readScope.blockSize2);

            publishSnapshot();
        }
    }

    void shiftAndRunFft(const float* hopSamples, int count,
                        std::array<float, kFftSize * 2>& fftData,
                        std::array<float, kFftSize>& frameBuf,
                        ScanMode mode) {
        const int keep = kFftSize - count;
        std::memmove(frameBuf.data(), frameBuf.data() + count, static_cast<size_t>(keep) * sizeof(float));
        std::memcpy(frameBuf.data() + keep, hopSamples, static_cast<size_t>(count) * sizeof(float));

        // Skip near-silent frames to avoid skewing spectral averages
        double sumSq = 0.0;
        for (int i = 0; i < kFftSize; ++i)
            sumSq += static_cast<double>(frameBuf[static_cast<size_t>(i)]) * frameBuf[static_cast<size_t>(i)];
        const float rmsDb = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSq / kFftSize)), -120.0f);
        if (rmsDb < -68.0f)
            return;

        std::fill(fftData.begin(), fftData.end(), 0.0f);
        std::memcpy(fftData.data(), frameBuf.data(), kFftSize * sizeof(float));
        window_.multiplyWithWindowingTable(fftData.data(), kFftSize);
        fft_.performFrequencyOnlyForwardTransform(fftData.data());

        std::array<float, kNumSpectralBins> binDb {};
        mapFftToLogBins(fftData.data(), binDb);

        if (mode == ScanMode::Source) {
            accumulateProfile(sourceProfile_, sourceFrameCount_, binDb);
        } else if (mode == ScanMode::Reference) {
            accumulateProfile(refProfile_, refFrameCount_, binDb);
        }

        const int target = targetScanFrames_.load(std::memory_order_acquire);
        const uint32_t currentFrames = (mode == ScanMode::Source)
            ? sourceFrameCount_.load(std::memory_order_acquire)
            : refFrameCount_.load(std::memory_order_acquire);

        if (currentFrames >= static_cast<uint32_t>(target)) {
            scanMode_.store(ScanMode::Idle, std::memory_order_release);
        }
    }

    void initLogBinEdges() {
        constexpr float fMin = 20.0f;
        constexpr float fMax = 20000.0f;
        const float ratio = static_cast<float>(std::pow(static_cast<double>(fMax / fMin), 1.0 / static_cast<double>(kNumSpectralBins)));
        for (int b = 0; b <= kNumSpectralBins; ++b)
            binEdgesHz_[static_cast<size_t>(b)] = static_cast<float>(fMin * std::pow(ratio, static_cast<float>(b)));
    }

    void mapFftToLogBins(const float* magnitudes, std::array<float, kNumSpectralBins>& outDb) const {
        const float sr = static_cast<float>(sampleRate_.load(std::memory_order_acquire));
        const float binHz = sr / static_cast<float>(kFftSize);
        constexpr int nyquistBin = kFftSize / 2;

        for (int b = 0; b < kNumSpectralBins; ++b) {
            const float loHz = binEdgesHz_[static_cast<size_t>(b)];
            const float hiHz = binEdgesHz_[static_cast<size_t>(b + 1)];
            const int loIdx = juce::jlimit(1, nyquistBin, static_cast<int>(std::floor(loHz / binHz)));
            const int hiIdx = juce::jlimit(loIdx, nyquistBin, static_cast<int>(std::ceil(hiHz / binHz)));

            double acc = 0.0;
            int cnt = 0;
            for (int k = loIdx; k <= hiIdx; ++k) {
                const float mag = magnitudes[k];
                acc += static_cast<double>(mag) * static_cast<double>(mag);
                ++cnt;
            }
            const float avgMag = cnt > 0 ? static_cast<float>(std::sqrt(acc / cnt)) : 0.0f;
            outDb[static_cast<size_t>(b)] = juce::Decibels::gainToDecibels(avgMag, -120.0f);
        }
    }

    static void accumulateProfile(SpectralProfile& profile, std::atomic<uint32_t>& counter,
                                  const std::array<float, kNumSpectralBins>& frameDb) {
        const uint32_t n = profile.frameCount + 1;
        const float invN = 1.0f / static_cast<float>(n);
        for (int b = 0; b < kNumSpectralBins; ++b) {
            const size_t idx = static_cast<size_t>(b);
            profile.meanDb[idx] += (frameDb[idx] - profile.meanDb[idx]) * invN;
        }
        profile.frameCount = n;
        profile.generation += 1;
        profile.valid = true;
        counter.store(n, std::memory_order_release);
    }

    void publishSnapshot() {
        SpectralMatchSnapshot snap {};
        snap.sourceDb = sourceProfile_.meanDb;
        snap.refDb = refProfile_.meanDb;
        snap.activeScan = scanMode_.load(std::memory_order_acquire);
        snap.version = ++snapshotVersion_;

        const int target = std::max(1, targetScanFrames_.load(std::memory_order_acquire));
        const uint32_t activeCount = (snap.activeScan == ScanMode::Reference)
            ? refFrameCount_.load(std::memory_order_acquire)
            : sourceFrameCount_.load(std::memory_order_acquire);
        snap.scanProgress = juce::jlimit(0.0f, 1.0f, static_cast<float>(activeCount) / static_cast<float>(target));

        if (sourceProfile_.valid && refProfile_.valid) {
            // Slope-normalized delta (match median tilt so level differences don't dominate)
            double sumDiff = 0.0;
            for (int b = 0; b < kNumSpectralBins; ++b) {
                const size_t idx = static_cast<size_t>(b);
                snap.deltaDb[idx] = snap.refDb[idx] - snap.sourceDb[idx];
                sumDiff += snap.deltaDb[idx];
            }
            const float meanTilt = static_cast<float>(sumDiff / static_cast<double>(kNumSpectralBins));

            // Smooth delta across +/-2 bins and clamp to [-12, +12] dB
            std::array<float, kNumSpectralBins> smoothed {};
            for (int b = 0; b < kNumSpectralBins; ++b) {
                float acc = 0.0f;
                int cnt = 0;
                for (int d = -2; d <= 2; ++d) {
                    const int k = b + d;
                    if (k >= 0 && k < kNumSpectralBins) {
                        acc += juce::jlimit(-12.0f, 12.0f, snap.deltaDb[static_cast<size_t>(k)] - meanTilt);
                        ++cnt;
                    }
                }
                smoothed[static_cast<size_t>(b)] = cnt > 0 ? acc / static_cast<float>(cnt) : 0.0f;
            }
            snap.deltaDb = smoothed;

            // Project delta across a 1/2-octave musical window around each EQ band (prevents single-bin high-end skew!)
            const float sr = static_cast<float>(sampleRate_.load(std::memory_order_acquire));
            const float nyquist = sr * 0.5f;
            for (int band = 0; band < kNumDynBands; ++band) {
                const float rawHz = bandFreqsHz_[static_cast<size_t>(band)].load(std::memory_order_relaxed);
                const float fHz = juce::jlimit(25.0f, nyquist * 0.92f, rawHz > 15.0f ? rawHz : 1000.0f);
                const int centerBin = findNearestBin(fHz);
                const int loBin = std::max(0, centerBin - 5);
                const int hiBin = std::min(kNumSpectralBins - 1, centerBin + 5);
                float sumW = 0.0f, sumVal = 0.0f;
                for (int k = loBin; k <= hiBin; ++k) {
                    const float w = 1.0f / (1.0f + static_cast<float>(std::abs(k - centerBin)) * 0.45f);
                    sumVal += smoothed[static_cast<size_t>(k)] * w;
                    sumW   += w;
                }
                const float avgDelta = (sumW > 0.0f) ? (sumVal / sumW) : smoothed[static_cast<size_t>(centerBin)];
                snap.suggestedOffsetDb[static_cast<size_t>(band)] = juce::jlimit(-9.0f, 9.0f, avgDelta);
            }
        }
        else if (sourceProfile_.valid && !refProfile_.valid) {
            // Even before Scan Ref is clicked, expose a balanced pink-reference (-4.5 dB/oct) mastering delta so Apply & Blend work right away!
            std::array<float, kNumSpectralBins> pinkDelta {};
            double sumDiff = 0.0;
            for (int b = 0; b < kNumSpectralBins; ++b) {
                const size_t idx = static_cast<size_t>(b);
                const float centerHz = 0.5f * (binEdgesHz_[idx] + binEdgesHz_[idx + 1]);
                const float targetPinkDb = -26.0f - 4.5f * std::log2(std::max(20.0f, centerHz) / 250.0f);
                pinkDelta[idx] = targetPinkDb - snap.sourceDb[idx];
                sumDiff += pinkDelta[idx];
            }
            const float meanOffset = static_cast<float>(sumDiff / static_cast<double>(kNumSpectralBins));
            for (int band = 0; band < kNumDynBands; ++band) {
                const float rawHz = bandFreqsHz_[static_cast<size_t>(band)].load(std::memory_order_relaxed);
                const float fHz = juce::jlimit(25.0f, 18000.0f, rawHz > 15.0f ? rawHz : 1000.0f);
                const int centerBin = findNearestBin(fHz);
                const int loBin = std::max(0, centerBin - 5);
                const int hiBin = std::min(kNumSpectralBins - 1, centerBin + 5);
                float acc = 0.0f; int cnt = 0;
                for (int k = loBin; k <= hiBin; ++k) {
                    acc += juce::jlimit(-9.0f, 9.0f, pinkDelta[static_cast<size_t>(k)] - meanOffset);
                    ++cnt;
                }
                snap.suggestedOffsetDb[static_cast<size_t>(band)] = cnt > 0 ? (acc / static_cast<float>(cnt)) : 0.0f;
            }
        }

        snapshots_.publish(snap);
    }

    int findNearestBin(float freqHz) const noexcept {
        int best = 0;
        float bestDist = 1e9f;
        for (int b = 0; b < kNumSpectralBins; ++b) {
            const float center = 0.5f * (binEdgesHz_[static_cast<size_t>(b)] + binEdgesHz_[static_cast<size_t>(b + 1)]);
            const float dist = std::abs(std::log2(std::max(1.0f, center) / std::max(1.0f, freqHz)));
            if (dist < bestDist) {
                bestDist = dist;
                best = b;
            }
        }
        return best;
    }

    juce::AbstractFifo fifo_;
    juce::AudioBuffer<float> ringBuffer_;
    std::array<float, kHopSize> fifoAccum_ {};
    int hopWritePos_ = 0;

    juce::dsp::FFT fft_;
    juce::dsp::WindowingFunction<float> window_;

    std::array<float, kNumSpectralBins + 1> binEdgesHz_ {};
    std::array<std::atomic<float>, kNumDynBands> bandFreqsHz_ {};

    SpectralProfile sourceProfile_ {};
    SpectralProfile refProfile_ {};
    std::atomic<uint32_t> sourceFrameCount_ { 0 };
    std::atomic<uint32_t> refFrameCount_    { 0 };

    std::atomic<double>   sampleRate_       { 48000.0 };
    std::atomic<int>      targetScanFrames_ { 128 };
    std::atomic<ScanMode> scanMode_         { ScanMode::Idle };
    std::atomic<uint32_t> snapshotVersion_  { 0 };

    TripleBuffer<SpectralMatchSnapshot> snapshots_;
};

} // namespace calibre::v2