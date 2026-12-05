#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>

class CalibreMasterAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumEqBands    = 7;
    static constexpr int kScopeRingSize = 4096;
    static constexpr int kFftOrder      = 11; // 2048-point FFT
    static constexpr int kFftSize       = 1 << kFftOrder;

    struct EqModulePreset
    {
        const char* name;
        bool hpEnabled;
        float hpFreq;
        std::array<float, kNumEqBands> freqs;
        std::array<float, kNumEqBands> gains;
        std::array<float, kNumEqBands> qs;
        std::array<int, kNumEqBands>   types; // 0=LowShelf, 1=Bell, 2=HighShelf
    };

    struct CompModulePreset
    {
        const char* name;
        bool enabled;
        float thresh, ratio, attack, release, knee, makeup, mix;
    };

    struct SatModulePreset
    {
        const char* name;
        bool enabled;
        int mode;
        float drive, tone, mix;
    };

    struct ImgModulePreset
    {
        const char* name;
        bool enabled;
        float width;
        bool monoMakerOn;
        float monoMakerFreq, sideTilt;
    };

    struct LimModulePreset
    {
        const char* name;
        bool enabled;
        float drive, ceiling, release;
    };

    struct GlobalPresetRef
    {
        const char* name;
        float targetLufs;
        int eqIdx, compIdx, satIdx, imgIdx, limIdx;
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

    static const std::array<EqModulePreset, 6>&   getEqPresets();
    static const std::array<CompModulePreset, 6>& getCompPresets();
    static const std::array<SatModulePreset, 6>&  getSatPresets();
    static const std::array<ImgModulePreset, 6>&  getImgPresets();
    static const std::array<LimModulePreset, 6>&  getLimPresets();
    static const std::array<GlobalPresetRef, 6>&  getFactoryPresets();
    static const std::array<LoudnessTargetSpec, 5>& getLoudnessTargets();

    static juce::String eqParamId(int bandIndex, const char* suffix);

    CalibreMasterAudioProcessor();
    ~CalibreMasterAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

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

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Global & Per-Module Presets (1-5), A/B Compare, Meter Reset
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

    // Lock-free snapshots for Spectrum Analyzer & Vectorscope UI
    void copyLatestScopeSamples(float* preMonoOut, float* postMonoOut,
                                float* postLOut, float* postROut, int count) const;

    double getLastSampleRate() const { return currentSampleRate.load(); }

    juce::AudioProcessorValueTreeState apvts;

    // Real-time atomic telemetry
    std::atomic<float> meterPeakL         { -96.0f };
    std::atomic<float> meterPeakR         { -96.0f };
    std::atomic<float> meterRmsL          { -96.0f };
    std::atomic<float> meterRmsR          { -96.0f };
    std::atomic<float> meterTruePeakMax   { -96.0f };
    std::atomic<float> meterMomentaryLufs { -70.0f };
    std::atomic<float> meterShortTermLufs { -70.0f };
    std::atomic<float> meterIntegratedLufs{ -70.0f };
    std::atomic<float> meterDynamicRange  { 0.0f };
    std::atomic<float> meterCompGr        { 0.0f };
    std::atomic<float> meterLimGr         { 0.0f };
    std::atomic<float> meterPhaseCorr     { 1.0f };
    std::atomic<int>   meterClipCount     { 0 };

    std::atomic<int>   activeTargetIndex  { 0 };
    std::atomic<int>   activePresetIndex  { 0 };

private:
    using StereoIIR = juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>>;

    void updateFilters();
    void setParameterValue(const juce::String& paramId, float plainValue);
    static float applySaturationSample(float x, int mode, float driveNorm);
    static float applyBrickwallSample(float x, float ceilingLin);

    std::atomic<double> currentSampleRate { 48000.0 };
    std::atomic<bool>   resetMetersFlag   { false };

    // A/B comparison state snapshots
    int activeSlot = 0;
    juce::ValueTree slotStateA;
    juce::ValueTree slotStateB;

    // 01. 7-Band Multi-Band Parametric EQ + Sub HPF
    StereoIIR eqHp;
    std::array<StereoIIR, kNumEqBands> eqBands;

    // 02. Stereo-Linked Soft-Knee VCA Bus Compressor state
    float compEnvDb = -96.0f;

    // 03. 4x Oversampled Harmonic Exciter + Tone Filter
    juce::dsp::Oversampling<float> satOversampling {
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true
    };
    StereoIIR satToneFilter;

    // 04. M/S Stereo Imager Side-Channel Filters
    juce::dsp::IIR::Filter<float> sideMonoMakerHp;
    juce::dsp::IIR::Filter<float> sideAirTilt;

    // 05. True-Peak Brickwall Maximizer state
    float limEnvGain = 1.0f;

    // BS.1770 K-Weighting filters (L and R)
    juce::dsp::IIR::Filter<float> kShelfL, kHpL;
    juce::dsp::IIR::Filter<float> kShelfR, kHpR;

    static constexpr int kLufsWindowBlocks = 30;
    std::array<double, kLufsWindowBlocks> lufsBlocks {};
    int    lufsBlockCursor = 0;
    int    lufsBlocksFilled = 0;
    double lufsHopAccum = 0.0;
    int    lufsHopSamples = 0;
    int    lufsHopTargetSamples = 4800;
    double integratedEnergySum = 0.0;
    int    integratedBlockCount = 0;

    float smoothPeakL = -96.0f;
    float smoothPeakR = -96.0f;
    float runningTruePeakMax = -96.0f;
    int   runningClipCount = 0;
    std::array<float, 3> prevL { 0.0f, 0.0f, 0.0f };
    std::array<float, 3> prevR { 0.0f, 0.0f, 0.0f };

    juce::AudioBuffer<float> dryScratchBuffer;
    juce::AudioBuffer<float> preBypassBuffer;

    std::array<float, kScopeRingSize> ringPreMono  {};
    std::array<float, kScopeRingSize> ringPostMono {};
    std::array<float, kScopeRingSize> ringPostL    {};
    std::array<float, kScopeRingSize> ringPostR    {};
    std::atomic<int> scopeWritePos { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CalibreMasterAudioProcessor)
};
