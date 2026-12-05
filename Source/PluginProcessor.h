#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>

class CalibreMasterAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kScopeRingSize = 4096;
    static constexpr int kFftOrder      = 11; // 2048-point FFT
    static constexpr int kFftSize       = 1 << kFftOrder;

    struct PresetDefinition
    {
        const char* name;
        const char* category;
        float targetLufs;
        bool hpEnabled;
        float hpFreq;
        float lowFreq, lowGain;
        float lowMidFreq, lowMidGain, lowMidQ;
        float highMidFreq, highMidGain, highMidQ;
        float highFreq, highGain;
        bool compEnabled;
        float compThresh, compRatio, compAttack, compRelease, compKnee, compMakeup, compMix;
        bool satEnabled;
        int satMode;
        float satDrive, satTone, satMix;
        bool imgEnabled;
        float imgWidth;
        bool monoMakerOn;
        float monoMakerFreq, sideTilt;
        bool limEnabled;
        float limDrive, limCeiling, limRelease;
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

    static const std::array<PresetDefinition, 6>& getFactoryPresets();
    static const std::array<LoudnessTargetSpec, 5>& getLoudnessTargets();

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

    // Preset, A/B slot, and Meter controls (called from message thread)
    void applyFactoryPreset(int index);
    void flattenEqBands();
    void selectSlot(int slotIndex); // 0 = A, 1 = B
    void copyActiveSlotToOther();
    int getActiveSlot() const { return activeSlot; }
    void resetMeters();

    // Lock-free snapshots for Spectrum Analyzer & Vectorscope UI
    void copyLatestScopeSamples(float* preMonoOut, float* postMonoOut,
                                float* postLOut, float* postROut, int count) const;

    double getLastSampleRate() const { return currentSampleRate.load(); }

    juce::AudioProcessorValueTreeState apvts;

    // Real-time atomic telemetry matching web preview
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

    // 01. Parametric Mastering EQ
    StereoIIR eqHp;
    StereoIIR eqLowShelf;
    StereoIIR eqLowMid;
    StereoIIR eqHighMid;
    StereoIIR eqHighShelf;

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

    // LUFS 100ms block integrator (30 blocks = 3.0s Short-Term, 4 blocks = 400ms Momentary)
    static constexpr int kLufsWindowBlocks = 30;
    std::array<double, kLufsWindowBlocks> lufsBlocks {};
    int    lufsBlockCursor = 0;
    int    lufsBlocksFilled = 0;
    double lufsHopAccum = 0.0;
    int    lufsHopSamples = 0;
    int    lufsHopTargetSamples = 4800;
    double integratedEnergySum = 0.0;
    int    integratedBlockCount = 0;

    // Ballistic peak smoothing & inter-sample true peak history
    float smoothPeakL = -96.0f;
    float smoothPeakR = -96.0f;
    float runningTruePeakMax = -96.0f;
    int   runningClipCount = 0;
    std::array<float, 3> prevL { 0.0f, 0.0f, 0.0f };
    std::array<float, 3> prevR { 0.0f, 0.0f, 0.0f };

    // Scratch buffers (allocated once in prepareToPlay)
    juce::AudioBuffer<float> dryScratchBuffer;
    juce::AudioBuffer<float> preBypassBuffer;

    // Lock-free circular buffer for FFT Spectrum & Vectorscope
    std::array<float, kScopeRingSize> ringPreMono  {};
    std::array<float, kScopeRingSize> ringPostMono {};
    std::array<float, kScopeRingSize> ringPostL    {};
    std::array<float, kScopeRingSize> ringPostR    {};
    std::atomic<int> scopeWritePos { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CalibreMasterAudioProcessor)
};
