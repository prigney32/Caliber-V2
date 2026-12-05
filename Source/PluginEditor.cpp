#include "PluginEditor.h"

CalibreLookAndFeel::CalibreLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffE8ECF2));
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff0D1015));
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff232936));
    setColour(juce::ComboBox::textColourId, juce::Colour(0xffE8ECF2));
    setColour(juce::ToggleButton::textColourId, juce::Colour(0xffE8ECF2));
    setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffE59A3C));
}

void CalibreLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle,
                                          float rotaryEndAngle, juce::Slider&)
{
    const float radius = static_cast<float>(juce::jmin(width, height)) * 0.42f;
    const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Track arc
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff232936));
    g.strokePath(bgArc, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Active amber arc
    juce::Path valArc;
    valArc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour(juce::Colour(0xffE59A3C));
    g.strokePath(valArc, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Machined body
    const float innerR = radius - 5.0f;
    g.setColour(juce::Colour(0xff161B24));
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);
    g.setColour(juce::Colour(0xff2F3748));
    g.drawEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f, 1.2f);

    // Indicator notch
    juce::Path pointer;
    pointer.addRoundedRectangle(-1.2f, -innerR + 2.5f, 2.4f, innerR * 0.48f, 1.0f);
    pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
    g.setColour(juce::Colour(0xffF6C47B));
    g.fillPath(pointer);
}

CalibreMasterAudioProcessorEditor::CalibreMasterAudioProcessorEditor(CalibreMasterAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&calibreLnf);
    setSize(960, 560);

    for (auto* b : { &bypassBtn, &monoBtn, &eqBtn, &compBtn, &satBtn, &imgBtn, &limBtn })
        addAndMakeVisible(*b);

    bypassAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "globalBypass", bypassBtn);
    monoAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "monoCheck", monoBtn);
    eqAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "eqEnabled", eqBtn);
    compAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "compEnabled", compBtn);
    satAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "satEnabled", satBtn);
    imgAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "imgEnabled", imgBtn);
    limAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "limEnabled", limBtn);

    satModeBox.addItemList({ "Clean", "Tweed", "Tape 15", "Transformer" }, 1);
    addAndMakeVisible(satModeBox);
    satModeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.apvts, "satMode", satModeBox);

    setupKnob(inGainK, "inGain", "Input");
    setupKnob(outGainK, "outGain", "Output");

    setupKnob(hpFreqK, "hpFreq", "HPF Hz");
    setupKnob(lowGainK, "lowGain", "Low");
    setupKnob(lowMidGainK, "lowMidGain", "Low-Mid");
    setupKnob(highMidGainK, "highMidGain", "Presence");
    setupKnob(highGainK, "highGain", "Air");

    setupKnob(compThreshK, "compThresh", "Thresh");
    setupKnob(compRatioK, "compRatio", "Ratio");
    setupKnob(compAttackK, "compAttack", "Attack");
    setupKnob(compReleaseK, "compRelease", "Release");
    setupKnob(compMakeupK, "compMakeup", "Makeup");
    setupKnob(compMixK, "compMix", "Mix");

    setupKnob(satDriveK, "satDrive", "Drive");
    setupKnob(satToneK, "satTone", "Tone");
    setupKnob(satMixK, "satMix", "Mix");

    setupKnob(imgWidthK, "imgWidth", "Width");
    setupKnob(monoMakerK, "monoMakerFreq", "Mono Hz");
    setupKnob(sideTiltK, "sideTilt", "Side Air");

    setupKnob(limDriveK, "limDrive", "Push");
    setupKnob(limCeilingK, "limCeiling", "Ceiling");
    setupKnob(limReleaseK, "limRelease", "Release");

    startTimerHz(30);
}

CalibreMasterAudioProcessorEditor::~CalibreMasterAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void CalibreMasterAudioProcessorEditor::setupKnob(KnobControl& k, const juce::String& paramId, const juce::String& title)
{
    k.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 16);
    addAndMakeVisible(k.slider);

    k.label.setText(title, juce::dontSendNotification);
    k.label.setJustificationType(juce::Justification::centred);
    k.label.setFont(juce::FontOptions(11.0f));
    k.label.setColour(juce::Label::textColourId, juce::Colour(0xff8C96A8));
    addAndMakeVisible(k.label);

    k.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, paramId, k.slider);
}

void CalibreMasterAudioProcessorEditor::timerCallback()
{
    uiPeakL = processor.meterPeakL.load();
    uiPeakR = processor.meterPeakR.load();
    uiCompGr = processor.meterCompGr.load();
    uiLimGr = processor.meterLimGr.load();
    repaint(getWidth() - 128, 56, 120, getHeight() - 68);
}

void CalibreMasterAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0B0D10));

    // Top Header Strip
    g.setColour(juce::Colour(0xff12151B));
    g.fillRect(0, 0, getWidth(), 48);
    g.setColour(juce::Colour(0xff232936));
    g.drawHorizontalLine(48, 0.0f, static_cast<float>(getWidth()));

    g.setColour(juce::Colour(0xffE8ECF2));
    g.setFont(juce::FontOptions(16.0f, juce::Font::bold));
    g.drawText("Calibre Master", 18, 0, 220, 48, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff7D879B));
    g.setFont(juce::FontOptions(11.5f));
    g.drawText("Stereo Mastering Rack for Fender Studio Pro", 155, 0, 320, 48, juce::Justification::centredLeft);

    // Module Panel Outlines
    auto drawPanel = [&](juce::Rectangle<int> r) {
        g.setColour(juce::Colour(0xff12151B));
        g.fillRoundedRectangle(r.toFloat(), 6.0f);
        g.setColour(juce::Colour(0xff232936));
        g.drawRoundedRectangle(r.toFloat(), 6.0f, 1.0f);
    };

    drawPanel({ 16, 62, 534, 150 });   // 01 EQ
    drawPanel({ 562, 62, 260, 150 });  // Trim
    drawPanel({ 16, 224, 534, 154 });  // 02 Comp
    drawPanel({ 562, 224, 260, 154 }); // 03 Exciter
    drawPanel({ 16, 390, 396, 154 });  // 04 Imager
    drawPanel({ 424, 390, 398, 154 }); // 05 Limiter
    drawPanel({ 834, 62, 110, 482 });  // Output Meters

    // Meter Bars
    auto drawMeter = [&](int x, int y, int w, int h, float db, juce::Colour col, bool fromTop) {
        g.setColour(juce::Colour(0xff0D1015));
        g.fillRect(x, y, w, h);
        const float norm = fromTop
            ? juce::jlimit(0.0f, 1.0f, std::abs(db) / 16.0f)
            : juce::jlimit(0.0f, 1.0f, (db + 54.0f) / 54.0f);
        const int fillH = static_cast<int>(norm * static_cast<float>(h));
        g.setColour(col);
        if (fromTop)
            g.fillRect(x, y, w, fillH);
        else
            g.fillRect(x, y + (h - fillH), w, fillH);
    };

    const int my = 96;
    const int mh = 410;
    drawMeter(848, my, 16, mh, uiPeakL, uiPeakL > -1.0f ? juce::Colour(0xffEF4444) : juce::Colour(0xff22C55E), false);
    drawMeter(868, my, 16, mh, uiPeakR, uiPeakR > -1.0f ? juce::Colour(0xffEF4444) : juce::Colour(0xff22C55E), false);
    drawMeter(894, my, 14, mh, uiCompGr, juce::Colour(0xffE59A3C), true);
    drawMeter(912, my, 14, mh, uiLimGr, juce::Colour(0xffEF4444), true);

    g.setColour(juce::Colour(0xff8C96A8));
    g.setFont(juce::FontOptions(10.5f));
    g.drawText("OUTPUT & GR", 834, 70, 110, 20, juce::Justification::centred);
    g.drawText("L   R  CMP LIM", 844, 514, 90, 18, juce::Justification::centred);
}

void CalibreMasterAudioProcessorEditor::resized()
{
    bypassBtn.setBounds(690, 10, 128, 28);
    monoBtn.setBounds(826, 10, 90, 28);

    auto placeRow = [](std::initializer_list<KnobControl*> knobs, int x, int y, int totalW, int knobH) {
        const int count = static_cast<int>(knobs.size());
        const int slotW = totalW / juce::jmax(1, count);
        int idx = 0;
        for (auto* k : knobs)
        {
            const int kx = x + idx * slotW;
            k->label.setBounds(kx, y, slotW, 16);
            k->slider.setBounds(kx + 4, y + 16, slotW - 8, knobH);
            ++idx;
        }
    };

    // 01 EQ
    eqBtn.setBounds(28, 70, 200, 24);
    placeRow({ &hpFreqK, &lowGainK, &lowMidGainK, &highMidGainK, &highGainK }, 24, 102, 518, 96);

    // Input / Output Trim
    placeRow({ &inGainK, &outGainK }, 572, 102, 240, 96);

    // 02 Compressor
    compBtn.setBounds(28, 232, 220, 24);
    placeRow({ &compThreshK, &compRatioK, &compAttackK, &compReleaseK, &compMakeupK, &compMixK }, 24, 264, 518, 96);

    // 03 Exciter
    satBtn.setBounds(572, 232, 148, 24);
    satModeBox.setBounds(722, 232, 90, 24);
    placeRow({ &satDriveK, &satToneK, &satMixK }, 570, 264, 244, 96);

    // 04 Imager
    imgBtn.setBounds(28, 398, 200, 24);
    placeRow({ &imgWidthK, &monoMakerK, &sideTiltK }, 26, 430, 376, 96);

    // 05 Limiter
    limBtn.setBounds(436, 398, 220, 24);
    placeRow({ &limDriveK, &limCeilingK, &limReleaseK }, 434, 430, 378, 96);
}
