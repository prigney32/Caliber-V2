#pragma once

#include "V2ApvtsParams.h"
#include "V2DSPContracts.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>
#include <juce_dsp/juce_dsp.h>
#include <algorithm>
#include <array>
#include <cmath>

namespace calibre::v2 {

enum class MatchMode : int {
    Off = 0,
    DynamicBias = 1,
    StaticTarget = 2
};

struct BandControlOutput {
    float dynamicGainDb  = 0.0f; // Envelope-driven cut/boost (clamped to Range)
    float matchOffsetDb  = 0.0f; // Blended spectral match offset
    float totalGainDb    = 0.0f; // Final target EQ gain offset for this band
    float envelopeDb     = -120.0f;
    bool  active         = false;
};

/**
 * Lock-free, allocation-free per-band detector & gain-computer helper.
 * Reads APVTS atomics (dynB1..dynB8, v2MatchBlend, v2MatchMode) and
 * SpectralMatchSnapshot::suggestedOffsetDb, then computes smoothed offsets.
 */
class DynamicEqHelper {
public:
    void prepare(double sampleRate,
                 float attackMs = 15.0f,
                 float releaseMs = 120.0f,
                 float offsetSlewMs = 60.0f) noexcept {
        sampleRate_ = sampleRate > 1000.0 ? sampleRate : 48000.0;
        attackCoeff_ = timeMsToCoeff(attackMs, sampleRate_);
        releaseCoeff_ = timeMsToCoeff(releaseMs, sampleRate_);
        offsetSlewCoeff_ = timeMsToCoeff(offsetSlewMs, sampleRate_);
        reset();
    }

    void reset() noexcept {
        envelopeDb_.fill(-120.0f);
        smoothedMatchDb_.fill(0.0f);
        smoothedGainDb_.fill(0.0f);
    }

    // Call once per audio block (or per sub-block) using pre-detected band RMS/peak levels.
    void computeBlock(const juce::AudioProcessorValueTreeState& apvts,
                      const SpectralMatchSnapshot& matchSnapshot,
                      const std::array<float, kNumDynBands>& bandInputDb,
                      int numSamplesInBlock,
                      std::array<BandControlOutput, kNumDynBands>& outBands) noexcept {
        const float blend01 = readFloat(apvts, params::kMatchBlendId, 0.0f) * 0.01f;
        const float clampedBlend = juce::jlimit(0.0f, 1.0f, blend01);
        const int modeInt = static_cast<int>(std::lround(readFloat(apvts, params::kMatchModeId, 0.0f)));
        const auto matchMode = static_cast<MatchMode>(juce::jlimit(0, 2, modeInt));

        const float blockAttack = powCoeff(attackCoeff_, numSamplesInBlock);
        const float blockRelease = powCoeff(releaseCoeff_, numSamplesInBlock);
        const float blockSlew = powCoeff(offsetSlewCoeff_, numSamplesInBlock);

        for (int b = 0; b < kNumDynBands; ++b) {
            const size_t idx = static_cast<size_t>(b);

            const bool enabled = readBool(apvts, params::dynBandParamId(b, "On"), false);
            const float threshDb = readFloat(apvts, params::dynBandParamId(b, "Thresh"), -18.0f);
            const float ratio = std::max(1.0f, readFloat(apvts, params::dynBandParamId(b, "Ratio"), 2.0f));
            const float rangeDb = std::abs(readFloat(apvts, params::dynBandParamId(b, "Range"), 6.0f));

            // 1. Envelope follower on band detector level (in dB)
            const float inputDb = bandInputDb[idx];
            const float envCoeff = (inputDb > envelopeDb_[idx]) ? blockAttack : blockRelease;
            envelopeDb_[idx] = inputDb + envCoeff * (envelopeDb_[idx] - inputDb);

            // 2. Dynamic gain computer (compression above threshold, scaled by range)
            float dynGainDb = 0.0f;
            if (enabled && rangeDb > 0.0f) {
                const float overDb = envelopeDb_[idx] - threshDb;
                if (overDb > 0.0f) {
                    const float compressedOverDb = overDb / ratio;
                    const float reductionDb = compressedOverDb - overDb; // <= 0
                    dynGainDb = juce::jlimit(-rangeDb, 0.0f, reductionDb);
                }
            }

            // 3. Spectral Matcher offset blend
            const float suggestedDb = matchSnapshot.suggestedOffsetDb[idx];
            float targetMatchDb = 0.0f;
            if (matchMode == MatchMode::StaticTarget) {
                targetMatchDb = suggestedDb * clampedBlend;
            } else if (matchMode == MatchMode::DynamicBias && enabled) {
                // Bias threshold/gain subtly when signal is active
                const float activity01 = juce::jlimit(0.0f, 1.0f, (envelopeDb_[idx] - threshDb) / 12.0f);
                targetMatchDb = suggestedDb * clampedBlend * activity01;
            }

            smoothedMatchDb_[idx] = targetMatchDb + blockSlew * (smoothedMatchDb_[idx] - targetMatchDb);

            // 4. Combine & slew final per-band EQ gain offset
            const float targetTotalDb = enabled ? (dynGainDb + smoothedMatchDb_[idx]) : 0.0f;
            smoothedGainDb_[idx] = targetTotalDb + blockSlew * (smoothedGainDb_[idx] - targetTotalDb);

            outBands[idx] = BandControlOutput {
                dynGainDb,
                smoothedMatchDb_[idx],
                smoothedGainDb_[idx],
                envelopeDb_[idx],
                enabled
            };
        }
    }

private:
    static float readFloat(const juce::AudioProcessorValueTreeState& apvts,
                           const juce::String& paramId,
                           float fallback) noexcept {
        if (auto* raw = apvts.getRawParameterValue(paramId))
            return raw->load(std::memory_order_relaxed);
        return fallback;
    }

    static bool readBool(const juce::AudioProcessorValueTreeState& apvts,
                         const juce::String& paramId,
                         bool fallback) noexcept {
        return readFloat(apvts, paramId, fallback ? 1.0f : 0.0f) >= 0.5f;
    }

    static double timeMsToCoeff(float timeMs, double sampleRate) noexcept {
        const double clampedMs = std::max(0.1, static_cast<double>(timeMs));
        return std::exp(-1.0 / (clampedMs * 0.001 * sampleRate));
    }

    static float powCoeff(double perSampleCoeff, int numSamples) noexcept {
        const int n = std::max(1, numSamples);
        return static_cast<float>(std::pow(perSampleCoeff, static_cast<double>(n)));
    }

    double sampleRate_ = 48000.0;
    double attackCoeff_ = 0.999;
    double releaseCoeff_ = 0.9999;
    double offsetSlewCoeff_ = 0.9998;

    std::array<float, kNumDynBands> envelopeDb_ {};
    std::array<float, kNumDynBands> smoothedMatchDb_ {};
    std::array<float, kNumDynBands> smoothedGainDb_ {};
};

struct BandDetectorBank {
    std::array<juce::dsp::StateVariableTPTFilter<float>, kNumDynBands> detectors {};
    double sampleRate = 48000.0;

    void prepare(double sr, const std::array<float, kNumDynBands>& freqsHz, float q = 1.1f) {
        sampleRate = sr > 1000.0 ? sr : 48000.0;
        juce::dsp::ProcessSpec spec { sampleRate, 1, 1 };
        for (int b = 0; b < kNumDynBands; ++b) {
            auto& f = detectors[static_cast<size_t>(b)];
            f.reset();
            f.prepare(spec);
            f.setType(juce::dsp::StateVariableTPTFilterType::bandpass);
            f.setResonance(q);
            f.setCutoffFrequency(juce::jlimit(20.0f, static_cast<float>(sampleRate * 0.45), freqsHz[static_cast<size_t>(b)]));
        }
    }

    void updateFrequencies(const std::array<float, kNumDynBands>& freqsHz) noexcept {
        const float nyquistGuard = static_cast<float>(sampleRate * 0.45);
        for (int b = 0; b < kNumDynBands; ++b) {
            detectors[static_cast<size_t>(b)].setCutoffFrequency(
                juce::jlimit(20.0f, nyquistGuard, freqsHz[static_cast<size_t>(b)]));
        }
    }

    void measureBlockDb(const juce::AudioBuffer<float>& buffer,
                        std::array<float, kNumDynBands>& outBandDb) noexcept {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        outBandDb.fill(-120.0f);
        if (numCh <= 0 || numSamples <= 0) return;

        std::array<double, kNumDynBands> sumSq {};
        const float invCh = numCh > 1 ? (1.0f / static_cast<float>(numCh)) : 1.0f;

        for (int i = 0; i < numSamples; ++i) {
            float mono = 0.0f;
            for (int ch = 0; ch < numCh; ++ch)
                mono += buffer.getReadPointer(ch)[i];
            mono *= invCh;

            for (int b = 0; b < kNumDynBands; ++b) {
                const float y = detectors[static_cast<size_t>(b)].processSample(0, mono);
                sumSq[static_cast<size_t>(b)] += static_cast<double>(y) * static_cast<double>(y);
            }
        }

        const double invN = 1.0 / static_cast<double>(numSamples);
        for (int b = 0; b < kNumDynBands; ++b) {
            const float rms = static_cast<float>(std::sqrt(sumSq[static_cast<size_t>(b)] * invN));
            outBandDb[static_cast<size_t>(b)] = juce::Decibels::gainToDecibels(rms, -120.0f);
        }
    }
};

} // namespace calibre::v2