#include "TonalZones.h"
#include "PluginEditor.h"
#include "BinaryData.h"
#include <cmath>
#include <algorithm>

namespace CalibrePalette
{
    static const juce::Colour bgCanvas    { 0xff0B0D10 };
    static const juce::Colour bgPanel     { 0xff12151B };
    static const juce::Colour bgDeep      { 0xff0D1015 };
    static const juce::Colour bgControl   { 0xff181C24 };
    static const juce::Colour bgActive    { 0xff232A38 };
    static const juce::Colour border      { 0xff283142 };
    static const juce::Colour divider     { 0xff1E2430 };
    static const juce::Colour accent      { 0xffE59A3C };
    static const juce::Colour accentLight { 0xffF6C47B };
    static const juce::Colour textPrimary { 0xffE8ECF2 };
    static const juce::Colour textMuted   { 0xff8C96A8 };
    static const juce::Colour textDim     { 0xff606A7E };
    static const juce::Colour emerald     { 0xff22C55E };
    static const juce::Colour crimson     { 0xffEF4444 };
}

static juce::Typeface::Ptr getBundledMonoTypeface()
{
    static const juce::Typeface::Ptr tf = juce::Typeface::createSystemTypefaceFor(
        BinaryData::jetbrains_mono_ttf, BinaryData::jetbrains_mono_ttfSize);
    return tf;
}

static juce::Typeface::Ptr getBundledUiTypeface()
{
    static const juce::Typeface::Ptr tf = juce::Typeface::createSystemTypefaceFor(
        BinaryData::inter_ttf, BinaryData::inter_ttfSize);
    return tf;
}

static juce::Font monoFont(float size, bool bold = false)
{
    auto opts = juce::FontOptions(size, bold ? juce::Font::bold : juce::Font::plain);
    if (auto tf = getBundledMonoTypeface())
        opts = opts.withTypeface(tf);
    return juce::Font(opts);
}

static juce::Font uiFont(float size, bool bold = false)
{
    auto opts = juce::FontOptions(size, bold ? juce::Font::bold : juce::Font::plain);
    if (auto tf = getBundledUiTypeface())
        opts = opts.withTypeface(tf);
    return juce::Font(opts);
}

//==============================================================================
// CalibreLookAndFeel
//==============================================================================
CalibreLookAndFeel::CalibreLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, CalibrePalette::textPrimary);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::ComboBox::backgroundColourId, CalibrePalette::bgDeep);
    setColour(juce::ComboBox::outlineColourId, CalibrePalette::border);
    setColour(juce::ComboBox::textColourId, CalibrePalette::textPrimary);
    setColour(juce::ComboBox::arrowColourId, CalibrePalette::textMuted);
    setColour(juce::PopupMenu::backgroundColourId, CalibrePalette::bgPanel);
    setColour(juce::PopupMenu::textColourId, CalibrePalette::textPrimary);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, CalibrePalette::bgActive);
    setColour(juce::PopupMenu::highlightedTextColourId, CalibrePalette::accentLight);
    setColour(juce::ToggleButton::textColourId, CalibrePalette::textPrimary);
    setColour(juce::ToggleButton::tickColourId, CalibrePalette::accent);
    setColour(juce::ToggleButton::tickDisabledColourId, CalibrePalette::textDim);
    setColour(juce::TextButton::buttonColourId, CalibrePalette::bgControl);
    setColour(juce::TextButton::buttonOnColourId, CalibrePalette::bgActive);
    setColour(juce::TextButton::textColourOffId, CalibrePalette::textMuted);
    setColour(juce::TextButton::textColourOnId, CalibrePalette::accentLight);
}

void CalibreLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle,
                                          float rotaryEndAngle, juce::Slider& slider)
{
    const float radius = static_cast<float>(juce::jmin(width, height)) * 0.43f;
    const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    const bool enabled = slider.isEnabled();
    const bool bipolar = static_cast<bool>(slider.getProperties().getWithDefault("bipolar", false));

    // Background calibrated arc
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff222834));
    g.strokePath(bgArc, juce::PathStrokeType(2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Active arc (bipolar starts from 0.0 center, unipolar from start)
    float arcStart = rotaryStartAngle;
    float arcEnd = angle;
    if (bipolar)
    {
        const double zeroNorm = slider.valueToProportionOfLength(0.0);
        const float zeroAngle = rotaryStartAngle + static_cast<float>(zeroNorm) * (rotaryEndAngle - rotaryStartAngle);
        arcStart = std::min(zeroAngle, angle);
        arcEnd   = std::max(zeroAngle, angle);
    }

    if (std::abs(arcEnd - arcStart) > 0.02f)
    {
        juce::Path valArc;
        valArc.addCentredArc(cx, cy, radius, radius, 0.0f, arcStart, arcEnd, true);
        g.setColour(enabled ? CalibrePalette::accent : juce::Colour(0xff4B5563));
        g.strokePath(valArc, juce::PathStrokeType(2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Machined rotary cap
    const float outerR = std::max(6.0f, radius - 4.5f);
    g.setColour(juce::Colour(0xff161B24));
    g.fillEllipse(cx - outerR, cy - outerR, outerR * 2.0f, outerR * 2.0f);
    g.setColour(slider.isMouseOverOrDragging() && enabled ? CalibrePalette::accent : juce::Colour(0xff2F3748));
    g.drawEllipse(cx - outerR, cy - outerR, outerR * 2.0f, outerR * 2.0f, 1.15f);

    const float innerR = std::max(4.0f, outerR - 2.5f);
    g.setColour(juce::Colour(0xff10141B));
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    // Indicator notch
    juce::Path pointer;
    pointer.addRoundedRectangle(-1.0f, -innerR + 2.0f, 2.0f, innerR * 0.52f, 1.0f);
    pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
    g.setColour(enabled ? (slider.isMouseOverOrDragging() ? CalibrePalette::accentLight : CalibrePalette::textPrimary)
                        : CalibrePalette::textDim);
    g.fillPath(pointer);
}

void CalibreLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                              const juce::Colour& backgroundColour,
                                              bool isHighlighted, bool isDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);
    auto col = backgroundColour;
    if (isDown) col = col.brighter(0.12f);
    else if (isHighlighted) col = col.brighter(0.06f);

    g.setColour(col);
    g.fillRoundedRectangle(bounds, 4.0f);

    const bool toggled = button.getToggleState();
    g.setColour(toggled ? CalibrePalette::accent.withAlpha(0.75f) : CalibrePalette::border);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}

void CalibreLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                      int, int, int, int, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<float>(0.5f, 0.5f, static_cast<float>(width) - 1.0f, static_cast<float>(height) - 1.0f);
    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    juce::Path arrow;
    const float ax = static_cast<float>(width) - 12.0f;
    const float ay = static_cast<float>(height) * 0.5f - 2.0f;
    arrow.startNewSubPath(ax - 3.5f, ay);
    arrow.lineTo(ax, ay + 4.0f);
    arrow.lineTo(ax + 3.5f, ay);
    g.setColour(CalibrePalette::textMuted);
    g.strokePath(arrow, juce::PathStrokeType(1.4f));
}

//==============================================================================
// SpectrumEqComponent (7-Band Multi-Band EQ + HPF)
//==============================================================================
SpectrumEqComponent::SpectrumEqComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
    smoothPreDb.fill(-96.0f);
    smoothPostDb.fill(-96.0f);
    peakHoldDb.fill(-96.0f);
    sixBandDb.fill(-84.0f);
    setMouseCursor(juce::MouseCursor::CrosshairCursor);
}

float SpectrumEqComponent::freqToX(float freq) const
{
    const float usable = std::max(1.0f, static_cast<float>(getWidth()) - padLeft - padRight);
    const float clamped = juce::jlimit(20.0f, 20000.0f, freq);
    const float norm = (std::log10(clamped) - std::log10(20.0f)) / (std::log10(20000.0f) - std::log10(20.0f));
    return padLeft + norm * usable;
}

float SpectrumEqComponent::xToFreq(float x) const
{
    const float usable = std::max(1.0f, static_cast<float>(getWidth()) - padLeft - padRight);
    const float norm = juce::jlimit(0.0f, 1.0f, (x - padLeft) / usable);
    return std::pow(10.0f, std::log10(20.0f) + norm * (std::log10(20000.0f) - std::log10(20.0f)));
}

float SpectrumEqComponent::dbToY(float db) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float norm = (12.0f - db) / 24.0f;
    return padTop + norm * usable;
}

float SpectrumEqComponent::yToDb(float y) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float norm = (y - padTop) / usable;
    return juce::jlimit(-12.0f, 12.0f, 12.0f - norm * 24.0f);
}

float SpectrumEqComponent::specDbToY(float db) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float clamped = juce::jlimit(-84.0f, -4.0f, db);
    const float norm = (-4.0f - clamped) / 80.0f;
    return padTop + norm * usable;
}

void SpectrumEqComponent::setParamPlain(const juce::String& id, float plainVal)
{
    if (auto* param = processor.apvts.getParameter(id))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainVal));
        param->endChangeGesture();
    }
}

void SpectrumEqComponent::updateFromAudio()
{
    constexpr int N = CaliberV2AudioProcessor::kFftSize;
    processor.copyLatestScopeSamples(preTime.data(), postTime.data(), nullptr, nullptr, N);

    std::fill(preFft.begin(), preFft.end(), 0.0f);
    std::fill(postFft.begin(), postFft.end(), 0.0f);
    std::copy(preTime.begin(), preTime.end(), preFft.begin());
    std::copy(postTime.begin(), postTime.end(), postFft.begin());

    window.multiplyWithWindowingTable(preFft.data(), N);
    window.multiplyWithWindowingTable(postFft.data(), N);

    fft.performFrequencyOnlyForwardTransform(preFft.data());
    fft.performFrequencyOnlyForwardTransform(postFft.data());

    const double sr = processor.getLastSampleRate();
    const double nyquist = sr * 0.5;
    const int bins = N / 2;
    const float scale = 2.0f / static_cast<float>(N);

    for (int i = 0; i < kSpecPoints; ++i)
    {
        const float norm = static_cast<float>(i) / static_cast<float>(kSpecPoints - 1);
        const float f = std::pow(10.0f, std::log10(20.0f) + norm * (std::log10(20000.0f) - std::log10(20.0f)));
        const float binF = static_cast<float>((f / nyquist) * bins);
        const int b0 = juce::jlimit(1, bins - 1, static_cast<int>(binF));
        const int b1 = juce::jlimit(1, bins - 1, b0 + 1);
        const float frac = binF - static_cast<float>(b0);

        const float preMag  = (preFft[static_cast<size_t>(b0)] * (1.0f - frac) + preFft[static_cast<size_t>(b1)] * frac) * scale;
        const float postMag = (postFft[static_cast<size_t>(b0)] * (1.0f - frac) + postFft[static_cast<size_t>(b1)] * frac) * scale;

        const float preDb  = juce::Decibels::gainToDecibels(preMag, -96.0f);
        const float postDb = juce::Decibels::gainToDecibels(postMag, -96.0f);

        smoothPreDb[static_cast<size_t>(i)]  = smoothPreDb[static_cast<size_t>(i)] * 0.72f + preDb * 0.28f;
        smoothPostDb[static_cast<size_t>(i)] = smoothPostDb[static_cast<size_t>(i)] * 0.72f + postDb * 0.28f;

        auto& hold = peakHoldDb[static_cast<size_t>(i)];
        hold = (smoothPostDb[static_cast<size_t>(i)] > hold)
            ? smoothPostDb[static_cast<size_t>(i)]
            : std::max(-96.0f, hold - 0.28f);
    }

    // 6-Band Spectral Energy for Loudness & Scope panel
    static constexpr std::array<std::pair<float, float>, 6> ranges {{
        { 20.0f, 60.0f }, { 60.0f, 250.0f }, { 250.0f, 800.0f },
        { 800.0f, 2500.0f }, { 2500.0f, 8000.0f }, { 8000.0f, 20000.0f }
    }};
    for (size_t b = 0; b < 6; ++b)
    {
        const int b0 = juce::jlimit(1, bins - 1, static_cast<int>((ranges[b].first / nyquist) * bins));
        const int b1 = juce::jlimit(b0, bins - 1, static_cast<int>((ranges[b].second / nyquist) * bins));
        float sumDb = 0.0f;
        int cnt = 0;
        for (int k = b0; k <= b1; ++k)
        {
            sumDb += juce::Decibels::gainToDecibels(postFft[static_cast<size_t>(k)] * scale, -96.0f);
            ++cnt;
        }
        const float avg = cnt > 0 ? (sumDb / static_cast<float>(cnt)) : -84.0f;
        sixBandDb[b] = sixBandDb[b] * 0.75f + avg * 0.25f;
    }

    repaint();
}

void SpectrumEqComponent::paint(juce::Graphics& g)
{
    const float w = static_cast<float>(getWidth());
    const float h = static_cast<float>(getHeight());

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(0.0f, 0.0f, w, h, 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(0.5f, 0.5f, w - 1.0f, h - 1.0f, 5.0f, 1.0f);

    // Frequency gridlines
    static constexpr std::array<float, 10> gridFreqs { 30, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 16000 };
    g.setFont(monoFont(9.5f));
    for (float f : gridFreqs)
    {
        const float x = std::round(freqToX(f)) + 0.5f;
        const bool major = (f == 100.0f || f == 1000.0f || f == 10000.0f);
        g.setColour(major ? juce::Colour(0xff202634) : juce::Colour(0xff161B24));
        g.drawVerticalLine(static_cast<int>(x), padTop, h - padBottom);

        g.setColour(CalibrePalette::textDim);
        const juce::String lbl = f >= 1000.0f ? (juce::String(static_cast<int>(f / 1000.0f)) + "k")
                                              : juce::String(static_cast<int>(f));
        g.drawText(lbl, static_cast<int>(x) - 18, static_cast<int>(h - padBottom) + 4, 36, 14, juce::Justification::centred);
    }

    // dB horizontal gridlines
    static constexpr std::array<float, 5> gridDbs { 12.0f, 6.0f, 0.0f, -6.0f, -12.0f };
    for (float db : gridDbs)
    {
        const float y = std::round(dbToY(db)) + 0.5f;
        g.setColour(db == 0.0f ? juce::Colour(0xff2C3444) : juce::Colour(0xff161B24));
        g.drawHorizontalLine(static_cast<int>(y), padLeft, w - padRight);

        g.setColour(db == 0.0f ? CalibrePalette::textMuted : CalibrePalette::textDim);
        const juce::String lbl = (db > 0.0f ? "+" : "") + juce::String(static_cast<int>(db));
        g.drawText(lbl, 2, static_cast<int>(y) - 7, static_cast<int>(padLeft) - 8, 14, juce::Justification::centredRight);
    }

    // Pre-EQ Ghost Spectrum
    const float usableW = w - padLeft - padRight;
    if (showPreSpectrum)
    {
        juce::Path prePath;
        for (int i = 0; i < kSpecPoints; ++i)
        {
            const float x = padLeft + (static_cast<float>(i) / static_cast<float>(kSpecPoints - 1)) * usableW;
            const float y = specDbToY(smoothPreDb[static_cast<size_t>(i)]);
            if (i == 0) prePath.startNewSubPath(x, y);
            else        prePath.lineTo(x, y);
        }
        g.setColour(juce::Colour::fromFloatRGBA(0.51f, 0.58f, 0.70f, 0.36f));
        g.strokePath(prePath, juce::PathStrokeType(1.1f));
    }

    // Post-EQ Spectrum Fill + Trace + Peak Hold
    {
        juce::Path postStroke, postFill, holdPath;
        postFill.startNewSubPath(padLeft, h - padBottom);
        for (int i = 0; i < kSpecPoints; ++i)
        {
            const float x = padLeft + (static_cast<float>(i) / static_cast<float>(kSpecPoints - 1)) * usableW;
            const float y = specDbToY(smoothPostDb[static_cast<size_t>(i)]);
            const float hy = specDbToY(peakHoldDb[static_cast<size_t>(i)]);
            if (i == 0)
            {
                postStroke.startNewSubPath(x, y);
                holdPath.startNewSubPath(x, hy);
            }
            else
            {
                postStroke.lineTo(x, y);
                holdPath.lineTo(x, hy);
            }
            postFill.lineTo(x, y);
        }
        postFill.lineTo(w - padRight, h - padBottom);
        postFill.closeSubPath();

        juce::ColourGradient grad(CalibrePalette::accent.withAlpha(0.24f), 0.0f, padTop,
                                  CalibrePalette::accent.withAlpha(0.0f), 0.0f, h - padBottom, false);
        g.setGradientFill(grad);
        g.fillPath(postFill);

        g.setColour(CalibrePalette::accent.withAlpha(0.72f));
        g.strokePath(postStroke, juce::PathStrokeType(1.25f));

        g.setColour(CalibrePalette::accentLight.withAlpha(0.26f));
        g.strokePath(holdPath, juce::PathStrokeType(1.0f));
    }

    // Exact Mathematical 7-Band + HPF EQ Frequency Response Curve
    const double sr = processor.getLastSampleRate();
    const float nyquistLimit = static_cast<float>(sr * 0.47);
    const bool globalBypass = processor.apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const bool eqActive = (processor.apvts.getRawParameterValue("eqEnabled")->load() > 0.5f) && !globalBypass;

    const bool hpOn = processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const float hpF = juce::jlimit(10.0f, nyquistLimit, processor.apvts.getRawParameterValue("hpFreq")->load());
    auto cHp = juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, hpOn ? hpF : 10.0f, 0.707f);

    struct BandSnapshot
    {
        bool enabled;
        int type;
        float freq, gain, q;
        juce::dsp::IIR::Coefficients<float>::Ptr coeff;
    };
    std::array<BandSnapshot, CaliberV2AudioProcessor::kNumEqBands> snap {};

    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        auto& b = snap[static_cast<size_t>(i)];
        b.enabled = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "On"))->load() > 0.5f;
        b.type    = static_cast<int>(processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Type"))->load());
        b.freq    = juce::jlimit(20.0f, nyquistLimit, processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Freq"))->load());
        b.gain    = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Gain"))->load();
        b.q       = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Q"))->load();

        const float gainLin = juce::Decibels::decibelsToGain(b.enabled ? b.gain : 0.0f);
        if (b.type == 0)
            b.coeff = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, b.freq, 0.707f, gainLin);
        else if (b.type == 2)
            b.coeff = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, b.freq, 0.707f, gainLin);
        else
            b.coeff = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, b.freq, b.q, gainLin);
    }

    const int zoneIdx = processor.tonalZoneIndex.load();
    if (zoneIdx >= 1 && zoneIdx <= kNumTonalZones)
    {
        const auto& zoneFreqs = kTonalZoneFreqs;
        const auto& targetDb  = kTonalZones[static_cast<size_t>(zoneIdx - 1)].db;
        constexpr int zoneSteps = 220;
        const double logMin = std::log10(20.0);
        const double logMax = std::log10(20000.0);

        auto sampleZoneDb = [&](double freq) -> float
        {
            const double lf = std::log10(juce::jlimit(20.0, 20000.0, freq));
            const double f0 = std::log10(static_cast<double>(zoneFreqs[0]));
            const double f7 = std::log10(static_cast<double>(zoneFreqs[7]));
            if (lf <= f0) return targetDb[0];
            if (lf >= f7) return targetDb[7];

            for (size_t b = 0; b < 7; ++b)
            {
                const double la = std::log10(static_cast<double>(zoneFreqs[b]));
                const double lb = std::log10(static_cast<double>(zoneFreqs[b + 1]));
                if (lf >= la && lf <= lb)
                {
                    const float t = static_cast<float>((lf - la) / (lb - la));
                    // Smoothstep interpolation in log-frequency space to avoid blocky shelves
                    const float s = t * t * (3.0f - 2.0f * t);
                    return targetDb[b] + (targetDb[b + 1] - targetDb[b]) * s;
                }
            }
            return targetDb[0];
        };

        juce::Path zoneBand;
        for (int i = 0; i < zoneSteps; ++i)
        {
            const float norm = static_cast<float>(i) / static_cast<float>(zoneSteps - 1);
            const double freq = std::pow(10.0, logMin + norm * (logMax - logMin));
            const float x = padLeft + norm * usableW;
            const float yTop = specDbToY(sampleZoneDb(freq) + 3.5f);
            if (i == 0) zoneBand.startNewSubPath(x, yTop);
            else        zoneBand.lineTo(x, yTop);
        }
        for (int i = zoneSteps - 1; i >= 0; --i)
        {
            const float norm = static_cast<float>(i) / static_cast<float>(zoneSteps - 1);
            const double freq = std::pow(10.0, logMin + norm * (logMax - logMin));
            const float x = padLeft + norm * usableW;
            const float yBot = specDbToY(sampleZoneDb(freq) - 3.5f);
            zoneBand.lineTo(x, yBot);
        }
        zoneBand.closeSubPath();
        g.setColour(CalibrePalette::emerald.withAlpha(0.11f));
        g.fillPath(zoneBand);
    }

    juce::Path eqStroke, eqFill;
    const float zeroY = dbToY(0.0f);
    eqFill.startNewSubPath(padLeft, zeroY);

    constexpr int curveSteps = 220;
    for (int i = 0; i < curveSteps; ++i)
    {
        const float norm = static_cast<float>(i) / static_cast<float>(curveSteps - 1);
        const double freq = std::pow(10.0, std::log10(20.0) + norm * (std::log10(20000.0) - std::log10(20.0)));
        double mag = 1.0;
        if (eqActive)
        {
            mag *= cHp->getMagnitudeForFrequency(freq, sr);
            for (const auto& b : snap)
                mag *= b.coeff->getMagnitudeForFrequency(freq, sr);
        }
        const float db = eqActive ? juce::jlimit(-14.0f, 13.5f, juce::Decibels::gainToDecibels(static_cast<float>(mag), -48.0f)) : 0.0f;
        const float x = padLeft + norm * usableW;
        const float y = dbToY(db);

        if (i == 0) eqStroke.startNewSubPath(x, y);
        else        eqStroke.lineTo(x, y);
        eqFill.lineTo(x, y);
    }
    eqFill.lineTo(w - padRight, zeroY);
    eqFill.closeSubPath();

    g.setColour(eqActive ? CalibrePalette::accent.withAlpha(0.11f) : CalibrePalette::textMuted.withAlpha(0.04f));
    g.fillPath(eqFill);
    g.setColour(eqActive ? juce::Colour(0xffF5B55F) : juce::Colour(0xff586274));
    g.strokePath(eqStroke, juce::PathStrokeType(2.0f));

    // Draggable EQ Band Nodes (HP + 1..7)
    auto drawNode = [&](int idx, float freq, float gainDb, bool bandEnabled, const juce::String& lbl) {
        const float nx = freqToX(freq);
        const float ny = dbToY(bandEnabled ? gainDb : 0.0f);
        const bool isSel = (selectedBand == idx);
        const bool active = eqActive && bandEnabled;

        if (isSel)
        {
            g.setColour(CalibrePalette::accent.withAlpha(0.18f));
            g.fillEllipse(nx - 13.0f, ny - 13.0f, 26.0f, 26.0f);
        }

        const float r = isSel ? 8.0f : 6.5f;
        g.setColour(active ? (isSel ? CalibrePalette::accent : juce::Colour(0xff181E29)) : juce::Colour(0xff12161E));
        g.fillEllipse(nx - r, ny - r, r * 2.0f, r * 2.0f);
        g.setColour(active ? CalibrePalette::accentLight : juce::Colour(0xff4E586B));
        g.drawEllipse(nx - r, ny - r, r * 2.0f, r * 2.0f, isSel ? 1.8f : 1.3f);

        g.setFont(monoFont(9.0f, true));
        g.setColour(isSel && active ? CalibrePalette::bgCanvas : (active ? CalibrePalette::accentLight : CalibrePalette::textDim));
        g.drawText(lbl, static_cast<int>(nx) - 10, static_cast<int>(ny) - 6, 20, 12, juce::Justification::centred);
    };

    if (hpOn) drawNode(0, hpF, -3.0f, true, "HP");
    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        const auto& b = snap[static_cast<size_t>(i)];
        drawNode(i + 1, b.freq, b.gain, b.enabled, juce::String(i + 1));
    }

    // Hover Coordinate HUD
    if (hasHover)
    {
        const juce::String fStr = hoverFreq >= 1000.0f
            ? (juce::String(hoverFreq / 1000.0f, hoverFreq >= 10000.0f ? 1 : 2) + " kHz")
            : (juce::String(static_cast<int>(std::round(hoverFreq))) + " Hz");
        const juce::String dStr = (hoverDb >= 0.0f ? "+" : "") + juce::String(hoverDb, 1) + " dB";
        const juce::String hudText = fStr + "  |  " + dStr;

        auto hudRect = juce::Rectangle<float>(w - 322.0f, 8.0f, 152.0f, 22.0f);
        g.setColour(CalibrePalette::bgCanvas.withAlpha(0.92f));
        g.fillRoundedRectangle(hudRect, 4.0f);
        g.setColour(CalibrePalette::border);
        g.drawRoundedRectangle(hudRect, 4.0f, 1.0f);
        g.setFont(monoFont(11.5f, true));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(hudText, hudRect.toNearestInt(), juce::Justification::centred);
    }

    // Bottom-left interaction hint
    g.setFont(uiFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    // Track Print V1: 8-band adaptive mastering curve overlay
    const bool showLiveCurve = processor.liveAutoEnabled.load();
    const bool showScanCurve = !showLiveCurve && processor.trackPrintValid.load() && processor.scanActiveEnabled.load();
    if (showLiveCurve || showScanCurve)
    {
        const auto curveCol = showLiveCurve ? juce::Colour(0xFF00C8A8) : juce::Colour(0xFF00E5FF);
        juce::Path tpPath;
        const float midY = h * 0.5f;
        const float pxPerDb = (h * 0.35f) / 6.0f; // +/-6 dB visual span
        std::array<float, 8> raw;
        for (size_t b = 0; b < 8; ++b)
            raw[b] = processor.liveSmoothOffsetDb[b];
        std::array<float, 8> smoothed;
        smoothed[0] = (raw[0] + raw[0] + raw[1]) / 3.0f;
        for (size_t b = 1; b < 7; ++b)
            smoothed[b] = (raw[b - 1] + raw[b] + raw[b + 1]) / 3.0f;
        smoothed[7] = (raw[6] + raw[7] + raw[7]) / 3.0f;

        for (size_t b = 0; b < 8; ++b)
        {
            const float x = freqToX(kTonalZoneFreqs[b]);
            const float db = juce::jlimit(-4.5f, 4.5f, smoothed[b]);
            const float y = midY - db * pxPerDb;
            if (b == 0) tpPath.startNewSubPath(x, y);
            else        tpPath.lineTo(x, y);
        }
        g.setColour(curveCol.withAlpha(0.75f));
        g.strokePath(tpPath, juce::PathStrokeType(1.6f));
        for (size_t b = 0; b < 8; ++b)
        {
            const float x = freqToX(kTonalZoneFreqs[b]);
            const float db = juce::jlimit(-4.5f, 4.5f, smoothed[b]);
            const float y = midY - db * pxPerDb;
            g.setColour(curveCol.withAlpha(0.95f));
            g.fillEllipse(x - 2.5f, y - 2.5f, 5.0f, 5.0f);
        }
        auto tpBadge = juce::Rectangle<float>(w - 158.0f, 7.0f, 148.0f, 20.0f);
        g.setColour(juce::Colour(0xDD0D131F));
        g.fillRoundedRectangle(tpBadge, 4.0f);
        g.setColour(curveCol.withAlpha(0.55f));
        g.drawRoundedRectangle(tpBadge, 4.0f, 1.0f);
        g.setFont(monoFont(12.5f, true));
        g.setColour(curveCol);
        g.drawText(showLiveCurve ? "LIVE AUTO" : "READ SCAN", tpBadge.toNearestInt(), juce::Justification::centred);
    }

    g.setFont(uiFont(11.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("Drag any of 7 EQ nodes  |  Scroll on Bell nodes for Q  |  Double-click node to flatten",
               static_cast<int>(padLeft) + 4, static_cast<int>(h - padBottom) - 17, 520, 16,
               juce::Justification::centredLeft);

    // V2 8-Band Dynamic EQ frequency ticks, live offset pills & bottom activity strip
    {
        const auto& scanSnap = processor.scanWorker.getLatestSnapshot();
        const bool hasSnap = (scanSnap.version > 0);
        const float stripY = h - padBottom + 3.0f;
        const float maxStripH = 6.0f;
        g.setFont(monoFont(11.5f, true));

        for (int b = 0; b < calibre::v2::kNumDynBands; ++b)
        {
            const float fHz = kTonalZoneFreqs[static_cast<size_t>(b)];
            if (fHz <= 0.0f) continue;
            const float x = freqToX(fHz);
            if (x < padLeft || x > w - padRight) continue;

            const float offsetDb = hasSnap
                ? juce::jlimit(-9.0f, 9.0f, scanSnap.suggestedOffsetDb[static_cast<size_t>(b)])
                : 0.0f;
            const float normMag = juce::jlimit(0.0f, 1.0f, std::abs(offsetDb) / 9.0f);

            g.setColour(juce::Colour(0x38FFB347));
            g.drawVerticalLine(static_cast<int>(std::round(x)), padTop, h - padBottom);

            const float barH = 2.0f + normMag * (maxStripH - 2.0f);
            const juce::Colour bandCol = offsetDb >= 0.0f
                ? juce::Colour(0xFF4ADE80)
                : juce::Colour(0xFFFFB347);
            g.setColour(bandCol.withAlpha(hasSnap ? (0.45f + 0.50f * normMag) : 0.35f));
            g.fillRoundedRectangle(x - 10.0f, stripY + (maxStripH - barH), 20.0f, barH, 2.0f);

            if (hasSnap && std::abs(offsetDb) >= 0.25f)
            {
                const juce::String pill = (offsetDb > 0.0f ? "+" : "") + juce::String(offsetDb, 1);
                const float pillY = padTop + 5.0f;
                g.setColour(juce::Colour(0xE6111622));
                g.fillRoundedRectangle(x - 22.0f, pillY, 44.0f, 18.0f, 4.0f);
                g.setColour(bandCol.withAlpha(0.65f));
                g.drawRoundedRectangle(x - 22.0f, pillY, 44.0f, 18.0f, 4.0f, 1.0f);
                g.setColour(bandCol);
                g.drawText(pill, static_cast<int>(x) - 22, static_cast<int>(pillY), 44, 18,
                           juce::Justification::centred);
            }
        }

        const juce::String tag = hasSnap
            ? ("V2 DYN-8  v" + juce::String(scanSnap.version))
            : juce::String("V2 DYN-8");
        auto dynBadge = juce::Rectangle<float>(w - 158.0f, 30.0f, 148.0f, 20.0f);
        g.setColour(juce::Colour(0xDD0D131F));
        g.fillRoundedRectangle(dynBadge, 4.0f);
        g.setColour(juce::Colour(0xFFFFB347).withAlpha(0.55f));
        g.drawRoundedRectangle(dynBadge, 4.0f, 1.0f);
        g.setFont(monoFont(12.5f, true));
        g.setColour(juce::Colour(0xFFFFB347));
        g.drawText(tag, dynBadge.toNearestInt(), juce::Justification::centred);
    }
}

int SpectrumEqComponent::hitTestNode(juce::Point<float> pos) const
{
    int bestIdx = -1;
    float bestDist = 16.0f;

    auto test = [&](int idx, float freq, float gainDb, bool enabled) {
        const float nx = freqToX(freq);
        const float ny = dbToY(enabled ? gainDb : 0.0f);
        const float d = pos.getDistanceFrom({ nx, ny });
        if (d < bestDist)
        {
            bestDist = d;
            bestIdx = idx;
        }
    };

    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        const bool on = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "On"))->load() > 0.5f;
        const float f = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Freq"))->load();
        const float g = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Gain"))->load();
        test(i + 1, f, g, on);
    }

    if (processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f)
        test(0, processor.apvts.getRawParameterValue("hpFreq")->load(), -3.0f, true);

    return bestIdx;
}

void SpectrumEqComponent::mouseDown(const juce::MouseEvent& e)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 0)
    {
        draggingBand = hit;
        selectedBand = hit;
        if (onBandSelected) onBandSelected(hit);
        repaint();
    }
}

void SpectrumEqComponent::mouseDrag(const juce::MouseEvent& e)
{
    hoverFreq = xToFreq(e.position.x);
    hoverDb   = yToDb(e.position.y);
    hasHover  = true;

    if (draggingBand < 0) return;

    if (draggingBand == 0)
    {
        setParamPlain("hpFreq", juce::jlimit(20.0f, 160.0f, std::round(hoverFreq)));
        setParamPlain("hpEnabled", 1.0f);
    }
    else if (draggingBand >= 1 && draggingBand <= CaliberV2AudioProcessor::kNumEqBands)
    {
        const int bIdx = draggingBand - 1;
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "Freq"), juce::jlimit(25.0f, 18000.0f, std::round(hoverFreq)));
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "Gain"), juce::jlimit(-12.0f, 12.0f, hoverDb));
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "On"), 1.0f);
    }
    repaint();
}

void SpectrumEqComponent::mouseUp(const juce::MouseEvent&)
{
    draggingBand = -1;
}

void SpectrumEqComponent::mouseMove(const juce::MouseEvent& e)
{
    hoverFreq = xToFreq(e.position.x);
    hoverDb   = yToDb(e.position.y);
    hasHover  = true;
    repaint();
}

void SpectrumEqComponent::mouseExit(const juce::MouseEvent&)
{
    hasHover = false;
    repaint();
}

void SpectrumEqComponent::mouseDoubleClick(const juce::MouseEvent& e)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 1 && hit <= CaliberV2AudioProcessor::kNumEqBands)
    {
        setParamPlain(CaliberV2AudioProcessor::eqParamId(hit - 1, "Gain"), 0.0f);
        repaint();
    }
}

void SpectrumEqComponent::mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 1 && hit <= CaliberV2AudioProcessor::kNumEqBands)
    {
        const int bIdx = hit - 1;
        const int type = static_cast<int>(processor.apvts.getRawParameterValue(
            CaliberV2AudioProcessor::eqParamId(bIdx, "Type"))->load());
        if (type == 1)
        {
            const juce::String qId = CaliberV2AudioProcessor::eqParamId(bIdx, "Q");
            const float cur = processor.apvts.getRawParameterValue(qId)->load();
            const float next = juce::jlimit(0.4f, 8.0f, cur + (wheel.deltaY > 0.0f ? 0.2f : -0.2f));
            setParamPlain(qId, next);
            repaint();
        }
    }
}

//==============================================================================
// VectorscopeComponent
//==============================================================================
VectorscopeComponent::VectorscopeComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
}

void VectorscopeComponent::resized()
{
    const int scopeH = std::max(64, getHeight() - 46);
    const int w = std::max(64, getWidth());
    phosphorImage = juce::Image(juce::Image::ARGB, w, scopeH, true);
    juce::Graphics ig(phosphorImage);
    ig.fillAll(CalibrePalette::bgDeep);
}

void VectorscopeComponent::updateFromAudio()
{
    processor.copyLatestScopeSamples(nullptr, nullptr, leftBuf.data(), rightBuf.data(),
                                     static_cast<int>(leftBuf.size()));
    phaseCorrelation = processor.meterPhaseCorr.load();

    if (phosphorImage.isValid())
    {
        juce::Graphics ig(phosphorImage);
        ig.setColour(CalibrePalette::bgDeep.withAlpha(0.32f));
        ig.fillRect(phosphorImage.getBounds());

        const float cx = static_cast<float>(phosphorImage.getWidth()) * 0.5f;
        const float cy = static_cast<float>(phosphorImage.getHeight()) * 0.5f;
        const float radius = std::min(cx, cy) * 0.84f;

        // Slightly faster decay so wide stereo doesn't build a solid box
        ig.setColour(CalibrePalette::bgDeep.withAlpha(0.22f));
        ig.fillRect(phosphorImage.getBounds());

        juce::Path trace;
        bool hasPoint = false;
        float prevX = 0.0f, prevY = 0.0f;

        for (size_t i = 0; i < leftBuf.size(); i += 2)
        {
            const float l = leftBuf[i];
            const float r = rightBuf[i];
            if (!std::isfinite(l) || !std::isfinite(r))
                continue;

            const float side = (l - r) * 0.70710678f;
            const float mid  = (l + r) * 0.70710678f;

            // Keep coordinates within the circular graticule instead of clipping to a square
            float dx = side * radius;
            float dy = -mid * radius;
            const float dist = std::sqrt(dx * dx + dy * dy);
            if (dist > radius && dist > 1e-6f)
            {
                const float s = radius / dist;
                dx *= s;
                dy *= s;
            }

            const float px = cx + dx;
            const float py = cy + dy;

            if (!hasPoint)
            {
                trace.startNewSubPath(px, py);
                hasPoint = true;
            }
            else if (std::abs(px - prevX) < radius * 0.45f && std::abs(py - prevY) < radius * 0.45f)
            {
                trace.lineTo(px, py);
            }
            else
            {
                trace.startNewSubPath(px, py);
            }
            prevX = px;
            prevY = py;
        }

        ig.setColour(CalibrePalette::accent.withAlpha(0.55f));
        ig.strokePath(trace, juce::PathStrokeType(1.15f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    repaint();
}

void VectorscopeComponent::paint(juce::Graphics& g)
{
    const int w = getWidth();
    const int scopeH = std::max(64, getHeight() - 46);
    auto scopeRect = juce::Rectangle<int>(0, 0, w, scopeH);

    if (phosphorImage.isValid())
        g.drawImageAt(phosphorImage, 0, 0);
    else
    {
        g.setColour(CalibrePalette::bgDeep);
        g.fillRect(scopeRect);
    }

    const float cx = static_cast<float>(w) * 0.5f;
    const float cy = static_cast<float>(scopeH) * 0.5f;
    const float radius = std::min(cx, cy) * 0.82f;
    const float diag = radius * 0.7071f;

    g.setColour(juce::Colour(0xff1C222E));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);
    g.drawEllipse(cx - radius * 0.5f, cy - radius * 0.5f, radius, radius, 1.0f);
    g.drawLine(cx, cy - radius, cx, cy + radius, 1.0f);
    g.drawLine(cx - radius, cy, cx + radius, cy, 1.0f);

    g.setColour(juce::Colour(0xff171C26));
    g.drawLine(cx - diag, cy - diag, cx + diag, cy + diag, 1.0f);
    g.drawLine(cx + diag, cy - diag, cx - diag, cy + diag, 1.0f);

    g.setFont(monoFont(9.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("M", static_cast<int>(cx) - 8, static_cast<int>(cy - radius) - 13, 16, 12, juce::Justification::centred);
    g.drawText("L", static_cast<int>(cx - diag) - 14, static_cast<int>(cy - diag) - 11, 14, 12, juce::Justification::centred);
    g.drawText("R", static_cast<int>(cx + diag) + 2,  static_cast<int>(cy - diag) - 11, 14, 12, juce::Justification::centred);

    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(scopeRect.toFloat().reduced(0.5f), 4.0f, 1.0f);

    const int barTop = scopeH + 6;
    const bool good = phaseCorrelation >= 0.35f;
    const bool wide = phaseCorrelation >= 0.0f && !good;
    const juce::Colour statusCol = good ? CalibrePalette::emerald : (wide ? CalibrePalette::accent : CalibrePalette::crimson);
    const juce::String statusTxt = (phaseCorrelation >= 0.0f ? "+" : "") + juce::String(phaseCorrelation, 2)
        + (good ? "  In Phase" : (wide ? "  Wide Stereo" : "  Phase Warning"));

    g.setFont(uiFont(10.5f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("Phase Correlation", 0, barTop, 110, 14, juce::Justification::centredLeft);

    g.setFont(monoFont(10.5f, true));
    g.setColour(statusCol);
    g.drawText(statusTxt, 100, barTop, w - 100, 14, juce::Justification::centredRight);

    auto trackRect = juce::Rectangle<float>(0.0f, static_cast<float>(barTop + 18), static_cast<float>(w), 8.0f);
    g.setColour(juce::Colour(0xff161B24));
    g.fillRoundedRectangle(trackRect, 2.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(trackRect, 2.0f, 1.0f);
    g.setColour(juce::Colour(0xff364054));
    g.drawVerticalLine(w / 2, trackRect.getY(), trackRect.getBottom());

    const float norm = (phaseCorrelation + 1.0f) * 0.5f;
    const float markerX = juce::jlimit(4.0f, static_cast<float>(w) - 4.0f, norm * static_cast<float>(w));
    g.setColour(statusCol);
    g.fillRoundedRectangle(markerX - 3.5f, trackRect.getY() + 1.0f, 7.0f, 6.0f, 1.5f);

    g.setFont(monoFont(9.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("-1", 0, barTop + 27, 20, 11, juce::Justification::centredLeft);
    g.drawText("0",  w / 2 - 10, barTop + 27, 20, 11, juce::Justification::centred);
    g.drawText("+1", w - 20, barTop + 27, 20, 11, juce::Justification::centredRight);
}

//==============================================================================
// StereoMetersComponent
//==============================================================================
StereoMetersComponent::StereoMetersComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
    resetButton.onClick = [this]() { processor.resetMeters(); };
    addAndMakeVisible(resetButton);
}

void StereoMetersComponent::resized()
{
    resetButton.setBounds(getWidth() - 122, getHeight() - 26, 116, 22);
}

void StereoMetersComponent::updateFromAudio()
{
    peakL          = processor.meterPeakL.load();
    peakR          = processor.meterPeakR.load();
    rmsL           = processor.meterRmsL.load();
    rmsR           = processor.meterRmsR.load();
    truePeakMax    = processor.meterTruePeakMax.load();
    momentaryLufs  = processor.meterMomentaryLufs.load();
    shortTermLufs  = processor.meterShortTermLufs.load();
    integratedLufs = processor.meterIntegratedLufs.load();
    dynamicRange   = processor.meterDynamicRange.load();
    lraLu          = processor.meterLraLu.load();
    autoGainDb     = processor.meterAutoGainDb.load();
    compGr         = processor.meterCompGr.load();
    limGr          = processor.meterLimGr.load();
    repaint();
}

void StereoMetersComponent::paint(juce::Graphics& g)
{
    const int w = getWidth();
    const int meterBoxH = std::max(140, getHeight() - 196);
    auto meterBox = juce::Rectangle<int>(0, 0, w, meterBoxH);

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(meterBox.toFloat(), 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(meterBox.toFloat().reduced(0.5f), 5.0f, 1.0f);

    const int barTop = 12;
    const int barH = meterBoxH - 32;
    auto dbToNorm = [](float db) { return juce::jlimit(0.0f, 1.0f, (db + 54.0f) / 54.0f); };

    g.setFont(monoFont(9.0f));
    g.setColour(CalibrePalette::textDim);
    static constexpr std::array<int, 7> ticks { 0, -6, -12, -18, -24, -36, -48 };
    for (int t : ticks)
    {
        const float y = static_cast<float>(barTop) + (1.0f - dbToNorm(static_cast<float>(t))) * static_cast<float>(barH);
        g.drawText(juce::String(t), 4, static_cast<int>(y) - 6, 24, 12, juce::Justification::centredRight);
    }

    auto drawStereoBar = [&](int x, int bw, float peakDb, float rmsDb, const juce::String& lbl) {
        auto r = juce::Rectangle<int>(x, barTop, bw, barH);
        g.setColour(juce::Colour(0xff151A23));
        g.fillRect(r);
        g.setColour(juce::Colour(0xff202634));
        g.drawRect(r);

        juce::ColourGradient grad(CalibrePalette::emerald, 0.0f, static_cast<float>(barTop + barH),
                                  CalibrePalette::crimson, 0.0f, static_cast<float>(barTop), false);
        grad.addColour(0.70, CalibrePalette::emerald);
        grad.addColour(0.86, CalibrePalette::accent);

        const int rmsPx = static_cast<int>(dbToNorm(rmsDb) * static_cast<float>(barH));
        const int pkPx  = static_cast<int>(dbToNorm(peakDb) * static_cast<float>(barH));

        if (rmsPx > 0)
        {
            g.setGradientFill(grad);
            g.fillRect(x + 1, barTop + barH - rmsPx, bw - 2, rmsPx);
        }
        if (pkPx > rmsPx)
        {
            g.setGradientFill(grad);
            g.setOpacity(0.45f);
            g.fillRect(x + 1, barTop + barH - pkPx, bw - 2, pkPx - rmsPx);
            g.setOpacity(1.0f);
        }
        if (pkPx > 2)
        {
            g.setColour(peakDb > -1.0f ? CalibrePalette::crimson : CalibrePalette::accentLight);
            g.fillRect(x + 1, barTop + barH - pkPx, bw - 2, 2);
        }

        g.setFont(monoFont(9.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(lbl, x - 2, barTop + barH + 3, bw + 4, 14, juce::Justification::centred);
    };

    auto drawGrBar = [&](int x, int bw, float grDb, juce::Colour col, const juce::String& lbl) {
        auto r = juce::Rectangle<int>(x, barTop, bw, barH);
        g.setColour(juce::Colour(0xff151A23));
        g.fillRect(r);
        g.setColour(juce::Colour(0xff202634));
        g.drawRect(r);

        const float norm = juce::jlimit(0.0f, 1.0f, std::abs(grDb) / 16.0f);
        const int px = static_cast<int>(norm * static_cast<float>(barH));
        if (px > 0)
        {
            g.setColour(col);
            g.fillRect(x + 1, barTop + 1, bw - 2, std::min(barH - 2, px));
        }

        g.setFont(monoFont(8.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(lbl, x - 4, barTop + barH + 3, bw + 8, 14, juce::Justification::centred);
    };

    const int stereoW = std::max(18, (w - 114) / 2);
    const int xL = 36;
    const int xR = xL + stereoW + 8;
    drawStereoBar(xL, stereoW, peakL, rmsL, "L");
    drawStereoBar(xR, stereoW, peakR, rmsR, "R");

    const int divX = xR + stereoW + 10;
    g.setColour(CalibrePalette::divider);
    g.drawVerticalLine(divX, static_cast<float>(barTop), static_cast<float>(barTop + barH));

    drawGrBar(divX + 10, 18, compGr, CalibrePalette::accent, "CMP");
    drawGrBar(divX + 34, 18, limGr,  CalibrePalette::crimson, "LIM");

    const int cardY = meterBoxH + 10;
    const int cardH = getHeight() - cardY;
    auto card = juce::Rectangle<int>(0, cardY, w, cardH);

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(card.toFloat(), 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(card.toFloat().reduced(0.5f), 5.0f, 1.0f);

    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    const int tIdx = juce::jlimit(0, static_cast<int>(targets.size()) - 1, processor.activeTargetIndex.load());
    const auto& spec = targets[static_cast<size_t>(tIdx)];

    const bool hasInt = integratedLufs > -65.0f;
    const float delta = integratedLufs - spec.targetLufs;
    juce::String statusLabel = "Awaiting Audio";
    juce::Colour statusCol = CalibrePalette::textDim;
    if (hasInt)
    {
        if (std::abs(delta) <= spec.toleranceLufs)
        {
            statusLabel = "On Target";
            statusCol = CalibrePalette::emerald;
        }
        else if (delta > spec.toleranceLufs)
        {
            statusLabel = "Hot (+" + juce::String(delta, 1) + " LU)";
            statusCol = CalibrePalette::accent;
        }
        else
        {
            statusLabel = "Quiet (" + juce::String(delta, 1) + " LU)";
            statusCol = juce::Colour(0xff8FA2C2);
        }
    }

    g.setFont(uiFont(10.5f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("Integrated Loudness", 10, cardY + 7, 130, 14, juce::Justification::centredLeft);

    g.setFont(monoFont(18.0f, true));
    g.setColour(CalibrePalette::textPrimary);
    const juce::String intStr = hasInt ? juce::String(integratedLufs, 1) : "--.-";
    g.drawText(intStr, 10, cardY + 21, 68, 22, juce::Justification::centredLeft);
    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("LUFS", 72, cardY + 26, 40, 14, juce::Justification::centredLeft);

    g.setFont(uiFont(10.5f, true));
    g.setColour(statusCol);
    g.drawText(statusLabel, w - 126, cardY + 10, 116, 14, juce::Justification::centredRight);
    g.setFont(monoFont(9.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("Target " + juce::String(spec.targetLufs, 1) + " LUFS", w - 126, cardY + 26, 116, 14, juce::Justification::centredRight);

    const int r2Y = cardY + 50;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r2Y, 1.0f, static_cast<float>(w - 1));
    g.drawVerticalLine(w / 2, static_cast<float>(r2Y), static_cast<float>(r2Y + 92));

    auto drawCell = [&](int cx, int cy, int cw, const juce::String& title, const juce::String& val,
                        const juce::String& unit, juce::Colour valCol) {
        g.setFont(uiFont(10.0f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(title, cx + 10, cy + 5, cw - 14, 13, juce::Justification::centredLeft);
        g.setFont(monoFont(13.0f, true));
        g.setColour(valCol);
        g.drawText(val + " " + unit, cx + 10, cy + 20, cw - 14, 18, juce::Justification::centredLeft);
    };

    drawCell(0, r2Y, w / 2, "Short-Term (3s)",
             shortTermLufs > -65.0f ? juce::String(shortTermLufs, 1) : "--.-", "LUFS", CalibrePalette::textPrimary);
    drawCell(w / 2, r2Y, w / 2, "Momentary",
             momentaryLufs > -65.0f ? juce::String(momentaryLufs, 1) : "--.-", "LUFS", CalibrePalette::textPrimary);

    const int r3Y = r2Y + 46;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r3Y, 1.0f, static_cast<float>(w - 1));

    const bool tpOver = truePeakMax > spec.maxTruePeak + 0.05f;
    drawCell(0, r3Y, w / 2, "True Peak Max",
             truePeakMax > -90.0f ? juce::String(truePeakMax, 2) : "-inf", "dBTP",
             tpOver ? CalibrePalette::crimson : CalibrePalette::textPrimary);
    const juce::String dynTxt = (dynamicRange > 0.1f ? juce::String(dynamicRange, 1) : "--.-")
        + " / " + (lraLu > 0.1f ? juce::String(lraLu, 1) : "--.-");
    drawCell(w / 2, r3Y, w / 2, "PLR / LRA (R128)",
             dynTxt, "LU", CalibrePalette::textPrimary);

    const int r4Y = r3Y + 46;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r4Y, 1.0f, static_cast<float>(w - 1));
    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("GR: " + juce::String(compGr, 1) + " / " + juce::String(limGr, 1) + " dB",
               10, r4Y + 8, w - 134, 16, juce::Justification::centredLeft);
}

//==============================================================================
// LoudnessScopePanel (Expanded Loudness & Scope View)
//==============================================================================
LoudnessScopePanel::LoudnessScopePanel(CaliberV2AudioProcessor& proc, SpectrumEqComponent& specSource)
    : processor(proc),
      spectrumSource(specSource),
      bigVectorscope(proc),
      sideMeters(proc)
{
    addAndMakeVisible(bigVectorscope);
    addAndMakeVisible(sideMeters);
}

void LoudnessScopePanel::updateFromAudio()
{
    bigVectorscope.updateFromAudio();
    sideMeters.updateFromAudio();
    repaint();
}

void LoudnessScopePanel::resized()
{
    auto area = getLocalBounds().reduced(16, 14);
    const int rightW = 290;
    const int leftW  = std::max(340, (area.getWidth() - rightW - 28) / 2);

    auto rightCol = area.removeFromRight(rightW);
    area.removeFromRight(14);
    auto leftCol = area.removeFromLeft(leftW);
    area.removeFromLeft(14);
    auto midCol = area;

    bigVectorscope.setBounds(leftCol.removeFromTop(330).reduced(14, 38).withTrimmedTop(2));
    complianceCardBounds = midCol;
    sideMeters.setBounds(rightCol.reduced(14, 40).withTrimmedTop(2));
}

void LoudnessScopePanel::mouseDown(const juce::MouseEvent& e)
{
    if (!complianceCardBounds.contains(e.getPosition()))
        return;

    const int listTop = complianceCardBounds.getY() + 48;
    const int rowH = (complianceCardBounds.getHeight() - 60) / 5;
    if (rowH <= 0) return;
    const int idx = (e.getPosition().y - listTop) / rowH;
    if (idx >= 0 && idx < 5)
    {
        processor.activeTargetIndex.store(idx);
        if (onTargetSelected) onTargetSelected(idx);
        repaint();
    }
}

void LoudnessScopePanel::paint(juce::Graphics& g)
{
    auto area = getLocalBounds().reduced(16, 14);
    const int rightW = 290;
    const int leftW  = std::max(340, (area.getWidth() - rightW - 28) / 2);

    auto rightCol = area.removeFromRight(rightW);
    area.removeFromRight(14);
    auto leftCol = area.removeFromLeft(leftW);
    area.removeFromLeft(14);
    auto midCol = area;

    auto drawCard = [&](juce::Rectangle<int> r, const juce::String& title, const juce::String& sub) {
        g.setColour(CalibrePalette::bgPanel.withAlpha(0.86f));
        g.fillRoundedRectangle(r.toFloat(), 6.0f);
        g.setColour(CalibrePalette::border.withAlpha(0.92f));
        g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 6.0f, 1.0f);
        g.setFont(uiFont(13.0f, true));
        g.setColour(CalibrePalette::textPrimary);
        g.drawText(title, r.getX() + 14, r.getY() + 10, r.getWidth() - 120, 20, juce::Justification::centredLeft);
        g.setFont(monoFont(10.0f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(sub, r.getRight() - 150, r.getY() + 12, 136, 16, juce::Justification::centredRight);
        g.setColour(CalibrePalette::divider);
        g.drawHorizontalLine(r.getY() + 36, static_cast<float>(r.getX() + 14), static_cast<float>(r.getRight() - 14));
    };

    auto topScopeCard = leftCol.removeFromTop(330);
    leftCol.removeFromTop(14);
    drawCard(topScopeCard, "Stereo Vectorscope", "Lissajous M/S Field");
    drawCard(leftCol, "Spectral Energy Balance", "Post-Chain dBFS");
    drawCard(midCol, "Platform Delivery Compliance", "Click to set target");
    drawCard(rightCol, "Master Output & LUFS", "ITU-R BS.1770");

    static constexpr std::array<const char*, 6> bandNames  { "Sub", "Bass", "Low-Mid", "Midrange", "Presence", "Air" };
    static constexpr std::array<const char*, 6> bandRanges { "20-60 Hz", "60-250 Hz", "250-800 Hz", "800-2.5k", "2.5k-8k", "8k-20k Hz" };
    const auto& energies = spectrumSource.getSixBandEnergyDb();

    const int bandAreaY = leftCol.getY() + 48;
    const int rowStep = std::max(24, (leftCol.getHeight() - 60) / 6);
    for (int i = 0; i < 6; ++i)
    {
        const int y = bandAreaY + i * rowStep;
        const float db = energies[static_cast<size_t>(i)];
        const float pct = juce::jlimit(0.0f, 1.0f, (db + 84.0f) / 76.0f);

        g.setFont(uiFont(11.5f, true));
        g.setColour(CalibrePalette::textPrimary);
        g.drawText(bandNames[static_cast<size_t>(i)], leftCol.getX() + 16, y, 80, 14, juce::Justification::centredLeft);
        g.setFont(monoFont(9.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(bandRanges[static_cast<size_t>(i)], leftCol.getX() + 16, y + 13, 84, 12, juce::Justification::centredLeft);

        const int barX = leftCol.getX() + 106;
        const int barW = std::max(60, leftCol.getWidth() - 178);
        auto barRect = juce::Rectangle<float>(static_cast<float>(barX), static_cast<float>(y + 8), static_cast<float>(barW), 8.0f);
        g.setColour(CalibrePalette::bgDeep);
        g.fillRoundedRectangle(barRect, 2.0f);
        g.setColour(CalibrePalette::border);
        g.drawRoundedRectangle(barRect, 2.0f, 1.0f);
        g.setColour(CalibrePalette::accent);
        g.fillRoundedRectangle(barRect.withWidth(barRect.getWidth() * pct), 2.0f);

        g.setFont(monoFont(10.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(db > -79.0f ? (juce::String(static_cast<int>(std::round(db))) + " dB") : "--",
                   leftCol.getRight() - 64, y + 5, 48, 14, juce::Justification::centredRight);
    }

    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    const int activeT = processor.activeTargetIndex.load();
    const float curLufs = processor.meterIntegratedLufs.load();
    const float curTp   = processor.meterTruePeakMax.load();
    const bool hasLufs  = curLufs > -60.0f;

    const int listTop = midCol.getY() + 48;
    const int rowH = (midCol.getHeight() - 60) / 5;
    for (int i = 0; i < 5; ++i)
    {
        const auto& spec = targets[static_cast<size_t>(i)];
        auto row = juce::Rectangle<int>(midCol.getX() + 10, listTop + i * rowH, midCol.getWidth() - 20, rowH - 6);
        const bool selected = (i == activeT);

        if (selected)
        {
            g.setColour(juce::Colour(0xff191E28).withAlpha(0.92f));
            g.fillRoundedRectangle(row.toFloat(), 4.0f);
            g.setColour(CalibrePalette::accent.withAlpha(0.45f));
            g.drawRoundedRectangle(row.toFloat(), 4.0f, 1.0f);
        }

        g.setFont(uiFont(12.0f, true));
        g.setColour(selected ? CalibrePalette::accentLight : CalibrePalette::textPrimary);
        g.drawText(spec.name, row.getX() + 10, row.getY() + 6, row.getWidth() - 140, 16, juce::Justification::centredLeft);

        g.setFont(monoFont(10.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(juce::String(static_cast<int>(spec.targetLufs)) + " LUFS  |  " + juce::String(spec.maxTruePeak, 1) + " dBTP",
                   row.getRight() - 150, row.getY() + 7, 140, 15, juce::Justification::centredRight);

        g.setFont(uiFont(10.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(spec.notes, row.getX() + 10, row.getY() + 24, row.getWidth() - 20, 15, juce::Justification::centredLeft);

        const float delta = curLufs - spec.targetLufs;
        const bool lufsPass = hasLufs && std::abs(delta) <= spec.toleranceLufs;
        const bool tpSafe   = curTp <= spec.maxTruePeak + 0.05f;

        g.setFont(monoFont(10.0f));
        g.setColour(!hasLufs ? CalibrePalette::textDim : (lufsPass ? CalibrePalette::emerald : CalibrePalette::accent));
        const juce::String lTxt = !hasLufs ? "Loudness: Waiting"
            : (lufsPass ? ("Loudness: Pass (" + juce::String(delta >= 0 ? "+" : "") + juce::String(delta, 1) + " LU)")
                        : ("Loudness: " + juce::String(delta >= 0 ? "+" : "") + juce::String(delta, 1) + " LU offset"));
        g.drawText(lTxt, row.getX() + 10, row.getY() + 43, 210, 14, juce::Justification::centredLeft);

        g.setColour(tpSafe ? CalibrePalette::emerald : CalibrePalette::crimson);
        g.drawText(tpSafe ? "True Peak: Safe" : "True Peak: Over Ceiling",
                   row.getRight() - 155, row.getY() + 43, 145, 14, juce::Justification::centredRight);
    }
}

//==============================================================================
// Main CaliberV2AudioProcessorEditor
//==============================================================================
CaliberV2AudioProcessorEditor::CaliberV2AudioProcessorEditor(CaliberV2AudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      spectrumEq(p),
      rackMeters(p),
      rackVectorscope(p),
      loudnessScopePanel(p, spectrumEq)
{
    v2MatchScanStrip = std::make_unique<calibre::v2::MatchScanStrip>(
        processor.apvts,
        [this](calibre::v2::ScanMode mode) { processor.startV2Scan(mode, false); },
        [this](calibre::v2::ScanMode mode) { processor.stopV2Scan(mode); },
        [this]() { processor.resetV2Profiles(); },
        [this](bool autoArm) { processor.applyV2MatchToEq(autoArm); });
    addAndMakeVisible(*v2MatchScanStrip);
    setLookAndFeel(&calibreLnf);
    const int savedBgMode = processor.uiBgMode.load();
    if (savedBgMode == 1)
    {
        bgImage = {};
    }
    else if (savedBgMode == 2 && processor.uiBgImagePath.isNotEmpty())
    {
        juce::File bgFile(processor.uiBgImagePath);
        auto loaded = bgFile.existsAsFile() ? juce::ImageFileFormat::loadFrom(bgFile) : juce::Image();
        bgImage = loaded.isValid() ? loaded : juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
    }
    else
    {
        bgImage = juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
    }

    setResizable(true, true);
    setResizeLimits(1180, 770, 1920, 1200);
    setSize(processor.uiEditorWidth.load(), processor.uiEditorHeight.load());

    // Top Navigation Tabs & Live Background Switcher
    tabRackBtn.onClick  = [this]() { switchView(0); };
    tabScopeBtn.onClick = [this]() { switchView(1); };
    tabDynBtn.setClickingTogglesState(true);
    tabDynBtn.onClick = [this]() { switchView(2); };
    addAndMakeVisible(tabDynBtn);
    bgPickerBtn.onClick = [this]() {
        juce::PopupMenu menu;
        menu.addItem(1, "Upload Custom Image...");
        menu.addSeparator();
        menu.addItem(2, "Beach Ocean (Default)");
        menu.addItem(3, "Obsidian Black");
        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&bgPickerBtn), [this](int choice) {
            if (choice == 1)
            {
                bgFileChooser = std::make_unique<juce::FileChooser>(
                    "Select Studio Background Image",
                    juce::File::getSpecialLocation(juce::File::userPicturesDirectory),
                    "*.jpg;*.jpeg;*.png");
                bgFileChooser->launchAsync(
                    juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                    [this](const juce::FileChooser& fc) {
                        auto file = fc.getResult();
                        if (file.existsAsFile())
                        {
                            auto loaded = juce::ImageFileFormat::loadFrom(file);
                            if (loaded.isValid())
                            {
                                bgImage = loaded;
                                processor.uiBgMode.store(2);
                                processor.uiBgImagePath = file.getFullPathName();
                                repaint();
                            }
                        }
                    });
            }
            else if (choice == 2)
            {
                bgImage = juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
                processor.uiBgMode.store(0);
                processor.uiBgImagePath.clear();
                repaint();
            }
            else if (choice == 3)
            {
                bgImage = {};
                processor.uiBgMode.store(1);
                processor.uiBgImagePath.clear();
                repaint();
            }
        });
    };
    auditionBtn.onClick = [this]() {
        processor.setAuditionPlaying(!processor.isAuditionPlaying());
        refreshButtonStates();
        repaint();
    };
    liveInBtn.onClick = [this]() {
        processor.setLiveInputEnabled(!processor.isLiveInputEnabled());
        refreshButtonStates();
        repaint();
    };
    refSourceBtn.onClick = [this]() {
        juce::PopupMenu menu;
        menu.addItem(1, "Load Reference Audio File (WAV/FLAC/MP3)...");
        menu.addSeparator();
        menu.addItem(2, "Built-In Stereo Reference Mix");
        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&refSourceBtn), [this](int choice) {
            if (choice == 1)
            {
                refFileChooser = std::make_unique<juce::FileChooser>(
                    "Select Reference Audio Track",
                    juce::File::getSpecialLocation(juce::File::userMusicDirectory),
                    "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");
                refFileChooser->launchAsync(
                    juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                    [this](const juce::FileChooser& fc) {
                        auto file = fc.getResult();
                        if (file.existsAsFile() && processor.loadReferenceAudioFile(file))
                        {
                            refreshButtonStates();
                            repaint();
                        }
                    });
            }
            else if (choice == 2)
            {
                processor.useBuiltInReferenceMix();
                processor.setAuditionPlaying(true);
                refreshButtonStates();
                repaint();
            }
        });
    };

    addAndMakeVisible(tabRackBtn);
    addAndMakeVisible(tabScopeBtn);
    addAndMakeVisible(bgPickerBtn);
    auditionScrubSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    auditionScrubSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    auditionScrubSlider.setRange(0.0, 1.0, 0.0005);
    auditionScrubSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff1C222D));
    auditionScrubSlider.setColour(juce::Slider::trackColourId, CalibrePalette::emerald);
    auditionScrubSlider.setColour(juce::Slider::thumbColourId, CalibrePalette::accentLight);
    auditionScrubSlider.onDragStart = [this]() { isScrubbingAudition = true; };
    auditionScrubSlider.onDragEnd   = [this]() {
        processor.setAuditionNormalizedPosition(static_cast<float>(auditionScrubSlider.getValue()));
        isScrubbingAudition = false;
    };
    auditionScrubSlider.onValueChange = [this]() {
        if (isScrubbingAudition)
            processor.setAuditionNormalizedPosition(static_cast<float>(auditionScrubSlider.getValue()));
    };

    addAndMakeVisible(auditionBtn);
    addAndMakeVisible(liveInBtn);
    addAndMakeVisible(refSourceBtn);
        scanMixBtn.setTooltip("Left-click: Start/Stop Track Print scan | Right-click: Choose scan length (6s / 12s / Max)");
    scanMixBtn.onClick = [this]() { processor.startOrStopTrackPrintScan(); };

    struct RightClickScanListener : juce::MouseListener
    {
        CaliberV2AudioProcessor& proc;
        juce::TextButton& btn;
        RightClickScanListener(CaliberV2AudioProcessor& p, juce::TextButton& b) : proc(p), btn(b) {}
        void mouseDown(const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu())
            {
                juce::PopupMenu modeMenu;
                const int mode = proc.trackPrintScanMode.load();
                modeMenu.addItem(1, "Standard (6s)",    true, mode == 0);
                modeMenu.addItem(2, "2X (12s)",         true, mode == 1);
                modeMenu.addItem(3, "Max (Full Track)", true, mode == 2);
                modeMenu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&btn),
                    [this](int res) {
                        if (res >= 1 && res <= 3)
                            proc.trackPrintScanMode.store(res - 1);
                    });
            }
        }
    };
    static std::unique_ptr<RightClickScanListener> scanModeMouseListener;
    scanModeMouseListener = std::make_unique<RightClickScanListener>(processor, scanMixBtn);
    scanMixBtn.addMouseListener(scanModeMouseListener.get(), false);
        addAndMakeVisible(scanMixBtn);

    liveAutoBtn.setClickingTogglesState(true);
    liveAutoBtn.setTooltip("Continuously adapts Modules 01-05 in real time (~400ms window, silence freeze, smooth glide)");
    liveAutoBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00c8a8));
    liveAutoBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xff0d1117));
    liveAutoBtn.onClick = [this]() {
        const bool on = liveAutoBtn.getToggleState();
        if (on)
        {
            processor.trackPrintScanning.store(false);
            processor.scanActiveEnabled.store(false);
            scanToggleBtn.setToggleState(false, juce::dontSendNotification);
            processor.liveSmoothOffsetDb.fill(0.0f);
            processor.captureBaseEqGains();
            processor.liveAutoEnabled.store(true);
        }
        else
        {
            processor.liveAutoEnabled.store(false);
            processor.liveSmoothOffsetDb.fill(0.0f);
            for (int i = 0; i < 7; ++i)
                if (auto* p = processor.apvts.getParameter("eqB" + juce::String(i + 1) + "Gain"))
                    p->setValueNotifyingHost(p->convertTo0to1(processor.basePresetEqGainDb[static_cast<size_t>(i)]));
        }
        spectrumEq.repaint();
    };
    scanToggleBtn.setClickingTogglesState(true);
    scanToggleBtn.setToggleState(processor.scanActiveEnabled.load(), juce::dontSendNotification);
    scanToggleBtn.setTooltip("Toggle loaded Track Print scan curve & EQ match ON/OFF");
    scanToggleBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff38bdf8));
    scanToggleBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xff0d1117));
    scanToggleBtn.onClick = [this]() {
        const bool on = scanToggleBtn.getToggleState();
        if (on)
        {
            if (!processor.trackPrintValid.load())
            {
                scanToggleBtn.setToggleState(false, juce::dontSendNotification);
                processor.scanActiveEnabled.store(false);
                return;
            }
            processor.liveAutoEnabled.store(false);
            liveAutoBtn.setToggleState(false, juce::dontSendNotification);
            processor.liveSmoothOffsetDb = processor.trackPrintOffsetDb;
            processor.scanActiveEnabled.store(true);
            processor.applyTrackPrintToEq();
        }
        else
        {
            processor.scanActiveEnabled.store(false);
            processor.liveSmoothOffsetDb.fill(0.0f);
            const int pIdx = processor.activePresetIndex.load();
            if (pIdx >= 0)
                processor.applyFactoryPreset(pIdx);
            else
            {
                for (int i = 0; i < 7; ++i)
                    if (auto* p = processor.apvts.getParameter("eqB" + juce::String(i + 1) + "Gain"))
                        p->setValueNotifyingHost(p->convertTo0to1(processor.basePresetEqGainDb[static_cast<size_t>(i)]));
            }
        }
        spectrumEq.repaint();
    };
    addAndMakeVisible(scanToggleBtn);
    addAndMakeVisible(liveAutoBtn);

    exportWavBtn.setTooltip("Export processed 24-bit WAV of the loaded audition track (includes Modules 01-05 & LIVE AUTO)");
    exportWavBtn.onClick = [this]() {
        exportChooser = std::make_unique<juce::FileChooser>(
            "Export Mastered WAV (24-bit)",
            juce::File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile("CaliberV2_Export.wav"),
            "*.wav");
        const auto flags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting;
        exportChooser->launchAsync(flags, [this](const juce::FileChooser& fc) {
            auto dest = fc.getResult();
            if (dest == juce::File()) return;
            if (!dest.hasFileExtension(".wav"))
                dest = dest.withFileExtension(".wav");

            juce::String err;
            const bool ok = processor.exportProcessedWav(dest, err);
            if (!ok)
                juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon, "Export Failed", err);
            else
                juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::InfoIcon, "Export Complete",
                    "Saved 24-bit mastered WAV to:\n" + dest.getFullPathName());
        });
    };
    addAndMakeVisible(exportWavBtn);
    matchAmtSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    matchAmtSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 36, 18);
    matchAmtSlider.setRange(0.0, 100.0, 1.0);
    matchAmtSlider.setValue(juce::jlimit(0.0, 100.0, processor.trackPrintMatchAmt.load() * 100.0), juce::dontSendNotification);
    matchAmtSlider.setTextValueSuffix("%");
    matchAmtSlider.setTooltip("Track Print Match Amount (0-100%)");
    matchAmtSlider.onValueChange = [this]() {
        processor.trackPrintMatchAmt.store(static_cast<float>(matchAmtSlider.getValue() * 0.01));
        if (processor.liveAutoEnabled.load() || (processor.trackPrintValid.load() && processor.scanActiveEnabled.load()))
            processor.applyTrackPrintToEq();
    };
    addAndMakeVisible(matchAmtSlider);

    savePrintBtn.onClick = [this]() {
        if (!processor.trackPrintValid.load()) return;
        auto dir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                       .getChildFile("CaliberV2").getChildFile("RefPrints");
        dir.createDirectory();
        printFileChooser = std::make_unique<juce::FileChooser>(
            "Save Reference Track Print", dir.getChildFile("Reference.mp"), "*.mp");
        printFileChooser->launchAsync(
            juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
            [this](const juce::FileChooser& fc) {
                auto f = fc.getResult();
                if (f != juce::File{})
                    processor.saveTrackPrintToFile(f.withFileExtension(".mp"));
            });
    };
    addAndMakeVisible(savePrintBtn);

    loadPrintBtn.onClick = [this]() {
        auto dir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                       .getChildFile("CaliberV2").getChildFile("RefPrints");
        dir.createDirectory();
        printFileChooser = std::make_unique<juce::FileChooser>(
            "Load Reference Track Print", dir, "*.mp");
        printFileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                auto f = fc.getResult();
                if (f.existsAsFile())
                    processor.loadTrackPrintFromFile(f);
            });
    };
    addAndMakeVisible(loadPrintBtn);

    matchPrintBtn.setTooltip("Re-apply the current Track Print to the 7-band EQ");
    matchPrintBtn.onClick = [this]() {
        if (processor.trackPrintValid.load())
        {
            processor.scanActiveEnabled.store(true);
            scanToggleBtn.setToggleState(true, juce::dontSendNotification);
            processor.applyTrackPrintToEq();
        }
    };
    addAndMakeVisible(matchPrintBtn);
    auditionTimeLabel.setText("0:00 / 0:08", juce::dontSendNotification);
    auditionTimeLabel.setFont(monoFont(11.0f, true));
    auditionTimeLabel.setColour(juce::Label::textColourId, CalibrePalette::textMuted);
    auditionTimeLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(auditionScrubSlider);
    addAndMakeVisible(auditionTimeLabel);

    // Global Factory Presets Dropdown (Nested Folders: Mastering, Vocals, Guitar, Keys, Bass, Drums)
    const auto& presets = CaliberV2AudioProcessor::getFactoryPresets();
    presetBox.clear(juce::dontSendNotification);
    if (auto* root = presetBox.getRootMenu())
    {
        // 1. Genre & Mastering folders (top level)
        static constexpr std::array<const char*, 7> masterCats {
            "Mastering", "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock"
        };
        for (const char* cat : masterCats)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < static_cast<int>(presets.size()); ++i)
            {
                const auto& pr = presets[static_cast<size_t>(i)];
                if (std::strcmp(pr.category, cat) == 0)
                    sub.addItem(i + 1, juce::String(pr.name) + " (" + juce::String(pr.targetLufs, 0) + " LUFS)");
            }
            if (sub.getNumItems() > 0)
                root->addSubMenu(cat, sub);
        }

        // 2. Instruments folder (nested submenus)
        juce::PopupMenu instrumentsMenu;
        static constexpr std::array<const char*, 5> instCats {
            "Vocals", "Guitar", "Bass", "Keys", "Drums"
        };
        for (const char* cat : instCats)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < static_cast<int>(presets.size()); ++i)
            {
                const auto& pr = presets[static_cast<size_t>(i)];
                if (std::strcmp(pr.category, cat) == 0)
                    sub.addItem(i + 1, juce::String(pr.name) + " (" + juce::String(pr.targetLufs, 0) + " LUFS)");
            }
            if (sub.getNumItems() > 0) root->addSubMenu(cat, sub);
        }
        // Flattened Instruments to 1-level submenus so ComboBox selects all 120 items reliably
    }
    presetBox.setSelectedId(processor.activePresetIndex.load() + 1, juce::dontSendNotification);
    presetBox.onChange = [this]() {
        const int idx = presetBox.getSelectedId() - 1;
        if (idx >= 0) {
            processor.applyFactoryPreset(idx);
            liveAutoBtn.setToggleState(false, juce::dontSendNotification);
            scanToggleBtn.setToggleState(false, juce::dontSendNotification);
            const int pickerId = idx + 1;
            eqPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            compPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            satPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            imgPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            limPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            refreshButtonStates();
            spectrumEq.repaint();
        }
    };
    addAndMakeVisible(presetBox);
    addAndMakeVisible(savePresetBtn);
    addAndMakeVisible(loadPresetBtn);
    addAndMakeVisible(userPresetBox);

    userPresetBox.setTextWhenNothingSelected("User Presets...");
    userPresetBox.onChange = [this]
    {
        const int idx = userPresetBox.getSelectedItemIndex();
        if (idx >= 0 && idx < userPresetFiles.size())
            
        refreshUserPresets();
    };

    savePresetBtn.onClick = [this]
    {
        auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                       .getChildFile("Caliber V2").getChildFile("Presets");
        if (!dir.exists()) dir.createDirectory();

        presetFileChooser = std::make_unique<juce::FileChooser>(
            "Save Caliber V2 Preset",
            dir.getChildFile("MyPreset.xml"),
            "*.xml");

        auto flags = juce::FileBrowserComponent::saveMode
                   | juce::FileBrowserComponent::canSelectFiles
                   | juce::FileBrowserComponent::warnAboutOverwriting;

        presetFileChooser->launchAsync(flags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                auto saved = file.withFileExtension(".xml");
                if (processor.savePresetToFile(saved))
                    refreshUserPresets();
            }
        });
    };

    loadPresetBtn.onClick = [this]
    {
        auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                       .getChildFile("Caliber V2").getChildFile("Presets");
        if (!dir.exists()) dir.createDirectory();

        presetFileChooser = std::make_unique<juce::FileChooser>(
            "Load Caliber V2 Preset",
            dir,
            "*.xml");

        auto flags = juce::FileBrowserComponent::openMode
                   | juce::FileBrowserComponent::canSelectFiles;

        presetFileChooser->launchAsync(flags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file.existsAsFile())
                
        refreshUserPresets();
        });
    };

    refreshUserPresets();

    // Loudness Target Spec Dropdown
    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    for (int i = 0; i < static_cast<int>(targets.size()); ++i)
        targetBox.addItem(juce::String(targets[static_cast<size_t>(i)].shortName)
                          + " LUFS | " + juce::String(targets[static_cast<size_t>(i)].maxTruePeak, 1) + " dBTP", i + 1);
    targetBox.setSelectedId(processor.activeTargetIndex.load() + 1, juce::dontSendNotification);
        // Sync module preset boxes on slot switch
        eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
        compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
        satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
        imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
        limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);
    targetBox.onChange = [this]() {
        const int idx = targetBox.getSelectedId() - 1;
        if (idx >= 0) processor.activeTargetIndex.store(idx);
    };
    addAndMakeVisible(targetBox);

    // Per-Module Preset Pickers (Modules 1-5: Mastering + Vocals, Guitar, Piano, Drums, Bass)
    auto setupModulePresetBox = [this](juce::ComboBox& box, const auto& presets, auto applyFn) {
        box.clear(juce::dontSendNotification);
        if (auto* root = box.getRootMenu())
        {
            auto addCatMenu = [&](juce::PopupMenu& parent, const char* cat)
            {
                juce::PopupMenu sub;
                for (int i = 0; i < static_cast<int>(presets.size()); ++i)
                {
                    if (std::strcmp(presets[static_cast<size_t>(i)].category, cat) == 0)
                        sub.addItem(i + 1, presets[static_cast<size_t>(i)].name);
                }
                if (sub.getNumItems() > 0)
                    parent.addSubMenu(cat, sub);
            };

            addCatMenu(*root, "Mastering");

            juce::PopupMenu instrumentsMenu;
            for (const char* cat : { "Vocals", "Guitar", "Bass", "Keys", "Drums" })
                addCatMenu(*root, cat);
            // Flattened Instruments to 1-level submenus so ComboBox selects all 120 items reliably

            for (const char* cat : { "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock" })
                addCatMenu(*root, cat);
        }
        box.setTextWhenNothingSelected("Presets...");
        box.onChange = [&box, applyFn]() {
            const int idx = box.getSelectedId() - 1;
            if (idx >= 0) applyFn(idx);
        };
        addAndMakeVisible(box);
    };

    setupModulePresetBox(eqPresetBox,   CaliberV2AudioProcessor::getEqPresets(),   [this](int i) { processor.liveAutoEnabled.store(false); processor.scanActiveEnabled.store(false); liveAutoBtn.setToggleState(false, juce::dontSendNotification); scanToggleBtn.setToggleState(false, juce::dontSendNotification); processor.uiEqPresetId.store(i + 1); processor.applyEqPreset(i); spectrumEq.repaint(); });
    setupModulePresetBox(compPresetBox, CaliberV2AudioProcessor::getCompPresets(), [this](int i) { processor.uiCompPresetId.store(i + 1); processor.applyCompPreset(i); });
    setupModulePresetBox(satPresetBox,  CaliberV2AudioProcessor::getSatPresets(),  [this](int i) { processor.uiSatPresetId.store(i + 1);  processor.applySatPreset(i); });
    setupModulePresetBox(imgPresetBox,  CaliberV2AudioProcessor::getImgPresets(),  [this](int i) { processor.uiImgPresetId.store(i + 1);  processor.applyImgPreset(i); });
    setupModulePresetBox(limPresetBox,  CaliberV2AudioProcessor::getLimPresets(),  [this](int i) { processor.uiLimPresetId.store(i + 1);  processor.applyLimPreset(i); });
    if (processor.uiEqPresetId.load() > 0)   eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
    if (processor.uiCompPresetId.load() > 0) compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
    if (processor.uiSatPresetId.load() > 0)  satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
    if (processor.uiImgPresetId.load() > 0)  imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
    if (processor.uiLimPresetId.load() > 0)  limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);

    // A / B Comparison Controls
    auto syncAfterSlotSwitch = [this]() {
        matchAmtSlider.setValue(juce::jlimit(0.0, 100.0, processor.trackPrintMatchAmt.load() * 100.0), juce::dontSendNotification);
        presetBox.setSelectedId(processor.activePresetIndex.load() + 1, juce::dontSendNotification);
        targetBox.setSelectedId(processor.activeTargetIndex.load() + 1, juce::dontSendNotification);
        // Sync module preset boxes on slot switch
        eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
        compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
        satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
        imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
        limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);
        const int z = processor.tonalZoneIndex.load();
        if (z >= 1 && z <= kNumTonalZones)
        {
            tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(z - 1)].name);
            tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
        }
        else
        {
            tonalZoneBtn.setButtonText("Zone: Off");
            tonalZoneBtn.setToggleState(false, juce::dontSendNotification);
        }
        selectEqInspectorBand(selectedEqBand);
        refreshButtonStates();
        spectrumEq.repaint();
    };
    slotABtn.onClick = [this, syncAfterSlotSwitch]() { processor.selectSlot(0); syncAfterSlotSwitch(); };
    slotBBtn.onClick = [this, syncAfterSlotSwitch]() { processor.selectSlot(1); syncAfterSlotSwitch(); };
    copySlotBtn.onClick = [this]() { processor.copyActiveSlotToOther(); };
    addAndMakeVisible(slotABtn);
    addAndMakeVisible(slotBBtn);
    addAndMakeVisible(copySlotBtn);

    for (auto* b : { &monoBtn, &dimBtn, &autoGainBtn, &deltaSoloBtn, &bypassBtn,
                     &eqPowerBtn, &compPowerBtn, &satPowerBtn, &imgPowerBtn, &limPowerBtn,
                     &phaseInvertBtn, &swapLrBtn, &monoMakerBtn, &hpEngageBtn, &eqBandEngageBtn,
                     &limLookaheadBtn })
        addAndMakeVisible(*b);

    monoAtt         = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "monoCheck", monoBtn);
    dimAtt          = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "dimEnabled", dimBtn);
    autoGainAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "autoGainMatch", autoGainBtn);
    deltaSoloAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "deltaSolo", deltaSoloBtn);
    bypassAtt       = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "globalBypass", bypassBtn);
    eqPowerAtt      = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "eqEnabled", eqPowerBtn);
    compPowerAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "compEnabled", compPowerBtn);
    satPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "satEnabled", satPowerBtn);
    imgPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "imgEnabled", imgPowerBtn);
    limPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "limEnabled", limPowerBtn);
    phaseAtt        = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "phaseInvert", phaseInvertBtn);
    swapAtt         = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "swapLR", swapLrBtn);
    monoMakerAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "monoMakerOn", monoMakerBtn);
    hpEngageAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "hpEnabled", hpEngageBtn);
    limLookaheadAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "limLookahead", limLookaheadBtn);
    compAutoRelAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "compAutoRel", compAutoRelBtn);
    addAndMakeVisible(compAutoRelBtn);

    ditherBox.addItem("Dither Off",    1);
    ditherBox.addItem("24-Bit TPDF",   2);
    ditherBox.addItem("16-Bit Shaped", 3);
    addAndMakeVisible(ditherBox);
    ditherAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.apvts, "ditherMode", ditherBox);

    eqBandTypeBox.addItem("Low Shelf",  1);
    eqBandTypeBox.addItem("Bell",       2);
    eqBandTypeBox.addItem("High Shelf", 3);
    addAndMakeVisible(eqBandTypeBox);

    eqBandMsBox.addItem("Stereo",    1);
    eqBandMsBox.addItem("Mid Only",  2);
    eqBandMsBox.addItem("Side Only", 3);
    addAndMakeVisible(eqBandMsBox);

    tonalZoneBtn.onClick = [this]() {
        juce::PopupMenu menu;
        const int current = processor.tonalZoneIndex.load();
        menu.addItem(1000, "Zone: Off", true, current == 0);
        menu.addSeparator();

                auto addZoneCat = [&](juce::PopupMenu& parent, const char* cat)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < kNumTonalZones; ++i)
            {
                if (std::strcmp(kTonalZones[static_cast<size_t>(i)].category, cat) == 0)
                    sub.addItem(i + 1, kTonalZones[static_cast<size_t>(i)].name, true, current == (i + 1));
            }
            if (sub.getNumItems() > 0)
                parent.addSubMenu(cat, sub);
        };

        addZoneCat(menu, "Mastering");

        juce::PopupMenu instrumentsMenu;
        for (const char* cat : { "Vocals", "Guitar", "Bass", "Keys", "Drums" })
            addZoneCat(instrumentsMenu, cat);
        if (instrumentsMenu.getNumItems() > 0)
            menu.addSubMenu("Instruments", instrumentsMenu);

        for (const char* cat : { "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock" })
            addZoneCat(menu, cat);

        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&tonalZoneBtn),
            [this](int result) {
                if (result == 1000)
                {
                    processor.tonalZoneIndex.store(0);
                    tonalZoneBtn.setButtonText("Zone: Off");
                    tonalZoneBtn.setToggleState(false, juce::dontSendNotification);
                    spectrumEq.repaint();
                }
                else if (result >= 1 && result <= kNumTonalZones)
                {
                    processor.tonalZoneIndex.store(result);
        if (result > 0)
            processor.recomputeTrackPrintForZone(result - 1);
        else
            processor.recomputeTrackPrintForZone(-1);
                    tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(result - 1)].name);
                    tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
                    spectrumEq.repaint();
                }
            });
    };
    preTraceBtn.onClick = [this]() {
        const bool next = !spectrumEq.getShowPreSpectrum();
        spectrumEq.setShowPreSpectrum(next);
        processor.uiShowPreSpectrum.store(next);
        preTraceBtn.setButtonText(next ? "Pre-EQ: On" : "Pre-EQ: Off");
        preTraceBtn.setToggleState(next, juce::dontSendNotification);
    };
    {
        const bool initPre = processor.uiShowPreSpectrum.load();
        spectrumEq.setShowPreSpectrum(initPre);
        preTraceBtn.setButtonText(initPre ? "Pre-EQ: On" : "Pre-EQ: Off");
        preTraceBtn.setToggleState(initPre, juce::dontSendNotification);
    }
    {
        const int z = processor.tonalZoneIndex.load();
        if (z >= 1 && z <= kNumTonalZones)
        {
            tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(z - 1)].name);
            tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
        }
    }
    flattenEqBtn.onClick = [this]() { processor.flattenEqBands(); };
    eqBandSoloBtn.onClick = [this]() {
        const int curSolo = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
        const int targetSolo = (curSolo == selectedEqBand + 1) ? 0 : (selectedEqBand + 1);
        setPlainParam("eqSoloBand", static_cast<float>(targetSolo));
        refreshButtonStates();
    };
    addAndMakeVisible(tonalZoneBtn);
    addAndMakeVisible(preTraceBtn);
    addAndMakeVisible(flattenEqBtn);
    addAndMakeVisible(eqBandSoloBtn);

    spectrumEq.onBandSelected = [this](int bandIdx) { selectEqInspectorBand(bandIdx); };
    addAndMakeVisible(spectrumEq);
    addAndMakeVisible(rackMeters);
    addAndMakeVisible(rackVectorscope);

    expandScopeBtn.onClick = [this]() { switchView(1); };
    addAndMakeVisible(expandScopeBtn);

    loudnessScopePanel.onTargetSelected = [this](int idx) {
        targetBox.setSelectedId(idx + 1, juce::dontSendNotification);
    };
    addChildComponent(loudnessScopePanel);

    // 8 Multi-Band EQ Inspector Tabs (HPF + 7 Parametric Bands)
    static constexpr std::array<const char*, 8> eqTabLabels {
        "HPF", "1. Sub", "2. Bass", "3. L-Mid", "4. Mid", "5. U-Mid", "6. Pres", "7. Air"
    };
    for (int i = 0; i < 8; ++i)
    {
        eqBandTabs[static_cast<size_t>(i)].setButtonText(eqTabLabels[static_cast<size_t>(i)]);
        eqBandTabs[static_cast<size_t>(i)].onClick = [this, i]() { selectEqInspectorBand(i); };
        addAndMakeVisible(eqBandTabs[static_cast<size_t>(i)]);
    }

    // Exciter Mode Segmented Buttons
    static constexpr std::array<const char*, 4> satLabels { "Clean", "Tweed", "Tape 15", "Iron" };
    for (int i = 0; i < 4; ++i)
    {
        satModeBtns[static_cast<size_t>(i)].setButtonText(satLabels[static_cast<size_t>(i)]);
        satModeBtns[static_cast<size_t>(i)].onClick = [this, i]() {
            setPlainParam("satMode", static_cast<float>(i));
            refreshButtonStates();
        };
        addAndMakeVisible(satModeBtns[static_cast<size_t>(i)]);
    }

    // Limiter Quick Ceiling Presets
    ceilStreamBtn.onClick = [this]() { setPlainParam("limCeiling", -1.0f); refreshButtonStates(); };
    ceilClubBtn.onClick   = [this]() { setPlainParam("limCeiling", -0.5f); refreshButtonStates(); };
    ceilCdBtn.onClick     = [this]() { setPlainParam("limCeiling", -0.3f); refreshButtonStates(); };
    addAndMakeVisible(ceilStreamBtn);
    addAndMakeVisible(ceilClubBtn);
    addAndMakeVisible(ceilCdBtn);

    // Setup All Rotary Knobs
    setupKnob(inGainK,  "inGain",  "Input Gain",  " dB", true, 0.0);
    setupKnob(outGainK, "outGain", "Output Trim", " dB", true, 0.0);

    setupKnob(hpFreqK,  "hpFreq",  "HPF Cutoff",  " Hz", false, 28.0);
    initKnobVisuals(eqBandFreqK, "Frequency", " Hz", false, 1000.0);
    initKnobVisuals(eqBandGainK, "Gain",      " dB", true,  0.0);
    initKnobVisuals(eqBandQK,    "Q Width",   "",    false, 1.0);
    initKnobVisuals(eqBandDynK,  "Dynamic",   " dB", true,  0.0);

    setupKnob(compThreshK,  "compThresh",  "Threshold", " dB", false, -16.0);
    setupKnob(compRatioK,   "compRatio",   "Ratio",     ":1",  false, 2.0);
    setupKnob(compAttackK,  "compAttack",  "Attack",    " ms", false, 18.0);
    setupKnob(compReleaseK, "compRelease", "Release",   " ms", false, 180.0);
    setupKnob(compKneeK,    "compKnee",    "Knee",      " dB", false, 8.0);
    setupKnob(compMakeupK,  "compMakeup",  "Makeup",    " dB", false, 1.5);
    setupKnob(compMixK,     "compMix",     "Mix",       "%",   false, 75.0);
    setupKnob(compScFreqK,  "compScFreq",  "SC HPF",    " Hz", false, 60.0);

    setupKnob(satDriveK, "satDrive", "Drive",   "%",   false, 18.0);
    setupKnob(satToneK,  "satTone",  "Tone",    " dB", true,  0.0);
    setupKnob(satMixK,   "satMix",   "Wet Mix", "%",   false, 35.0);

    setupKnob(imgWidthK,      "imgWidth",      "Width",      "%",   false, 100.0);
    setupKnob(monoMakerFreqK, "monoMakerFreq", "Mono Maker", " Hz", false, 110.0);
    setupKnob(sideTiltK,      "sideTilt",      "Side Air",   " dB", true,  0.0);

    setupKnob(limDriveK,   "limDrive",   "Maximizer", " dB", false, 3.5);
    setupKnob(limCeilingK, "limCeiling", "Ceiling",   " dB", false, -1.0);
    setupKnob(limReleaseK, "limRelease", "Release",   " ms", false, 85.0);

    selectEqInspectorBand(juce::jlimit(0, 7, processor.uiSelectedEqBand.load()));
    refreshButtonStates();
    startTimerHz(30);
    switchView(juce::jlimit(0, 2, processor.uiActiveView.load()));
}

CaliberV2AudioProcessorEditor::~CaliberV2AudioProcessorEditor()
{
    processor.uiEditorWidth.store(getWidth());
    processor.uiEditorHeight.store(getHeight());
    processor.uiActiveView.store(activeView);
    processor.uiSelectedEqBand.store(selectedEqBand);
    stopTimer();
    setLookAndFeel(nullptr);
}

void CaliberV2AudioProcessorEditor::setPlainParam(const juce::String& id, float plainVal)
{
    if (auto* param = processor.apvts.getParameter(id))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainVal));
        param->endChangeGesture();
    }
}

void CaliberV2AudioProcessorEditor::initKnobVisuals(KnobControl& k, const juce::String& title,
                                                        const juce::String& suffix, bool bipolar, double resetVal)
{
    k.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 15);
    k.slider.setTextValueSuffix(suffix);
    k.slider.setDoubleClickReturnValue(true, resetVal);
    k.slider.setMouseDragSensitivity(145);
    k.slider.getProperties().set("bipolar", bipolar);
    addAndMakeVisible(k.slider);

    k.label.setText(title, juce::dontSendNotification);
    k.label.setJustificationType(juce::Justification::centred);
    k.label.setFont(uiFont(10.5f));
    k.label.setColour(juce::Label::textColourId, CalibrePalette::textMuted);
    addAndMakeVisible(k.label);
}

void CaliberV2AudioProcessorEditor::setupKnob(KnobControl& k, const juce::String& paramId,
                                                  const juce::String& title, const juce::String& suffix,
                                                  bool bipolar, double resetVal)
{
    initKnobVisuals(k, title, suffix, bipolar, resetVal);
    k.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, paramId, k.slider);
}

void CaliberV2AudioProcessorEditor::selectEqInspectorBand(int bandIdx)
{
    selectedEqBand = juce::jlimit(0, CaliberV2AudioProcessor::kNumEqBands, bandIdx);
    spectrumEq.setSelectedBand(selectedEqBand);

    const int curSolo = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
    if (curSolo > 0)
        setPlainParam("eqSoloBand", static_cast<float>(selectedEqBand + 1));

    if (selectedEqBand >= 1)
    {
        const int bIdx = selectedEqBand - 1;
        // Release old attachments before binding to the newly selected band
        eqBandEngageAtt.reset();
        eqBandTypeAtt.reset();
        eqBandMsAtt.reset();
        eqBandFreqK.attachment.reset();
        eqBandGainK.attachment.reset();
        eqBandQK.attachment.reset();
        eqBandDynK.attachment.reset();

        eqBandEngageAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "On"), eqBandEngageBtn);
        eqBandTypeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Type"), eqBandTypeBox);
        eqBandMsAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Ms"), eqBandMsBox);
        eqBandFreqK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Freq"), eqBandFreqK.slider);
        eqBandGainK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Gain"), eqBandGainK.slider);
        eqBandQK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Q"), eqBandQK.slider);
        eqBandDynK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Dyn"), eqBandDynK.slider);
    }

    updateActiveEqInspectorVisibility();
    refreshButtonStates();
}

void CaliberV2AudioProcessorEditor::updateActiveEqInspectorVisibility()
{
    const bool rackVisible = (activeView == 0);
    const bool isHp = (selectedEqBand == 0);
    const bool isBand = (selectedEqBand >= 1);

    auto setK = [rackVisible](KnobControl& k, bool vis) {
        k.slider.setVisible(rackVisible && vis);
        k.label.setVisible(rackVisible && vis);
    };

    hpEngageBtn.setVisible(rackVisible && isHp);
    setK(hpFreqK, isHp);

    eqBandEngageBtn.setVisible(rackVisible && isBand);
    eqBandTypeBox.setVisible(rackVisible && isBand);
    eqBandMsBox.setVisible(rackVisible && isBand);
    setK(eqBandFreqK, isBand);
    setK(eqBandGainK, isBand);
    setK(eqBandQK, isBand);
    setK(eqBandDynK, isBand);
}

void CaliberV2AudioProcessorEditor::switchView(int viewIdx)
{
    activeView = juce::jlimit(0, 2, viewIdx);
    processor.uiActiveView.store(activeView);
    const bool isEq    = (activeView == 0);
    const bool isScope = (activeView == 1);
    const bool isDyn   = (activeView == 2);
    const bool isSide  = isEq || isDyn;

    loudnessScopePanel.setVisible(isScope);

    // Shared right-rail meters & vectorscope (visible on Pages 1 & 3)
    for (auto* c : std::initializer_list<juce::Component*> {
        &rackMeters, &rackVectorscope, &expandScopeBtn })
        c->setVisible(isSide);

    // Page 1: EQ (Module 01) + Input/Output Trim
    for (auto* c : std::initializer_list<juce::Component*> {
        &tonalZoneBtn, &preTraceBtn, &flattenEqBtn, &eqBandSoloBtn, &spectrumEq,
        &eqPowerBtn, &eqPresetBox, &phaseInvertBtn, &swapLrBtn })
        c->setVisible(isEq);

    for (auto& b : eqBandTabs) b.setVisible(isEq);

    for (auto* k : std::initializer_list<KnobControl*> { &inGainK, &outGainK })
    {
        k->slider.setVisible(isEq);
        k->label.setVisible(isEq);
    }

    // Page 3: Dynamics (Modules 02-05)}
    for (auto* c : std::initializer_list<juce::Component*> {
        &compPowerBtn, &satPowerBtn, &imgPowerBtn, &limPowerBtn,
        &compPresetBox, &satPresetBox, &imgPresetBox, &limPresetBox,
        &monoMakerBtn, &limLookaheadBtn, &ceilStreamBtn, &ceilClubBtn, &ceilCdBtn,
        &compAutoRelBtn, &ditherBox })
        c->setVisible(isDyn);

    for (auto& b : satModeBtns) b.setVisible(isDyn);

    for (auto* k : std::initializer_list<KnobControl*> {
        &compThreshK, &compRatioK, &compAttackK, &compReleaseK, &compKneeK, &compMakeupK, &compMixK, &compScFreqK,
        &satDriveK, &satToneK, &satMixK,
        &imgWidthK, &monoMakerFreqK, &sideTiltK,
        &limDriveK, &limCeilingK, &limReleaseK })
    {
        k->slider.setVisible(isDyn);
        k->label.setVisible(isDyn);
    }

    updateActiveEqInspectorVisibility();
    refreshButtonStates();
    repaint();
}

void CaliberV2AudioProcessorEditor::refreshButtonStates()
{
    tabRackBtn.setToggleState(activeView == 0, juce::dontSendNotification);
    tabScopeBtn.setToggleState(activeView == 1, juce::dontSendNotification);
    tabDynBtn.setToggleState(activeView == 2, juce::dontSendNotification);

    const int slot = processor.getActiveSlot();
    slotABtn.setToggleState(slot == 0, juce::dontSendNotification);
    slotBBtn.setToggleState(slot == 1, juce::dontSendNotification);
    copySlotBtn.setButtonText(slot == 0 ? "A->B" : "B->A");

    for (int i = 0; i < 8; ++i)
        eqBandTabs[static_cast<size_t>(i)].setToggleState(i == selectedEqBand, juce::dontSendNotification);

    if (selectedEqBand >= 1)
    {
        const int bIdx = selectedEqBand - 1;
        const int type = static_cast<int>(processor.apvts.getRawParameterValue(
            CaliberV2AudioProcessor::eqParamId(bIdx, "Type"))->load());
        eqBandQK.slider.setEnabled(type == 1);
    }

    const int satMode = static_cast<int>(processor.apvts.getRawParameterValue("satMode")->load());
    for (int i = 0; i < 4; ++i)
        satModeBtns[static_cast<size_t>(i)].setToggleState(i == satMode, juce::dontSendNotification);

    const float ceilVal = processor.apvts.getRawParameterValue("limCeiling")->load();
    ceilStreamBtn.setToggleState(std::abs(ceilVal - (-1.0f)) < 0.05f, juce::dontSendNotification);
    ceilClubBtn.setToggleState(std::abs(ceilVal - (-0.5f)) < 0.05f, juce::dontSendNotification);
    ceilCdBtn.setToggleState(std::abs(ceilVal - (-0.3f)) < 0.05f, juce::dontSendNotification);

    const int soloBand = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
    const bool isSoloed = (soloBand == selectedEqBand + 1);
    eqBandSoloBtn.setToggleState(isSoloed, juce::dontSendNotification);
    eqBandSoloBtn.setButtonText(isSoloed ? "Soloing Band" : "Solo Band");

    const bool bypassed = processor.apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    bypassBtn.setButtonText(bypassed ? "Bypassed" : "Chain Active");

    const bool playing = processor.isAuditionPlaying();
    auditionBtn.setToggleState(playing, juce::dontSendNotification);
    auditionBtn.setButtonText(playing ? "Live Audition" : "Audition");

    const bool liveMonitoring = processor.isLiveInputEnabled();
    liveInBtn.setToggleState(liveMonitoring, juce::dontSendNotification);
}

void CaliberV2AudioProcessorEditor::timerCallback()
{
    const auto& v2MatchSnap = processor.scanWorker.getLatestSnapshot();
    if (v2MatchScanStrip != nullptr) v2MatchScanStrip->updateFromSnapshot(v2MatchSnap);
    juce::ignoreUnused(v2MatchSnap);
    liveAutoBtn.setToggleState(processor.liveAutoEnabled.load(), juce::dontSendNotification);
    scanToggleBtn.setToggleState(processor.scanActiveEnabled.load(), juce::dontSendNotification);

    if (processor.trackPrintScanning.load())
    {
        if (processor.trackPrintScanMode.load() == 2)
        {
            const int secs = static_cast<int>(processor.trackPrintProgress.load());
            scanMixBtn.setButtonText("STOP " + juce::String(secs) + "s");
        }
        else
        {
            const int pct = static_cast<int>(std::round(processor.trackPrintProgress.load() * 100.0f));
            scanMixBtn.setButtonText("SCAN " + juce::String(pct) + "%");
        }
    }
    else if (processor.trackPrintValid.load())
    {
        const int mode = processor.trackPrintScanMode.load();
        scanMixBtn.setButtonText(mode == 2 ? "RESCAN MAX" : (mode == 1 ? "RESCAN 12s" : "RESCAN 6s"));
    }
    else
    {
        const int mode = processor.trackPrintScanMode.load();
        scanMixBtn.setButtonText(mode == 2 ? "SCAN MAX" : (mode == 1 ? "SCAN 12s" : "SCAN 6s"));
    }
    if (!isScrubbingAudition)
        auditionScrubSlider.setValue(processor.getAuditionNormalizedPosition(), juce::dontSendNotification);

    auto fmtTime = [](double sec) {
        const int s = std::max(0, static_cast<int>(std::floor(sec)));
        return juce::String(s / 60) + ":" + juce::String(s % 60).paddedLeft('0', 2);
    };
    const juce::String tStr = fmtTime(processor.getAuditionCurrentSeconds())
        + " / " + fmtTime(processor.getAuditionTotalSeconds());
    if (auditionTimeLabel.getText() != tStr)
        auditionTimeLabel.setText(tStr, juce::dontSendNotification);
    auditionTimeLabel.setColour(juce::Label::textColourId,
        processor.isAuditionPlaying() ? CalibrePalette::emerald : CalibrePalette::textMuted);

    if (processor.pendingTrackPrintApply.exchange(false))
        processor.applyTrackPrintToEq();
    spectrumEq.updateFromAudio();
    if (activeView == 0 || activeView == 2)
    {
        rackMeters.updateFromAudio();
        rackVectorscope.updateFromAudio();
        repaint(eqCardRect.withHeight(34));
        repaint(compCardRect.withHeight(34));
        repaint(imgCardRect.withHeight(34));
        repaint(limCardRect.withHeight(34));
    }
    else
    {
        loudnessScopePanel.updateFromAudio();
    }
    refreshButtonStates();
}

void CaliberV2AudioProcessorEditor::paint(juce::Graphics& g)
{
    // Full-bleed custom studio background with subtle contrast scrim
    if (bgImage.isValid())
    {
        g.drawImage(bgImage, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
        g.fillAll(CalibrePalette::bgCanvas.withAlpha(0.30f));
    }
    else
    {
        g.fillAll(CalibrePalette::bgCanvas);
    }

    // Top Studio Header Bar (44px) + Chain Toolbar (42px)
    g.setColour(CalibrePalette::bgDeep.withAlpha(0.88f));
    g.fillRect(0, 0, getWidth(), 44);
    g.setColour(CalibrePalette::bgPanel.withAlpha(0.86f));
    g.fillRect(0, 44, getWidth(), 78);
    g.setColour(CalibrePalette::border);
    g.drawHorizontalLine(44, 0.0f, static_cast<float>(getWidth()));
    g.drawHorizontalLine(122, 0.0f, static_cast<float>(getWidth()));

    // Zone 1: Emblem Logo + Brand Wordmark
    int titleX = 18;
    static const juce::Image emblemImg = juce::ImageCache::getFromMemory(
        BinaryData::logo_jpg, BinaryData::logo_jpgSize);
    if (emblemImg.isValid())
    {
        juce::Graphics::ScopedSaveState logoSave(g);
        const auto logoRect = juce::Rectangle<float>(14.0f, 6.0f, 32.0f, 32.0f);
        juce::Path clipPath;
        clipPath.addRoundedRectangle(logoRect, 6.0f);
        g.reduceClipRegion(clipPath);
        g.drawImage(emblemImg, logoRect, juce::RectanglePlacement::centred);
        g.setColour(CalibrePalette::accent.withAlpha(0.75f));
        g.drawRoundedRectangle(logoRect, 6.0f, 1.0f);
        titleX = 52;
    }

    g.setFont(uiFont(16.0f, true));
    g.setColour(CalibrePalette::textPrimary);
    g.drawText("Caliber V2", titleX, 0, 150, 44, juce::Justification::centredLeft);

    // Right sample-rate & format caption
    g.setFont(monoFont(10.5f));
    g.setColour(CalibrePalette::textDim);
    const double srKhz = processor.getLastSampleRate() / 1000.0;
    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText(juce::String(srKhz, 1) + " kHz  |  " + processor.getActiveSourceName(),
               auditionTimeLabel.getRight() + 8, 0, getWidth() - auditionTimeLabel.getRight() - 22, 44,
               juce::Justification::centredRight);

    // Toolbar labels
    g.setFont(uiFont(10.5f));
    g.setColour(CalibrePalette::textDim);
    // Preset label removed for cleaner 3-row header
    // Target label removed for cleaner 3-row header

    if (activeView == 1)
        return;

    // Draw Translucent Obsidian Rack Panels
    auto drawPanel = [&](juce::Rectangle<int> r, const juce::String& rightMetric = {}) {
        g.setColour(CalibrePalette::bgPanel.withAlpha(0.86f));
        g.fillRoundedRectangle(r.toFloat(), 6.0f);
        g.setColour(CalibrePalette::border.withAlpha(0.92f));
        g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 6.0f, 1.0f);
        g.setColour(CalibrePalette::divider);
        g.drawHorizontalLine(r.getY() + 34, static_cast<float>(r.getX() + 12), static_cast<float>(r.getRight() - 12));

        if (rightMetric.isNotEmpty())
        {
            g.setFont(monoFont(10.0f));
            g.setColour(CalibrePalette::textMuted);
            g.drawText(rightMetric, r.getRight() - 94, r.getY() + 8, 84, 20, juce::Justification::centredRight);
        }
    };

    const bool hpOn = processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const int hpHz = static_cast<int>(std::round(processor.apvts.getRawParameterValue("hpFreq")->load()));
    const int widthPct = static_cast<int>(std::round(processor.apvts.getRawParameterValue("imgWidth")->load()));

    if (activeView == 0)
    {
        drawPanel(specCardRect);
        drawPanel(eqCardRect, hpOn ? ("HPF " + juce::String(hpHz) + " Hz") : "HPF Off");
        drawPanel(trimCardRect);
    }
    else if (activeView == 2)
    {
        drawPanel(compCardRect, "GR " + juce::String(processor.meterCompGr.load(), 1) + " dB");
        drawPanel(satCardRect, "4x OS");
        drawPanel(imgCardRect, "W " + juce::String(widthPct) + "%");
        drawPanel(limCardRect, "GR " + juce::String(processor.meterLimGr.load(), 1) + " dB");
    }
    drawPanel(metersCardRect, "BS.1770");
    drawPanel(scopeCardRect);

    // Panel Titles that do not use ToggleButtons
    g.setFont(uiFont(12.5f, true));
    g.setColour(CalibrePalette::textPrimary);
    if (activeView == 0) g.drawText("Spectrum Analyzer & 7-Band Parametric Curve", specCardRect.getX() + 14, specCardRect.getY() + 7, 320, 20, juce::Justification::centredLeft);
    if (activeView == 0) g.drawText("Input & Output Trim", trimCardRect.getX() + 14, trimCardRect.getY() + 7, 150, 20, juce::Justification::centredLeft);
    g.drawText("Master Output & LUFS", metersCardRect.getX() + 14, metersCardRect.getY() + 7, 170, 20, juce::Justification::centredLeft);
    g.drawText("Stereo Vectorscope", scopeCardRect.getX() + 14, scopeCardRect.getY() + 7, 160, 20, juce::Justification::centredLeft);

    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("20 Hz - 20 kHz  |  Slot " + juce::String(processor.getActiveSlot() == 0 ? "A" : "B"),
               specCardRect.getX() + 318, specCardRect.getY() + 9, 170, 16, juce::Justification::centredLeft);
}

void CaliberV2AudioProcessorEditor::resized()
{
    const int w = getWidth();
    const int h = getHeight();

    // --- Row 1 (y = 8): Page Tabs + BG + Right Utility Cluster ---
    tabRackBtn.setBounds(178, 8, 64, 28);
    tabScopeBtn.setBounds(246, 8, 134, 28);
    tabDynBtn.setBounds(384, 8, 86, 28);
    bgPickerBtn.setBounds(476, 8, 96, 28);

    int rx = w - 16;
    bypassBtn.setBounds(rx - 98, 8, 98, 28);      rx -= 104;
    deltaSoloBtn.setBounds(rx - 56, 8, 56, 28);   rx -= 62;
    autoGainBtn.setBounds(rx - 86, 8, 86, 28);    rx -= 92;
    dimBtn.setBounds(rx - 68, 8, 68, 28);         rx -= 74;
    monoBtn.setBounds(rx - 58, 8, 58, 28);        rx -= 66;
    copySlotBtn.setBounds(rx - 44, 8, 44, 28);    rx -= 48;
    slotBBtn.setBounds(rx - 28, 8, 28, 28);       rx -= 30;
    slotABtn.setBounds(rx - 28, 8, 28, 28);

    // --- Row 2 (y = 46): Track Print / Scan / Live / Export ---
    int r2x = 16;
    refSourceBtn.setBounds(r2x, 46, 102, 28);     r2x += 108;
    scanMixBtn.setBounds(r2x, 46, 86, 28);        r2x += 92;
    matchAmtSlider.setBounds(r2x, 50, 100, 20);   r2x += 108;
    savePrintBtn.setBounds(r2x, 46, 52, 28);      r2x += 58;
    loadPrintBtn.setBounds(r2x, 46, 52, 28);      r2x += 58;
    matchPrintBtn.setBounds(r2x, 46, 62, 28);     r2x += 72;
    scanToggleBtn.setBounds(r2x, 46, 84, 28);     r2x += 90;
    liveAutoBtn.setBounds(r2x, 46, 62, 28);       r2x += 68;
    exportWavBtn.setBounds(r2x, 46, 68, 28);
    if (v2MatchScanStrip != nullptr)
    {
        const int v2StartX = r2x + 68 + 8;
        const int v2Width  = std::max(0, w - 16 - v2StartX);
        v2MatchScanStrip->setVisible(v2Width >= 180);
        v2MatchScanStrip->setBounds(v2StartX, 46, v2Width, 28);
    }

    // --- Row 3 (y = 84): Presets + Full-Width Audition Transport & Timer ---
    presetBox.setBounds(16, 84, 230, 28);
    targetBox.setBounds(252, 84, 176, 28);
    savePresetBtn.setBounds(434, 84, 48, 28);
    loadPresetBtn.setBounds(486, 84, 48, 28);
    userPresetBox.setBounds(540, 84, 140, 28);

    auditionBtn.setBounds(696, 84, 96, 28);
    liveInBtn.setBounds(798, 84, 68, 28);
    const int timeW = 86;
    const int timeX = w - 16 - timeW;
    const int scrubX = 876;
    auditionScrubSlider.setBounds(scrubX, 88, std::max(60, timeX - scrubX - 8), 20);
    auditionTimeLabel.setBounds(timeX, 84, timeW, 28);
    auto body = juce::Rectangle<int>(0, 122, w, std::max(0, h - 122));
    loudnessScopePanel.setBounds(body);

    // Mastering Rack Layout (9-col left/center + 3-col right meters)
    auto content = body.reduced(14, 12);
    const int rightColW = 286;
    auto rightCol = content.removeFromRight(rightColW);
    content.removeFromRight(12);
    auto leftCol = content;

    // Right Column: Meters + Vectorscope
    const int scopeH = 248;
    scopeCardRect = rightCol.removeFromBottom(scopeH);
    rightCol.removeFromBottom(12);
    metersCardRect = rightCol;

    rackMeters.setBounds(metersCardRect.withTrimmedTop(42).reduced(12, 10));
    expandScopeBtn.setBounds(scopeCardRect.getRight() - 68, scopeCardRect.getY() + 6, 56, 22);
    rackVectorscope.setBounds(scopeCardRect.withTrimmedTop(42).reduced(12, 8));

    // Left Column: Spectrum Canvas + EQ/Trim Row + 2x2 DSP Rack
    const int specH = std::max(210, static_cast<int>(leftCol.getHeight() * 0.33f));
    juce::ignoreUnused(specH);
    const int compactRow1H = 176;
    specCardRect = leftCol.withTrimmedBottom(compactRow1H + 10);
    leftCol.removeFromTop(10);

    flattenEqBtn.setBounds(specCardRect.getRight() - 86, specCardRect.getY() + 6, 76, 22);
    preTraceBtn.setBounds(specCardRect.getRight() - 182, specCardRect.getY() + 6, 90, 22);
    tonalZoneBtn.setBounds(specCardRect.getRight() - 310, specCardRect.getY() + 6, 122, 22);
    spectrumEq.setBounds(specCardRect.withTrimmedTop(40).reduced(10, 8));

    auto row1 = leftCol.removeFromTop(156);
    leftCol.removeFromTop(10);

    const int trimW = std::max(246, row1.getWidth() / 3);
    row1 = leftCol.withTop(specCardRect.getBottom() + 10);
    trimCardRect = row1.removeFromRight(trimW);
    row1.removeFromRight(10);
    eqCardRect = row1;

    const int rackRowH = (leftCol.getHeight() - 10) / 2;
    auto row2 = leftCol.removeFromTop(rackRowH);
    leftCol.removeFromTop(10);
    auto row3 = leftCol;

    const int halfW = (row2.getWidth() - 10) / 2;
    // Page 3: give Modules 02-05 the full leftCol height across 2 even rows
    auto dynArea = body.reduced(14, 12);
    dynArea.removeFromRight(rightColW + 12);
    const int dynRowH = (dynArea.getHeight() - 10) / 2;
    row2 = dynArea.removeFromTop(dynRowH);
    dynArea.removeFromTop(10);
    row3 = dynArea;
    compCardRect = row2.removeFromLeft(halfW);
    row2.removeFromLeft(10);
    satCardRect = row2;

    imgCardRect = row3.removeFromLeft(halfW);
    row3.removeFromLeft(10);
    limCardRect = row3;

    auto placeKnobRow = [](std::initializer_list<KnobControl*> knobs, juce::Rectangle<int> area) {
        const int count = static_cast<int>(knobs.size());
        if (count == 0) return;
        const int slotW = area.getWidth() / count;
        int idx = 0;
        for (auto* k : knobs)
        {
            auto slot = juce::Rectangle<int>(area.getX() + idx * slotW, area.getY(), slotW, area.getHeight());
            k->label.setBounds(slot.removeFromTop(14));
            k->slider.setBounds(slot.reduced(2, 0));
            ++idx;
        }
    };

    // 01. Multi-Band EQ Inspector (8 band tabs + Solo Band + active toggle + filter type + Freq/Gain/Q/Dyn)
    eqPowerBtn.setBounds(eqCardRect.getX() + 10, eqCardRect.getY() + 5, 158, 24);
    eqBandSoloBtn.setBounds(eqCardRect.getRight() - 322, eqCardRect.getY() + 6, 92, 22);
    eqPresetBox.setBounds(eqCardRect.getRight() - 224, eqCardRect.getY() + 6, 124, 22);

    auto eqInner = eqCardRect.withTrimmedTop(38).reduced(10, 4);
    auto tabRow = eqInner.removeFromTop(24);
    const int tabW = tabRow.getWidth() / 8;
    for (int i = 0; i < 8; ++i)
        eqBandTabs[static_cast<size_t>(i)].setBounds(tabRow.getX() + i * tabW + 1, tabRow.getY(), tabW - 2, 22);

    eqInner.removeFromTop(4);
    auto eqLeftCtrl = eqInner.removeFromLeft(114);
    hpEngageBtn.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getCentreY() - 12, 108, 24);
    eqBandEngageBtn.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + 2, 108, 22);
    eqBandTypeBox.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + 28, 108, 22);
    eqBandMsBox.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + 54, 108, 22);

    placeKnobRow({ &hpFreqK }, eqInner);
    placeKnobRow({ &eqBandFreqK, &eqBandGainK, &eqBandQK, &eqBandDynK }, eqInner);

    // Input / Output Trim + Dither Mode
    swapLrBtn.setBounds(trimCardRect.getRight() - 62, trimCardRect.getY() + 6, 54, 22);
    phaseInvertBtn.setBounds(trimCardRect.getRight() - 130, trimCardRect.getY() + 6, 64, 22);
    auto trimInner = trimCardRect.withTrimmedTop(38).reduced(10, 4);
    auto ditherRow = trimInner.removeFromBottom(22);
    ditherBox.setBounds(ditherRow.getCentreX() - 62, ditherRow.getY(), 124, 22);
    placeKnobRow({ &inGainK, &outGainK }, trimInner);

    // 02. Glue Bus Compressor (8 knobs including SC HPF + Auto-Release toggle)
    compPowerBtn.setBounds(compCardRect.getX() + 10, compCardRect.getY() + 5, 166, 24);
    compAutoRelBtn.setBounds(compCardRect.getRight() - 284, compCardRect.getY() + 6, 70, 22);
    compPresetBox.setBounds(compCardRect.getRight() - 210, compCardRect.getY() + 6, 114, 22);
    placeKnobRow({ &compThreshK, &compRatioK, &compAttackK, &compReleaseK, &compKneeK, &compMakeupK, &compMixK, &compScFreqK },
                 compCardRect.withTrimmedTop(42).reduced(6, 8));

    // 03. Harmonic Exciter
    satPowerBtn.setBounds(satCardRect.getX() + 10, satCardRect.getY() + 5, 174, 24);
    satPresetBox.setBounds(satCardRect.getRight() - 186, satCardRect.getY() + 6, 118, 22);
    auto satInner = satCardRect.withTrimmedTop(40).reduced(12, 6);
    auto modeRow = satInner.removeFromTop(26);
    const int mw = modeRow.getWidth() / 4;
    for (int i = 0; i < 4; ++i)
        satModeBtns[static_cast<size_t>(i)].setBounds(modeRow.getX() + i * mw + 1, modeRow.getY(), mw - 3, 24);
    satInner.removeFromTop(6);
    placeKnobRow({ &satDriveK, &satToneK, &satMixK }, satInner);

    // 04. M/S Stereo Imager
    imgPowerBtn.setBounds(imgCardRect.getX() + 10, imgCardRect.getY() + 5, 160, 24);
    imgPresetBox.setBounds(imgCardRect.getRight() - 196, imgCardRect.getY() + 6, 118, 22);
    auto imgInner = imgCardRect.withTrimmedTop(40).reduced(12, 6);
    auto imgBot = imgInner.removeFromBottom(24);
    monoMakerBtn.setBounds(imgBot.getCentreX() - 46, imgBot.getY(), 92, 22);
    placeKnobRow({ &imgWidthK, &monoMakerFreqK, &sideTiltK }, imgInner);

    limPowerBtn.setBounds(limCardRect.getX() + 10, limCardRect.getY() + 5, 180, 24);
    limPresetBox.setBounds(limCardRect.getRight() - 210, limCardRect.getY() + 6, 114, 22);
    auto limInner = limCardRect.withTrimmedTop(40).reduced(12, 6);
    auto ceilRow = limInner.removeFromBottom(24);
    limLookaheadBtn.setBounds(ceilRow.getX(), ceilRow.getY(), 118, 22);
    const int cw = 82;
    ceilCdBtn.setBounds(ceilRow.getRight() - cw, ceilRow.getY(), cw, 22);
    ceilClubBtn.setBounds(ceilRow.getRight() - cw * 2 - 4, ceilRow.getY(), cw, 22);
    ceilStreamBtn.setBounds(ceilRow.getRight() - cw * 3 - 8, ceilRow.getY(), cw + 4, 22);
    placeKnobRow({ &limDriveK, &limCeilingK, &limReleaseK }, limInner);
}

void CaliberV2AudioProcessorEditor::refreshUserPresets()
{
    auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                   .getChildFile("Caliber V2").getChildFile("Presets");
    if (!dir.exists())
        dir.createDirectory();

    userPresetFiles = dir.findChildFiles(juce::File::findFiles, false, "*.xml");
    userPresetFiles.sort();

    userPresetBox.clear(juce::dontSendNotification);
    for (int i = 0; i < userPresetFiles.size(); ++i)
        userPresetBox.addItem(userPresetFiles[i].getFileNameWithoutExtension(), i + 1);
}


