#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <vector>
#include "V2DSPContracts.h"
#include "V2DynamicScanWorker.h"
#include "V2ApvtsParams.h"
#include "V2DynamicEqHelper.h"

class CaliberV2AudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumEqBands    = 7;
    static constexpr int kScopeRingSize = 4096;

    calibre::v2::DynamicScanWorker scanWorker;
    calibre::v2::DynamicEqHelper dynamicEqHelper;
    calibre::v2::BandDetectorBank v2BandDetectors;
    void syncScanWorkerBandFrequencies() noexcept;
    void startV2Scan(calibre::v2::ScanMode mode, bool resetProfile = false) noexcept;
    void stopV2Scan(calibre::v2::ScanMode mode) noexcept;
    void resetV2Profiles() noexcept;
    void applyV2MatchToEq(bool autoArmIfOff = true);
    float getEffectiveEqBandGainDb(int bandIndex) const noexcept;
    bool v2MatchAppliedActive = false;
    static constexpr int kFftOrder      = 11; // 2048-point FFT
    static constexpr int kFftSize       = 1 << kFftOrder;

    struct EqModulePreset
    {
        const char* category;
        const char* name;
        bool enabled;
        bool hpEnabled;
        float hpFreq;
        std::array<float, kNumEqBands> freqs;
        std::array<float, kNumEqBands> gains;
        std::array<float, kNumEqBands> qs;
        std::array<int, kNumEqBands>   types; // 0=LowShelf, 1=Bell, 2=HighShelf
    };

    struct CompModulePreset
    {
        const char* category;
        const char* name;
        bool enabled;
        float thresh, ratio, attack, release, knee, makeup, mix;
    };

    struct SatModulePreset
    {
        const char* category;
        const char* name;
        bool enabled;
        int mode;
        float drive, tone, mix;
    };

    struct ImgModulePreset
    {
        const char* category;
        const char* name;
        bool enabled;
        float width;
        bool monoMakerOn;
        float monoMakerFreq, sideTilt;
    };

    struct LimModulePreset
    {
        const char* category;
        const char* name;
        bool enabled;
        float drive, ceiling, release;
    };

    struct GlobalPresetSpec
    {
        const char* category;
        const char* name;
        float targetLufs;
        EqModulePreset eq;
        CompModulePreset comp;
        SatModulePreset sat;
        ImgModulePreset img;
        LimModulePreset lim;
    };

    struct LoudnessTargetSpec
    {
        const char* name;
        const char* shortName;
        float targetLufs;
        float maxTruePeak;
        float toleranceLufs;
        const char* notes;
    };

    static const std::array<EqModulePreset, 120>&    getEqPresets();
    static const std::array<CompModulePreset, 120>&  getCompPresets();
    static const std::array<SatModulePreset, 120>&   getSatPresets();
    static const std::array<ImgModulePreset, 120>&   getImgPresets();
    static const std::array<LimModulePreset, 120>&   getLimPresets();
    static const std::array<GlobalPresetSpec, 120>&  getFactoryPresets();
    static const std::array<LoudnessTargetSpec, 5>& getLoudnessTargets();

    static juce::String eqParamId(int bandIndex, const char* suffix);

    CaliberV2AudioProcessor();
    ~CaliberV2AudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    bool supportsDoublePrecisionProcessing() const override { return true; }
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlock(juce::AudioBuffer<double>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return static_cast<int>(getFactoryPresets().size()); }
    int getCurrentProgram() override { return activePresetIndex.load(); }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;
    bool savePresetToFile(const juce::File& file);
    bool loadPresetFromFile(const juce::File& file);

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Global & Per-Module Presets (1-5), A/B Compare, Meter Reset
    struct V2DynBandSpec
    {
        bool  enabled  = false;
        float threshDb = -18.0f;
        float ratio    = 2.0f;
        float rangeDb  = 0.0f;
    };

    struct V2PresetOverlay
    {
        std::array<V2DynBandSpec, calibre::v2::kNumDynBands> bands {};
        bool  resetMatchApply = true;
        float matchBlendPct   = 0.0f;
        int   matchModeIndex  = 0;
    };

    static V2PresetOverlay makeVocalV2Overlay();
    static V2PresetOverlay makeDrumsV2Overlay();
    static V2PresetOverlay makeMasteringV2Overlay();
    static V2PresetOverlay v2OverlayForPresetIndex(int index);
    void applyV2PresetOverlay(const V2PresetOverlay& v2);
    void applyFactoryPreset(int index);
    void applyEqPreset(int index);
    void applyCompPreset(int index);
    void applySatPreset(int index);
    void applyImgPreset(int index);
    void applyLimPreset(int index);
    void flattenEqBands();

    void selectSlot(int slotIndex); // 0 = A, 1 = B
    void copyActiveSlotToOther();
    int  getActiveSlot() const { return activeSlot; }
    void resetMeters();

    // Audition & Reference Track Engine
    void setAuditionPlaying(bool shouldPlay) { auditionPlaying.store(shouldPlay); }
    bool isAuditionPlaying() const { return auditionPlaying.load(); }
    void setReferenceListen(bool listenToRef) { referenceListen.store(listenToRef); }
    bool isReferenceListen() const { return referenceListen.load(); }
    void useBuiltInReferenceMix();
    bool loadReferenceAudioFile(const juce::File& file);
    juce::String getActiveSourceName() const;

    void setLiveInputEnabled(bool shouldMonitor) noexcept
    {
        liveInputEnabled.store(shouldMonitor);
        if (shouldMonitor) auditionPlaying.store(false);
    }
    bool isLiveInputEnabled() const noexcept { return liveInputEnabled.load(); }
    float getAuditionNormalizedPosition() const;
    void  setAuditionNormalizedPosition(float normPos);
    double getAuditionCurrentSeconds() const;
    double getAuditionTotalSeconds() const;
    bool exportProcessedWav(const juce::File& outFile, juce::String& errorOut);
    std::atomic<bool> scanActiveEnabled { false };

    // Lock-free snapshots for Spectrum Analyzer & Vectorscope UI
    void copyLatestScopeSamples(float* preMonoOut, float* postMonoOut,
                                float* postLOut, float* postROut, int count,
                                float* refMonoOut = nullptr) const;

    double getLastSampleRate() const { return currentSampleRate.load(); }

    juce::AudioProcessorValueTreeState apvts;

    // Real-time atomic telemetry
    std::atomic<float> meterPeakL         { -96.0f };
    std::atomic<float> meterPeakR         { -96.0f };
    std::atomic<float> meterRmsL          { -96.0f };
    std::atomic<float> meterRmsR          { -96.0f };
    double dcR_xL = 0.0, dcR_yL = 0.0, dcR_xR = 0.0, dcR_yR = 0.0;
    // Track Print V1 (8-band adaptive mastering scanner)
    void startOrStopTrackPrintScan();
    void finalizeTrackPrintScan();
    void applyTrackPrintToEq();
    void captureBaseEqGains();
    std::array<float, 7> basePresetEqGainDb {{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }};
    bool saveTrackPrintToFile(const juce::File& file) const;
    bool loadTrackPrintFromFile(const juce::File& file);
    std::atomic<bool>  trackPrintScanning { false };
    std::atomic<bool>  trackPrintValid    { false };
    std::atomic<bool>  pendingTrackPrintApply { false };
    std::atomic<float> trackPrintProgress { 0.0f };
        std::atomic<int>   trackPrintScanMode { 0 }; // 0=6s, 1=12s, 2=Max (Full Track)
    std::atomic<bool>  liveAutoEnabled    { false };
    double lastLiveSr = 0.0;
    int    liveSamplesAccum = 0;
    double liveSumSqL = 0.0, liveSumSqR = 0.0, liveSumLR = 0.0;
    double liveMidSq  = 0.0, liveSideSq = 0.0;
    float  livePeakLin = 0.0f;
    std::array<double, 8> liveBandSum {{ 0.0 }};
    std::array<juce::dsp::IIR::Filter<float>, 8> liveBandPass;
    std::array<float, 8> liveSmoothOffsetDb {{ 0.0f }};
    float  liveSmoothCompThresh = -12.0f, liveSmoothCompRatio = 2.0f, liveSmoothCompMix = 65.0f;
    float  liveSmoothSatDrive = 10.0f, liveSmoothSatMix = 20.0f;
    float  liveSmoothImgWidth = 100.0f, liveSmoothMonoHz = 95.0f, liveSmoothSideTilt = 0.0f;
    float  liveSmoothLimDrive = 2.0f;
    std::atomic<float> trackPrintMatchAmt { 0.6f }; // 0.0 - 1.0 (default 60%)
    std::array<float, 8> trackPrintMixNorm {};
    std::atomic<int>   trackPrintZoneIdx { 0 };
    void recomputeTrackPrintForZone(int zoneIdx);
    std::array<float, 8> trackPrintOffsetDb {{ 0.0f }};
    std::array<std::atomic<float>, calibre::v2::kNumDynBands> v2DynGainDb {};
    std::array<double, 8> tpBandSum {{ 0.0 }};
    std::array<juce::dsp::IIR::Filter<float>, 8> tpBandPass;
        int tpSamplesAccum = 0;
    double tpSumSqL = 0.0, tpSumSqR = 0.0, tpSumLR = 0.0;
    double tpMidSq = 0.0, tpSideSq = 0.0;
    float  tpPeakLin = 0.0f;

    std::atomic<float> meterTruePeakMax   { -96.0f };
    std::atomic<float> meterMomentaryLufs { -70.0f };
    std::atomic<float> meterShortTermLufs { -70.0f };
    std::atomic<float> meterIntegratedLufs{ -70.0f };
    std::atomic<float> meterDynamicRange  { 0.0f };
    std::atomic<float> meterLraLu         { 0.0f };
    std::atomic<float> meterCompGr        { 0.0f };
    std::atomic<float> meterLimGr         { 0.0f };
    std::atomic<float> meterPhaseCorr     { 1.0f };
    std::atomic<float> meterAutoGainDb    { 0.0f };
    std::atomic<int>   meterClipCount     { 0 };

    std::atomic<int>   activeTargetIndex  { 0 };
    std::atomic<int>   activePresetIndex  { 0 };
    std::atomic<int>   tonalZoneIndex     { 0 }; // 0=Off, 1=Modern Pop/Rock, 2=Hip-Hop/EDM, 3=Acoustic/Jazz, 4=Broadcast

    // Persisted UI & Track Print state (survives VST3 window close & DAW reload)
    std::atomic<int>   uiActiveView       { 0 };
    std::atomic<int>   uiSelectedEqBand   { 1 };
    std::atomic<int>   uiEditorWidth      { 1360 };
    std::atomic<int>   uiEditorHeight     { 865 };
    std::atomic<int>   uiBgMode           { 0 }; // 0..5=Chassis finishes, 6=Custom file
    std::atomic<int>   uiMonitorMode      { 0 }; // 0=Stereo, 1=Mid, 2=Side
    std::atomic<bool>  uiShowPreSpectrum  { true };
    juce::String       uiBgImagePath;
    std::atomic<int>   uiEqPresetId       { 0 };
    std::atomic<int>   uiCompPresetId     { 0 };
    std::atomic<int>   uiSatPresetId      { 0 };
    std::atomic<int>   uiImgPresetId      { 0 };
    std::atomic<int>   uiLimPresetId      { 0 };

private:
    // 64-bit Double-Precision Transposed Direct Form II Biquad (eliminates low-end quantization noise)
    struct Biquad64
    {
        double b0 = 1.0, b1 = 0.0, b2 = 0.0, a1 = 0.0, a2 = 0.0;
        double z1L = 0.0, z2L = 0.0, z1R = 0.0, z2R = 0.0;

        void reset() noexcept { z1L = z2L = z1R = z2R = 0.0; }

        void setFromJuceCoeffs(const juce::dsp::IIR::Coefficients<float>& c) noexcept
        {
            const auto* raw = c.getRawCoefficients();
            b0 = static_cast<double>(raw[0]);
            b1 = static_cast<double>(raw[1]);
            b2 = static_cast<double>(raw[2]);
            a1 = static_cast<double>(raw[3]);
            a2 = static_cast<double>(raw[4]);
        }

        // Zero-allocation true 64-bit double-precision RBJ cookbook setters (RT-safe!)
        void setHighPass64(double sr, double freq, double q = 0.7071067811865476) noexcept
        {
            const double safeSr = std::max(8000.0, sr);
            const double f = juce::jlimit(10.0, safeSr * 0.47, freq);
            const double w0 = juce::MathConstants<double>::twoPi * f / safeSr;
            const double cw = std::cos(w0);
            const double sw = std::sin(w0);
            const double alpha = sw / (2.0 * std::max(0.1, q));
            const double invA0 = 1.0 / (1.0 + alpha);
            b0 = ((1.0 + cw) * 0.5) * invA0;
            b1 = (-(1.0 + cw)) * invA0;
            b2 = b0;
            a1 = (-2.0 * cw) * invA0;
            a2 = (1.0 - alpha) * invA0;
        }

        void setBandPass64(double sr, double freq, double q = 1.0) noexcept
        {
            const double safeSr = std::max(8000.0, sr);
            const double f = juce::jlimit(10.0, safeSr * 0.47, freq);
            const double w0 = juce::MathConstants<double>::twoPi * f / safeSr;
            const double cw = std::cos(w0);
            const double sw = std::sin(w0);
            const double alpha = sw / (2.0 * std::max(0.1, q));
            const double invA0 = 1.0 / (1.0 + alpha);
            b0 = alpha * invA0;
            b1 = 0.0;
            b2 = -b0;
            a1 = (-2.0 * cw) * invA0;
            a2 = (1.0 - alpha) * invA0;
        }

        void setPeaking64(double sr, double freq, double q, double gainLin) noexcept
        {
            const double safeSr = std::max(8000.0, sr);
            const double f = juce::jlimit(10.0, safeSr * 0.47, freq);
            const double A = std::sqrt(std::max(1e-6, gainLin));
            const double w0 = juce::MathConstants<double>::twoPi * f / safeSr;
            const double cw = std::cos(w0);
            const double sw = std::sin(w0);
            const double alpha = sw / (2.0 * std::max(0.1, q));
            const double invA0 = 1.0 / (1.0 + alpha / A);
            b0 = (1.0 + alpha * A) * invA0;
            b1 = (-2.0 * cw) * invA0;
            b2 = (1.0 - alpha * A) * invA0;
            a1 = b1;
            a2 = (1.0 - alpha / A) * invA0;
        }

        void setLowShelf64(double sr, double freq, double q, double gainLin) noexcept
        {
            const double safeSr = std::max(8000.0, sr);
            const double f = juce::jlimit(10.0, safeSr * 0.47, freq);
            const double A = std::sqrt(std::max(1e-6, gainLin));
            const double w0 = juce::MathConstants<double>::twoPi * f / safeSr;
            const double cw = std::cos(w0);
            const double sw = std::sin(w0);
            const double alpha = sw / (2.0 * std::max(0.1, q));
            const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;
            const double invA0 = 1.0 / ((A + 1.0) + (A - 1.0) * cw + twoSqrtAAlpha);
            b0 = (A * ((A + 1.0) - (A - 1.0) * cw + twoSqrtAAlpha)) * invA0;
            b1 = (2.0 * A * ((A - 1.0) - (A + 1.0) * cw)) * invA0;
            b2 = (A * ((A + 1.0) - (A - 1.0) * cw - twoSqrtAAlpha)) * invA0;
            a1 = (-2.0 * ((A - 1.0) + (A + 1.0) * cw)) * invA0;
            a2 = ((A + 1.0) + (A - 1.0) * cw - twoSqrtAAlpha) * invA0;
        }

        void setHighShelf64(double sr, double freq, double q, double gainLin) noexcept
        {
            const double safeSr = std::max(8000.0, sr);
            const double f = juce::jlimit(10.0, safeSr * 0.47, freq);
            const double A = std::sqrt(std::max(1e-6, gainLin));
            const double w0 = juce::MathConstants<double>::twoPi * f / safeSr;
            const double cw = std::cos(w0);
            const double sw = std::sin(w0);
            const double alpha = sw / (2.0 * std::max(0.1, q));
            const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;
            const double invA0 = 1.0 / ((A + 1.0) - (A - 1.0) * cw + twoSqrtAAlpha);
            b0 = (A * ((A + 1.0) + (A - 1.0) * cw + twoSqrtAAlpha)) * invA0;
            b1 = (-2.0 * A * ((A - 1.0) + (A + 1.0) * cw)) * invA0;
            b2 = (A * ((A + 1.0) + (A - 1.0) * cw - twoSqrtAAlpha)) * invA0;
            a1 = (2.0 * ((A - 1.0) - (A + 1.0) * cw)) * invA0;
            a2 = ((A + 1.0) - (A - 1.0) * cw - twoSqrtAAlpha) * invA0;
        }

        inline float processMono(float in) noexcept
        {
            const double x = static_cast<double>(in);
            const double y = b0 * x + z1L;
            z1L = b1 * x - a1 * y + z2L;
            z2L = b2 * x - a2 * y;
            return static_cast<float>(y);
        }

        inline void processStereo(float& l, float& r) noexcept
        {
            const double xl = static_cast<double>(l);
            const double yl = b0 * xl + z1L;
            z1L = b1 * xl - a1 * yl + z2L;
            z2L = b2 * xl - a2 * yl;
            l = static_cast<float>(yl);

            const double xr = static_cast<double>(r);
            const double yr = b0 * xr + z1R;
            z1R = b1 * xr - a1 * yr + z2R;
            z2R = b2 * xr - a2 * yr;
            r = static_cast<float>(yr);
        }
    };

    using StereoIIR = juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>>;
    using MonoIIR = juce::dsp::IIR::Filter<float>;

    void updateFilters();
    void setParameterValue(const juce::String& paramId, float plainValue);
    void applyEqSpec(const EqModulePreset& pr);
    void applyCompSpec(const CompModulePreset& pr);
    void applySatSpec(const SatModulePreset& pr);
    void applyImgSpec(const ImgModulePreset& pr);
    void applyLimSpec(const LimModulePreset& pr);
    void buildSyntheticReferenceMix(double sr);
    static float applySaturationSample(float x, int mode, float driveNorm);
    static float applyBrickwallSample(float x, float ceilingLin);

    std::atomic<double> currentSampleRate { 48000.0 };
    std::atomic<bool>   resetMetersFlag   { false };

    // A/B comparison state snapshots
    int activeSlot = 0;
    juce::ValueTree slotStateA;
    juce::ValueTree slotStateB;

    // 01. 64-Bit 7-Band Parametric EQ + Sub HPF (Stereo / Mid / Side + Dynamic EQ + Band Solo)
    Biquad64 eqHp64;
    Biquad64 eqSoloFilter64;
    int      lastSoloBand = -1;
    float    lastSoloFreq = -1.0f;
    float    lastSoloQ    = -1.0f;
    std::array<Biquad64, kNumEqBands> eqBands64;
    std::array<Biquad64, kNumEqBands> eqMidBands64;
    std::array<Biquad64, kNumEqBands> eqSideBands64;
    std::array<MonoIIR,  kNumEqBands> eqDynDetFilters;
    std::array<float,    kNumEqBands> eqDynEnvDb {};
    std::array<float,    kNumEqBands> lastEqFreq {};
    std::array<float,    kNumEqBands> lastEqGain {};
    std::array<float,    kNumEqBands> lastEqQ    {};
    std::array<int,      kNumEqBands> lastEqType {};
    float lastHpFreq = -1.0f;

    // 02. Stereo-Linked Soft-Knee VCA Bus Compressor (Sidechain HPF + Dual-Stage Auto-Release)
    Biquad64 compScHp64;
    float lastCompScFreq = -1.0f;
    float compEnvDb      = -96.0f;
    float compFastEnvDb  = -96.0f;
    float compEnvDbR = -96.0f;
    float compFastEnvDbR = -96.0f;

    // 03. 4x Oversampled Harmonic Exciter + Zero-Alloc 64-Bit Tone Filter
    juce::dsp::Oversampling<float> satOversampling {
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true
    };
    StereoIIR satToneFilter;
    Biquad64  satTone64;
    float lastSatTone = -999.0f;

    // 04. M/S Stereo Imager Side-Channel Filters + Persistent Crossover/Correlation State
    juce::dsp::IIR::Filter<float> sideMonoMakerHp;
    juce::dsp::IIR::Filter<float> sideAirTilt;
    Biquad64 sideMonoMaker64;
    Biquad64 sideAirTilt64;
    std::array<Biquad64, kNumEqBands> eqDynDet64;
    float lastMmFreq   = -1.0f;
    float lastSideTilt = -999.0f;
    float imgSideLowState = 0.0f;
    float imgMidFast      = 0.0f;
    float imgMidSlow      = 0.0f;
    float imgCorrLR       = 0.0f;
    float imgCorrLL       = 1e-6f;
    float imgCorrRR       = 1e-6f;

    // 05. 4x Oversampled 3.0 ms Lookahead True-Peak Brickwall Maximizer + O(1) Sliding-Window Max Deque
    juce::dsp::Oversampling<float> limOversampling {
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true
    };
    static constexpr int kMaxLookaheadSamples = 4096; // 4x oversampled lookahead buffer
    static constexpr int kLookaheadDequeMask  = 8191; // Power-of-2 ring mask (8192 > 4096)
    std::array<float, kMaxLookaheadSamples> limDelayL {};
    std::array<float, kMaxLookaheadSamples> limDelayR {};
    std::array<uint64_t, 8192> limPeakDequeIdx {};
    std::array<float,    8192> limPeakDequeVal {};
    int      limDequeHead    = 0;
    int      limDequeTail    = 0;
    uint64_t limSampleTick   = 0;
    int      limDelayPos     = 0;
    int      limDelaySamples = 576; // 3.0 ms @ 192 kHz (4x 48 kHz)
    float    limEnvGain      = 1.0f;
    int      maxPreparedBlockSize = 512;
    juce::AudioBuffer<float> chunkWorkBuffer;
    std::shared_ptr<std::atomic<bool>> aliveFlag { std::make_shared<std::atomic<bool>>(true) };

    // TPDF Noise-Shaped Dither state
    juce::Random ditherRng;
    float ditherErrL = 0.0f, ditherErrR = 0.0f;
    float ditherErr2L = 0.0f, ditherErr2R = 0.0f;

    // Auto-Gain Match envelope state
    double preEnergySmooth  = 1e-6;
    double postEnergySmooth = 1e-6;
    float  autoGainSmoothDb = 0.0f;

    // 64-Bit BS.1770-4 K-Weighting filters & Two-Stage Gating + LRA history
    Biquad64 kShelf64, kHp64;

    static constexpr int kLufsWindowBlocks  = 30;   // 3.0s Short-Term window @ 100ms hop
    static constexpr int kMaxGatedBlocks    = 6000; // 10 minutes of 400ms overlapping BS.1770 blocks
    std::array<double, kLufsWindowBlocks> lufsBlocks {};
    std::vector<double> gatedBlockEnergies;
    std::vector<double> lraSortScratch;
    int    lufsBlockCursor      = 0;
    int    lufsBlocksFilled     = 0;
    double lufsHopAccum         = 0.0;
    int    lufsHopSamples       = 0;
    int    lufsHopTargetSamples = 4800;

    float smoothPeakL = -96.0f;
    float smoothPeakR = -96.0f;
    float runningTruePeakMax = -96.0f;
    int   runningClipCount = 0;
    std::array<float, 3> prevL { 0.0f, 0.0f, 0.0f };
    std::array<float, 3> prevR { 0.0f, 0.0f, 0.0f };

    juce::AudioBuffer<float> dryScratchBuffer;
    juce::AudioBuffer<float> preBypassBuffer;

    // Built-in Stereo Reference Mix & Local Audio File Player
    juce::AudioFormatManager formatManager;
    mutable juce::SpinLock   refBufferLock;
    juce::AudioBuffer<float> referenceBuffer;
    double                   referenceReadPos = 0.0;
    double                   referenceSampleRate = 48000.0;
    std::atomic<double>      atomicRefReadPos    { 0.0 };
    std::atomic<double>      atomicRefSampleRate { 48000.0 };
    std::atomic<int>         atomicRefTotalFrames{ 0 };
    juce::String             activeSourceLabel { "DAW / Live Input" };
    std::atomic<bool>        auditionPlaying   { false };
    std::atomic<bool>        isExportingOffline { false };
    std::atomic<bool>        liveInputEnabled  { false };
    std::atomic<bool>        referenceListen   { false };
    std::atomic<bool>        hasCustomRefFile  { false };

    std::array<float, kScopeRingSize> ringPreMono  {};
    std::array<float, kScopeRingSize> ringPostMono {};
    std::array<float, kScopeRingSize> ringPostL    {};
    std::array<float, kScopeRingSize> ringPostR    {};
    std::array<float, kScopeRingSize> ringRefMono  {};
    std::atomic<int> scopeWritePos { 0 };

    void applyValueTreeToParamsSafe(const juce::ValueTree& tree);

    static constexpr int kMaxSatLatSamples = 128;
    std::array<float, kMaxSatLatSamples> satDryDelayL {};
    std::array<float, kMaxSatLatSamples> satDryDelayR {};
    int satDryDelayPos = 0;
    std::atomic<bool> dspPrepared { false };

    juce::AudioBuffer<float> doubleConvScratch;
    int doubleConvPreparedCh = 0;
    int doubleConvPreparedFrames = 0;
    int suiteIdleSilentSamples = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CaliberV2AudioProcessor)
};