#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <atomic>

class CalibreMasterAudioProcessor : public juce::AudioProcessor
{
public:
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

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Calibre Default"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts;

    // Real-time atomic telemetry for the editor meters
    std::atomic<float> meterPeakL { -96.0f };
    std::atomic<float> meterPeakR { -96.0f };
    std::atomic<float> meterCompGr { 0.0f };
    std::atomic<float> meterLimGr { 0.0f };

private:
    using StereoIIR = juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>>;

    void updateFilters();
    static float applySaturationSample(float x, int mode, float driveNorm);

    double currentSampleRate = 48000.0;

    // 01. Parametric EQ
    StereoIIR eqHp;
    StereoIIR eqLowShelf;
    StereoIIR eqLowMid;
    StereoIIR eqHighMid;
    StereoIIR eqHighShelf;

    // 02. Glue Bus Compressor
    juce::dsp::Compressor<float> busComp;

    // 03. Saturator Tone Filter
    StereoIIR satToneFilter;

    // 04. M/S Imager Side Filters (Mono Channels)
    juce::dsp::IIR::Filter<float> sideMonoMakerHp;
    juce::dsp::IIR::Filter<float> sideAirTilt;

    // 05. True-Peak Limiter
    juce::dsp::Limiter<float> brickwallLimiter;

    juce::AudioBuffer<float> dryScratchBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CalibreMasterAudioProcessor)
};
