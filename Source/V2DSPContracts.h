#pragma once
#include <array>
#include <atomic>
#include <cstdint>

namespace calibre::v2 {

inline constexpr int kNumDynBands      = 8;
inline constexpr int kNumSpectralBins  = 128; // Log-spaced 20 Hz - 20 kHz bins

enum class ScanMode : uint8_t { Idle = 0, Source = 1, Reference = 2 };

struct BandDynamicConfig {
    float freqHz        = 1000.0f;
    float q             = 1.0f;
    float thresholdDb   = -18.0f;
    float ratio         = 2.0f;
    float attackMs      = 15.0f;
    float releaseMs     = 120.0f;
    float rangeDb       = 6.0f;     // Max cut (-) or boost (+) dB
    float matchWeight   = 0.0f;     // 0..1 blend from Spectral Matcher
    bool  enabled       = false;
    bool  dynamicActive = false;
};

struct SpectralProfile {
    std::array<float, kNumSpectralBins> meanDb {};
    uint32_t frameCount = 0;
    uint32_t generation = 0;
    bool     valid      = false;
};

struct SpectralMatchSnapshot {
    std::array<float, kNumSpectralBins> sourceDb {};
    std::array<float, kNumSpectralBins> refDb {};
    std::array<float, kNumSpectralBins> deltaDb {};          // ref - source (clamped)
    std::array<float, kNumDynBands>     suggestedOffsetDb {};
    uint32_t version = 0;
    ScanMode activeScan = ScanMode::Idle;
    float    scanProgress = 0.0f; // 0..1
};

// Triple-buffer publisher for UI & DSP-offset snapshots (wait-free reads)
template <typename T>
class TripleBuffer {
public:
    void publish(const T& value) noexcept {
        const int writeIdx = nextWriteIndex();
        slots_[writeIdx] = value;
        const int prev = publishedIdx_.exchange(writeIdx, std::memory_order_acq_rel);
        spareIdx_.store(prev, std::memory_order_release);
    }

    const T& acquireLatest() const noexcept {
        const int idx = publishedIdx_.load(std::memory_order_acquire);
        return slots_[idx];
    }

private:
    int nextWriteIndex() noexcept {
        const int pub = publishedIdx_.load(std::memory_order_acquire);
        const int spr = spareIdx_.load(std::memory_order_acquire);
        for (int i = 0; i < 3; ++i) {
            if (i != pub && i != spr) return i;
        }
        return (pub + 1) % 3;
    }

    std::array<T, 3> slots_ {};
    std::atomic<int> publishedIdx_ { 0 };
    std::atomic<int> spareIdx_     { 1 };
};

} // namespace calibre::v2