#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <functional>
#include "PluginProcessor.h"

#include "V2MatchScanStrip.h"
class CalibreLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CalibreLookAndFeel();

    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;

    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void drawComboBox(juce::Graphics&, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox&) override;
};

//==============================================================================
// Interactive 20Hz - 20kHz FFT Spectrum Analyzer & Draggable 7-Band EQ + HPF
//==============================================================================
class SpectrumEqComponent : public juce::Component
{
public:
    explicit SpectrumEqComponent(CaliberV2AudioProcessor& proc);

    void updateFromAudio();
    void setShowPreSpectrum(bool shouldShow) { showPreSpectrum = shouldShow; repaint(); }
    bool getShowPreSpectrum() const { return showPreSpectrum; }

    void setSelectedBand(int bandIdx) { selectedBand = bandIdx; repaint(); } // 0=HP, 1..7=Bands
    int  getSelectedBand() const { return selectedBand; }

    std::function<void(int)> onBandSelected;

    const std::array<float, 6>& getSixBandEnergyDb() const { return sixBandDb; }

    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    void mouseMove(const juce::MouseEvent&) override;
    void mouseExit(const juce::MouseEvent&) override;
    void mouseDoubleClick(const juce::MouseEvent&) override;
    void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
private:
    float freqToX(float freq) const;
    float xToFreq(float x) const;
    float dbToY(float db) const;
    float yToDb(float y) const;
    float specDbToY(float db) const;

    int hitTestNode(juce::Point<float> pos) const;
    void setParamPlain(const juce::String& id, float plainVal);

    CaliberV2AudioProcessor& processor;
    juce::dsp::FFT fft { CaliberV2AudioProcessor::kFftOrder };
    juce::dsp::WindowingFunction<float> window {
        CaliberV2AudioProcessor::kFftSize,
        juce::dsp::WindowingFunction<float>::hann
    };

    std::array<float, CaliberV2AudioProcessor::kFftSize>     preTime  {};
    std::array<float, CaliberV2AudioProcessor::kFftSize>     postTime {};
    std::array<float, CaliberV2AudioProcessor::kFftSize * 2> preFft   {};
    std::array<float, CaliberV2AudioProcessor::kFftSize * 2> postFft  {};

    static constexpr int kSpecPoints = 180;
    std::array<float, kSpecPoints> smoothPreDb  {};
    std::array<float, kSpecPoints> smoothPostDb {};
    std::array<float, kSpecPoints> peakHoldDb   {};
    std::array<float, 6>           sixBandDb    {};

    bool  showPreSpectrum = true;
    int   selectedBand    = 1; // 0 = HPF, 1..7 = Multi-Band EQ Bands
    int   draggingBand    = -1;
    bool  hasHover        = false;
    float hoverFreq       = 1000.0f;
    float hoverDb         = 0.0f;

    const float padLeft   = 40.0f;
    const float padRight  = 16.0f;
    const float padTop    = 16.0f;
    const float padBottom = 24.0f;
};

//==============================================================================
// Stereo Vectorscope (Lissajous Goniometer) & Phase Correlation Meter
//==============================================================================
class VectorscopeComponent : public juce::Component
{
public:
    explicit VectorscopeComponent(CaliberV2AudioProcessor& proc);

    void updateFromAudio();
    void paint(juce::Graphics&) override;
    void resized() override;

std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
private:
    CaliberV2AudioProcessor& processor;
    juce::Image phosphorImage;
    std::array<float, 1024> leftBuf  {};
    std::array<float, 1024> rightBuf {};
    float phaseCorrelation = 1.0f;
};

//==============================================================================
// Broadcast Vertical Peak / RMS / GR Meters & BS.1770 LUFS Telemetry Card
//==============================================================================
class StereoMetersComponent : public juce::Component
{
public:
    explicit StereoMetersComponent(CaliberV2AudioProcessor& proc);

    void updateFromAudio();
    void paint(juce::Graphics&) override;
    void resized() override;

std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
private:
    CaliberV2AudioProcessor& processor;
    juce::TextButton resetButton { "Reset Peak & LUFS" };

    float peakL = -96.0f, peakR = -96.0f;
    float rmsL  = -96.0f, rmsR  = -96.0f;
    float truePeakMax = -96.0f;
    float momentaryLufs = -70.0f, shortTermLufs = -70.0f, integratedLufs = -70.0f;
    float dynamicRange = 0.0f;
    float lraLu = 0.0f;
    float autoGainDb = 0.0f;
    float compGr = 0.0f, limGr = 0.0f;
};

//==============================================================================
// Expanded Loudness Compliance & 6-Band Spectral Energy Panel
//==============================================================================
class LoudnessScopePanel : public juce::Component
{
public:
    LoudnessScopePanel(CaliberV2AudioProcessor& proc, SpectrumEqComponent& specSource);

    void updateFromAudio();
    void paint(juce::Graphics&) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent&) override;

    std::function<void(int)> onTargetSelected;

std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
private:
    CaliberV2AudioProcessor& processor;
    SpectrumEqComponent& spectrumSource;
    VectorscopeComponent bigVectorscope;
    StereoMetersComponent sideMeters;
    juce::Rectangle<int> complianceCardBounds;
};

//==============================================================================
// Main Calibre Master Plugin Editor
//==============================================================================
class CaliberV2AudioProcessorEditor : public juce::AudioProcessorEditor,
                                          private juce::Timer
{
public:
    explicit CaliberV2AudioProcessorEditor(CaliberV2AudioProcessor&);
    ~CaliberV2AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
private:
    void timerCallback() override;
    void switchView(int viewIdx); // 0 = Mastering Rack, 1 = Loudness & Scope
    void selectEqInspectorBand(int bandIdx); // 0 = HPF, 1..7 = EQ Bands
    void refreshButtonStates();
    void updateActiveEqInspectorVisibility();
    void setPlainParam(const juce::String& id, float plainVal);

    struct KnobControl
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    void setupKnob(KnobControl& k, const juce::String& paramId, const juce::String& title,
                   const juce::String& suffix, bool bipolar = false, double resetVal = 0.0);
    void initKnobVisuals(KnobControl& k, const juce::String& title, const juce::String& suffix,
                         bool bipolar = false, double resetVal = 0.0);

    CaliberV2AudioProcessor& processor;
    CalibreLookAndFeel calibreLnf;
    juce::Image bgImage;
    std::unique_ptr<juce::FileChooser> bgFileChooser;
    std::unique_ptr<juce::FileChooser> refFileChooser;

    int activeView = 0;
    int selectedEqBand = 1;

    // Top Navigation & Studio Toolbar Controls
    juce::TextButton tabRackBtn    { "EQ" };
    juce::TextButton tabDynBtn   { "DYNAMICS" };
    juce::TextButton tabScopeBtn   { "Loudness & Scope" };
    juce::TextButton bgPickerBtn   { "Background..." };
    juce::TextButton auditionBtn   { "Audition" };
    juce::TextButton liveInBtn     { "Live In" };
    juce::TextButton refSourceBtn  { "Ref Source..." };
    juce::TextButton exportWavBtn { "EXPORT" };
    std::unique_ptr<juce::FileChooser> exportChooser;
    juce::TextButton scanToggleBtn { "READ SCAN" };
    juce::TextButton liveAutoBtn { "LIVE AUTO" };
    juce::TextButton scanMixBtn    { "SCAN MIX" };
    juce::Slider     matchAmtSlider;
    juce::TextButton savePrintBtn { "SAVE" };
    juce::TextButton loadPrintBtn { "LOAD" };
    juce::TextButton matchPrintBtn { "MATCH" };
    std::unique_ptr<juce::FileChooser> printFileChooser;
    juce::Slider     auditionScrubSlider;
    juce::Label      auditionTimeLabel;
    bool             isScrubbingAudition = false;
    juce::ComboBox   presetBox;
    juce::TextButton savePresetBtn { "Save" };
    juce::TextButton loadPresetBtn { "Load" };
    std::unique_ptr<juce::FileChooser> presetFileChooser;
    juce::ComboBox   userPresetBox;
    juce::Array<juce::File> userPresetFiles;
    void refreshUserPresets();
    juce::ComboBox   targetBox;
    juce::TextButton slotABtn      { "A" };
    juce::TextButton slotBBtn      { "B" };
    juce::TextButton copySlotBtn   { "A->B" };
    juce::ToggleButton monoBtn     { "Mono" };
    juce::ToggleButton dimBtn      { "Dim -12" };
    juce::ToggleButton autoGainBtn { "Gain Match" };
    juce::ToggleButton deltaSoloBtn{ "Delta" };
    juce::ToggleButton bypassBtn   { "Chain Active" };

    // Spectrum Header Controls
    juce::TextButton tonalZoneBtn  { "Zone: Off" };
    juce::TextButton preTraceBtn   { "Pre-EQ: On" };
    juce::TextButton flattenEqBtn  { "Flatten EQ" };

    // Primary Visualizations
    SpectrumEqComponent   spectrumEq;
    StereoMetersComponent rackMeters;
    VectorscopeComponent  rackVectorscope;
    juce::TextButton      expandScopeBtn { "Expand" };
    LoudnessScopePanel    loudnessScopePanel;

    // Module Power & Utility Toggles
    juce::ToggleButton eqPowerBtn   { "01. Multi-Band EQ" };
    juce::ToggleButton compPowerBtn { "02. Glue Compressor" };
    juce::ToggleButton satPowerBtn  { "03. Harmonic Exciter" };
    juce::ToggleButton imgPowerBtn  { "04. M/S Imager" };
    juce::ToggleButton limPowerBtn  { "05. True-Peak Limiter" };

    // Dedicated Per-Module Preset Pickers (Modules 1-5)
    juce::ComboBox eqPresetBox;
    juce::ComboBox compPresetBox;
    juce::ComboBox satPresetBox;
    juce::ComboBox imgPresetBox;
    juce::ComboBox limPresetBox;

    juce::ToggleButton phaseInvertBtn { "Phase 180" };
    juce::ToggleButton swapLrBtn      { "L <-> R" };
    juce::ToggleButton monoMakerBtn   { "Sub Mono" };

    // Multi-Band EQ Inspector (HPF + 7 Parametric Bands + M/S & Dynamic EQ)
    std::array<juce::TextButton, 8> eqBandTabs;
    juce::ToggleButton hpEngageBtn     { "HPF Engaged" };
    juce::ToggleButton eqBandEngageBtn { "Band Active" };
    juce::ToggleButton eqBandSoloBtn   { "Solo Band" };
    juce::ComboBox     eqBandTypeBox;
    juce::ComboBox     eqBandMsBox;

    // Exciter Mode Segmented Buttons
    std::array<juce::TextButton, 4> satModeBtns;

    // Limiter Quick Ceiling & Lookahead Buttons
    juce::ToggleButton limLookaheadBtn { "3ms Lookahead" };
    juce::TextButton   ceilStreamBtn   { "-1.0 Stream" };
    juce::TextButton   ceilClubBtn     { "-0.5 Club" };
    juce::TextButton   ceilCdBtn       { "-0.3 CD" };

    // Rotary Knobs (Full Parity + Dynamic EQ)
    KnobControl inGainK, outGainK;
    KnobControl hpFreqK;
    KnobControl eqBandFreqK, eqBandGainK, eqBandQK, eqBandDynK;
    juce::ToggleButton compAutoRelBtn { "Auto-Rel" };
    juce::ComboBox     ditherBox;
    KnobControl compThreshK, compRatioK, compAttackK, compReleaseK, compKneeK, compMakeupK, compMixK, compScFreqK;
    KnobControl satDriveK, satToneK, satMixK;
    KnobControl imgWidthK, monoMakerFreqK, sideTiltK;
    KnobControl limDriveK, limCeilingK, limReleaseK;

    // APVTS Button & ComboBox Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>
        monoAtt, dimAtt, autoGainAtt, deltaSoloAtt, bypassAtt,
        eqPowerAtt, compPowerAtt, satPowerAtt, imgPowerAtt, limPowerAtt,
        phaseAtt, swapAtt, monoMakerAtt, hpEngageAtt, eqBandEngageAtt, limLookaheadAtt, compAutoRelAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> eqBandTypeAtt, eqBandMsAtt, ditherAtt;

    // Cached panel bounds for crisp painting
    juce::Rectangle<int> specCardRect, eqCardRect, trimCardRect, compCardRect, satCardRect, imgCardRect, limCardRect;
    juce::Rectangle<int> metersCardRect, scopeCardRect;

    std::unique_ptr<calibre::v2::MatchScanStrip> v2MatchScanStrip;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CaliberV2AudioProcessorEditor)
};
