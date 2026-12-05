#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class CalibreLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CalibreLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;
};

class CalibreMasterAudioProcessorEditor : public juce::AudioProcessorEditor,
                                          private juce::Timer
{
public:
    explicit CalibreMasterAudioProcessorEditor(CalibreMasterAudioProcessor&);
    ~CalibreMasterAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    struct KnobControl
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    void setupKnob(KnobControl& k, const juce::String& paramId, const juce::String& title);

    CalibreMasterAudioProcessor& processor;
    CalibreLookAndFeel calibreLnf;

    // Global & Module Toggles
    juce::ToggleButton bypassBtn { "Bypass Chain" };
    juce::ToggleButton monoBtn { "Mono" };
    juce::ToggleButton eqBtn { "01. Mastering EQ" };
    juce::ToggleButton compBtn { "02. Glue Compressor" };
    juce::ToggleButton satBtn { "03. Harmonic Exciter" };
    juce::ToggleButton imgBtn { "04. M/S Imager" };
    juce::ToggleButton limBtn { "05. True-Peak Limiter" };

    juce::ComboBox satModeBox;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAtt, monoAtt,
        eqAtt, compAtt, satAtt, imgAtt, limAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> satModeAtt;

    // Knobs
    KnobControl inGainK, outGainK;
    KnobControl hpFreqK, lowGainK, lowMidGainK, highMidGainK, highGainK;
    KnobControl compThreshK, compRatioK, compAttackK, compReleaseK, compMakeupK, compMixK;
    KnobControl satDriveK, satToneK, satMixK;
    KnobControl imgWidthK, monoMakerK, sideTiltK;
    KnobControl limDriveK, limCeilingK, limReleaseK;

    float uiPeakL = -96.0f;
    float uiPeakR = -96.0f;
    float uiCompGr = 0.0f;
    float uiLimGr = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CalibreMasterAudioProcessorEditor)
};
