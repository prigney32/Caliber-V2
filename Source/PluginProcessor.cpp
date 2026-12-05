#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <algorithm>

const std::array<CalibreMasterAudioProcessor::PresetDefinition, 6>&
CalibreMasterAudioProcessor::getFactoryPresets()
{
    static const std::array<PresetDefinition, 6> presets {{
        { "Transparent Streaming", "Reference", -14.0f,
          true, 28.0f, 80.0f, 0.8f, 310.0f, -0.9f, 1.2f, 3200.0f, 0.7f, 1.0f, 11500.0f, 1.2f,
          true, -15.0f, 2.0f, 22.0f, 160.0f, 9.0f, 1.2f, 70.0f,
          true, 0, 12.0f, 0.0f, 25.0f,
          true, 106.0f, true, 100.0f, 0.4f,
          true, 4.0f, -1.0f, 90.0f },

        { "Tweed Warmth & Glue", "Analog", -13.0f,
          true, 30.0f, 95.0f, 1.6f, 280.0f, -1.2f, 1.1f, 2400.0f, 1.3f, 0.9f, 9500.0f, 1.5f,
          true, -18.0f, 2.5f, 28.0f, 210.0f, 12.0f, 2.2f, 80.0f,
          true, 1, 34.0f, 0.8f, 48.0f,
          true, 112.0f, true, 120.0f, 0.8f,
          true, 5.2f, -1.0f, 110.0f },

        { "Modern Rock Punch", "Guitar & Band", -11.0f,
          true, 34.0f, 75.0f, 1.9f, 360.0f, -1.8f, 1.3f, 3100.0f, 1.6f, 1.0f, 10000.0f, 1.8f,
          true, -19.0f, 3.2f, 15.0f, 140.0f, 6.0f, 2.8f, 85.0f,
          true, 3, 42.0f, 1.2f, 45.0f,
          true, 118.0f, true, 135.0f, 1.0f,
          true, 7.5f, -0.5f, 65.0f },

        { "Tape 15 IPS Indie", "Analog", -14.0f,
          true, 26.0f, 90.0f, 1.1f, 420.0f, -0.6f, 1.0f, 2200.0f, 0.5f, 0.8f, 12000.0f, 2.0f,
          true, -14.0f, 1.8f, 30.0f, 240.0f, 14.0f, 1.4f, 65.0f,
          true, 2, 30.0f, -0.4f, 55.0f,
          true, 116.0f, true, 95.0f, 0.6f,
          true, 4.5f, -1.0f, 120.0f },

        { "Club & Electronic Push", "Loud", -9.0f,
          true, 32.0f, 65.0f, 2.2f, 290.0f, -1.5f, 1.4f, 3800.0f, 1.1f, 1.1f, 11000.0f, 2.2f,
          true, -20.0f, 3.5f, 10.0f, 110.0f, 5.0f, 3.2f, 80.0f,
          true, 2, 28.0f, 0.8f, 35.0f,
          true, 124.0f, true, 145.0f, 1.2f,
          true, 9.5f, -0.5f, 45.0f },

        { "Flat Mastering Init", "Utility", -14.0f,
          false, 25.0f, 85.0f, 0.0f, 340.0f, 0.0f, 1.0f, 2800.0f, 0.0f, 1.0f, 10500.0f, 0.0f,
          false, -16.0f, 2.0f, 20.0f, 180.0f, 8.0f, 0.0f, 100.0f,
          false, 0, 0.0f, 0.0f, 0.0f,
          false, 100.0f, false, 100.0f, 0.0f,
          true, 0.0f, -1.0f, 80.0f }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::LoudnessTargetSpec, 5>&
CalibreMasterAudioProcessor::getLoudnessTargets()
{
    static const std::array<LoudnessTargetSpec, 5> targets {{
        { "Streaming Standard (Spotify / YouTube)", "Streaming -14", -14.0f, -1.0f, 1.5f,
          "Optimized for loudness normalization without codec overs." },
        { "Apple Digital Masters", "Apple -16", -16.0f, -1.0f, 1.5f,
          "Preserves full transient punch for AAC & Lossless playback." },
        { "CD / Bandcamp Master", "CD -11", -11.0f, -0.3f, 1.5f,
          "Competitive commercial density for uncompressed Red Book release." },
        { "Club & Modern Pop Loud", "Club -9", -9.0f, -0.5f, 1.5f,
          "High RMS energy with tight low-end mono focus for PA systems." },
        { "Broadcast EBU R128 / ATSC", "Broadcast -23", -23.0f, -1.0f, 1.0f,
          "Strict broadcast television & film sync loudness compliance." }
    }};
    return targets;
}

CalibreMasterAudioProcessor::CalibreMasterAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "CalibreMasterState", createParameterLayout())
{
    slotStateA = apvts.copyState();
    slotStateB = apvts.copyState();
}

juce::AudioProcessorValueTreeState::ParameterLayout
CalibreMasterAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    auto pid = [](const char* id) { return juce::ParameterID { id, 1 }; };

    // Global, Input & Output Trim
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("globalBypass"), "Global Bypass", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("inGain"), "Input Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("monoCheck"), "Mono Check", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("phaseInvert"), "Phase Invert", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("swapLR"), "Swap L/R", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("outGain"), "Output Trim",
        juce::NormalisableRange<float>(-12.0f, 6.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("dimEnabled"), "Monitor Dim -12 dB", false));

    // 01. Parametric Mastering EQ (HPF + 4 Bands)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqEnabled"), "EQ Active", true));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("hpEnabled"), "HPF Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("hpFreq"), "HPF Cutoff",
        juce::NormalisableRange<float>(20.0f, 160.0f, 1.0f, 0.5f), 28.0f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("lowEnabled"), "Low Shelf Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("lowFreq"), "Low Shelf Freq",
        juce::NormalisableRange<float>(30.0f, 320.0f, 1.0f, 0.5f), 80.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("lowGain"), "Low Shelf Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.8f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("lowMidEnabled"), "Low-Mid Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("lowMidFreq"), "Low-Mid Freq",
        juce::NormalisableRange<float>(120.0f, 2000.0f, 1.0f, 0.45f), 310.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("lowMidGain"), "Low-Mid Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), -0.9f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("lowMidQ"), "Low-Mid Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.2f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("highMidEnabled"), "Presence Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("highMidFreq"), "Presence Freq",
        juce::NormalisableRange<float>(800.0f, 10000.0f, 1.0f, 0.45f), 3200.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("highMidGain"), "Presence Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.7f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("highMidQ"), "Presence Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.0f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("highEnabled"), "Air Shelf Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("highFreq"), "Air Shelf Freq",
        juce::NormalisableRange<float>(2500.0f, 18000.0f, 1.0f, 0.5f), 11500.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("highGain"), "Air Shelf Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 1.2f));

    // 02. Glue Bus Compressor (with Knee)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("compEnabled"), "Compressor Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compThresh"), "Comp Threshold",
        juce::NormalisableRange<float>(-36.0f, 0.0f, 0.5f), -15.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compRatio"), "Comp Ratio",
        juce::NormalisableRange<float>(1.2f, 10.0f, 0.1f, 0.6f), 2.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compAttack"), "Comp Attack",
        juce::NormalisableRange<float>(0.5f, 100.0f, 0.5f, 0.45f), 22.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compRelease"), "Comp Release",
        juce::NormalisableRange<float>(40.0f, 1000.0f, 5.0f, 0.45f), 160.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compKnee"), "Comp Knee",
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.5f), 9.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compMakeup"), "Comp Makeup",
        juce::NormalisableRange<float>(0.0f, 12.0f, 0.1f), 1.2f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compMix"), "Comp Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 70.0f));

    // 03. Harmonic Exciter (4x Oversampled)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("satEnabled"), "Exciter Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("satMode"), "Exciter Mode",
        juce::StringArray { "Clean", "Tweed", "Tape 15", "Transformer" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satDrive"), "Exciter Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 12.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satTone"), "Exciter Tone",
        juce::NormalisableRange<float>(-6.0f, 6.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satMix"), "Exciter Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 25.0f));

    // 04. M/S Stereo Imager + Low-End Mono Maker
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("imgEnabled"), "Imager Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("imgWidth"), "Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 106.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("monoMakerOn"), "Mono Maker Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("monoMakerFreq"), "Mono Maker Freq",
        juce::NormalisableRange<float>(40.0f, 250.0f, 5.0f), 100.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("sideTilt"), "Side Air",
        juce::NormalisableRange<float>(-6.0f, 6.0f, 0.1f), 0.4f));

    // 05. True-Peak Brickwall Maximizer
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("limEnabled"), "Maximizer Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limDrive"), "Maximizer Push",
        juce::NormalisableRange<float>(0.0f, 18.0f, 0.1f), 4.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limCeiling"), "True-Peak Ceiling",
        juce::NormalisableRange<float>(-3.0f, -0.1f, 0.1f), -1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limRelease"), "Maximizer Release",
        juce::NormalisableRange<float>(10.0f, 500.0f, 5.0f, 0.45f), 90.0f));

    return { p.begin(), p.end() };
}

void CalibreMasterAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    const double sr = sampleRate > 1000.0 ? sampleRate: 48000.0;
    currentSampleRate.store(sr);
    lufsHopTargetSamples = std::max(1, static_cast<int>(std::round(sr * 0.1))); // 100ms BS.1770 hop
    juce::dsp::ProcessSpec stereoSpec { sr, static_cast<juce::uint32>(samplesPerBlock), 2 };
    juce::dsp::ProcessSpec monoSpec   { sr, static_cast<juce::uint32>(samplesPerBlock), 1 };

    eqHp.prepare(stereoSpec);
    eqLowShelf.prepare(stereoSpec);
    eqLowMid.prepare(stereoSpec);
    eqHighMid.prepare(stereoSpec);
    eqHighShelf.prepare(stereoSpec);

    satOversampling.initProcessing(static_cast<size_t>(samplesPerBlock));
    satOversampling.reset();
    satToneFilter.prepare(stereoSpec);

    sideMonoMakerHp.prepare(monoSpec);
    sideAirTilt.prepare(monoSpec);

    // ITU-R BS.1770 K-weighting filters
    kShelfL.prepare(monoSpec);
    kShelfR.prepare(monoSpec);
    kHpL.prepare(monoSpec);
    kHpR.prepare(monoSpec);

    auto kShelfCoeff = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, 1681.97f, 0.71f, juce::Decibels::decibelsToGain(4.0f));
    auto kHpCoeff = juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 38.14f, 0.5f);
    kShelfL.coefficients = kShelfCoeff;
    kShelfR.coefficients = kShelfCoeff;
    kHpL.coefficients = kHpCoeff;
    kHpR.coefficients = kHpCoeff;

    dryScratchBuffer.setSize(2, samplesPerBlock);
    preBypassBuffer.setSize(2, samplesPerBlock);

    compEnvDb = -96.0f;
    limEnvGain = 1.0f;
    resetMeters();
    updateFilters();

    setLatencySamples(static_cast<int>(std::round(satOversampling.getLatencyInSamples())));
}

void CalibreMasterAudioProcessor::releaseResources()
{
    satOversampling.reset();
}

bool CalibreMasterAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void CalibreMasterAudioProcessor::setParameterValue(const juce::String& paramId, float plainValue)
{
    if (auto* param = apvts.getParameter(paramId))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainValue));
        param->endChangeGesture();
    }
}

void CalibreMasterAudioProcessor::setCurrentProgram(int index)
{
    applyFactoryPreset(index);
}

const juce::String CalibreMasterAudioProcessor::getProgramName(int index)
{
    const auto& presets = getFactoryPresets();
    const int clamped = juce::jlimit(0, static_cast<int>(presets.size()) - 1, index);
    return presets[static_cast<size_t>(clamped)].name;
}

void CalibreMasterAudioProcessor::applyFactoryPreset(int index)
{
    const auto& presets = getFactoryPresets();
    if (index < 0 || index >= static_cast<int>(presets.size()))
        return;

    const auto& pr = presets[static_cast<size_t>(index)];
    activePresetIndex.store(index);

    setParameterValue("eqEnabled", 1.0f);
    setParameterValue("hpEnabled", pr.hpEnabled ? 1.0f : 0.0f);
    setParameterValue("hpFreq", pr.hpFreq);
    setParameterValue("lowEnabled", 1.0f);
    setParameterValue("lowFreq", pr.lowFreq);
    setParameterValue("lowGain", pr.lowGain);
    setParameterValue("lowMidEnabled", 1.0f);
    setParameterValue("lowMidFreq", pr.lowMidFreq);
    setParameterValue("lowMidGain", pr.lowMidGain);
    setParameterValue("lowMidQ", pr.lowMidQ);
    setParameterValue("highMidEnabled", 1.0f);
    setParameterValue("highMidFreq", pr.highMidFreq);
    setParameterValue("highMidGain", pr.highMidGain);
    setParameterValue("highMidQ", pr.highMidQ);
    setParameterValue("highEnabled", 1.0f);
    setParameterValue("highFreq", pr.highFreq);
    setParameterValue("highGain", pr.highGain);

    setParameterValue("compEnabled", pr.compEnabled ? 1.0f : 0.0f);
    setParameterValue("compThresh", pr.compThresh);
    setParameterValue("compRatio", pr.compRatio);
    setParameterValue("compAttack", pr.compAttack);
    setParameterValue("compRelease", pr.compRelease);
    setParameterValue("compKnee", pr.compKnee);
    setParameterValue("compMakeup", pr.compMakeup);
    setParameterValue("compMix", pr.compMix);

    setParameterValue("satEnabled", pr.satEnabled ? 1.0f : 0.0f);
    setParameterValue("satMode", static_cast<float>(pr.satMode));
    setParameterValue("satDrive", pr.satDrive);
    setParameterValue("satTone", pr.satTone);
    setParameterValue("satMix", pr.satMix);

    setParameterValue("imgEnabled", pr.imgEnabled ? 1.0f : 0.0f);
    setParameterValue("imgWidth", pr.imgWidth);
    setParameterValue("monoMakerOn", pr.monoMakerOn ? 1.0f : 0.0f);
    setParameterValue("monoMakerFreq", pr.monoMakerFreq);
    setParameterValue("sideTilt", pr.sideTilt);

    setParameterValue("limEnabled", pr.limEnabled ? 1.0f : 0.0f);
    setParameterValue("limDrive", pr.limDrive);
    setParameterValue("limCeiling", pr.limCeiling);
    setParameterValue("limRelease", pr.limRelease);
}

void CalibreMasterAudioProcessor::flattenEqBands()
{
    setParameterValue("lowGain", 0.0f);
    setParameterValue("lowMidGain", 0.0f);
    setParameterValue("highMidGain", 0.0f);
    setParameterValue("highGain", 0.0f);
}

void CalibreMasterAudioProcessor::selectSlot(int slotIndex)
{
    const int target = slotIndex == 0 ? 0 : 1;
    if (target == activeSlot)
        return;

    if (activeSlot == 0)
        slotStateA = apvts.copyState();
    else
        slotStateB = apvts.copyState();

    activeSlot = target;
    const auto& nextTree = (activeSlot == 0) ? slotStateA : slotStateB;
    if (nextTree.isValid())
        apvts.replaceState(nextTree.createCopy());
}

void CalibreMasterAudioProcessor::copyActiveSlotToOther()
{
    auto snapshot = apvts.copyState();
    if (activeSlot == 0)
        slotStateB = snapshot;
    else
        slotStateA = snapshot;
}

void CalibreMasterAudioProcessor::resetMeters()
{
    resetMetersFlag.store(true);
    meterTruePeakMax.store(-96.0f);
    meterMomentaryLufs.store(-70.0f);
    meterShortTermLufs.store(-70.0f);
    meterIntegratedLufs.store(-70.0f);
    meterDynamicRange.store(0.0f);
    meterClipCount.store(0);
}

void CalibreMasterAudioProcessor::copyLatestScopeSamples(
    float* preMonoOut, float* postMonoOut, float* postLOut, float* postROut, int count) const
{
    const int clampedCount = juce::jlimit(0, kScopeRingSize, count);
    const int head = scopeWritePos.load(std::memory_order_acquire);
    int readPos = (head - clampedCount + kScopeRingSize) % kScopeRingSize;

    for (int i = 0; i < clampedCount; ++i)
    {
        if (preMonoOut != nullptr)  preMonoOut[i]  = ringPreMono[static_cast<size_t>(readPos)];
        if (postMonoOut != nullptr) postMonoOut[i] = ringPostMono[static_cast<size_t>(readPos)];
        if (postLOut != nullptr)    postLOut[i]    = ringPostL[static_cast<size_t>(readPos)];
        if (postROut != nullptr)    postROut[i]    = ringPostR[static_cast<size_t>(readPos)];
        readPos = (readPos + 1) % kScopeRingSize;
    }
}

void CalibreMasterAudioProcessor::updateFilters()
{
    const double sr = currentSampleRate.load();
    const float nyquistLimit = static_cast<float>(sr * 0.47);

    const bool hpOn = apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const float hpFreq = juce::jlimit(10.0f, nyquistLimit,
        hpOn ? apvts.getRawParameterValue("hpFreq")->load() : 10.0f);
    *eqHp.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, hpFreq, 0.707f);

    const bool lowOn = apvts.getRawParameterValue("lowEnabled")->load() > 0.5f;
    *eqLowShelf.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        sr,
        juce::jlimit(20.0f, nyquistLimit, apvts.getRawParameterValue("lowFreq")->load()),
        0.707f,
        juce::Decibels::decibelsToGain(lowOn ? apvts.getRawParameterValue("lowGain")->load() : 0.0f));

    const bool lmOn = apvts.getRawParameterValue("lowMidEnabled")->load() > 0.5f;
    *eqLowMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        sr,
        juce::jlimit(20.0f, nyquistLimit, apvts.getRawParameterValue("lowMidFreq")->load()),
        apvts.getRawParameterValue("lowMidQ")->load(),
        juce::Decibels::decibelsToGain(lmOn ? apvts.getRawParameterValue("lowMidGain")->load() : 0.0f));

    const bool hmOn = apvts.getRawParameterValue("highMidEnabled")->load() > 0.5f;
    *eqHighMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        sr,
        juce::jlimit(20.0f, nyquistLimit, apvts.getRawParameterValue("highMidFreq")->load()),
        apvts.getRawParameterValue("highMidQ")->load(),
        juce::Decibels::decibelsToGain(hmOn ? apvts.getRawParameterValue("highMidGain")->load() : 0.0f));

    const bool hiOn = apvts.getRawParameterValue("highEnabled")->load() > 0.5f;
    *eqHighShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr,
        juce::jlimit(20.0f, nyquistLimit, apvts.getRawParameterValue("highFreq")->load()),
        0.707f,
        juce::Decibels::decibelsToGain(hiOn ? apvts.getRawParameterValue("highGain")->load() : 0.0f));

    *satToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, 3200.0f, 0.707f,
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("satTone")->load()));

    const bool monoMakerOn = apvts.getRawParameterValue("monoMakerOn")->load() > 0.5f;
    const float mmFreq = juce::jlimit(10.0f, nyquistLimit,
        monoMakerOn ? apvts.getRawParameterValue("monoMakerFreq")->load() : 10.0f);
    sideMonoMakerHp.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, mmFreq, 0.707f);
    sideAirTilt.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, 1800.0f, 0.707f,
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("sideTilt")->load()));
}

float CalibreMasterAudioProcessor::applySaturationSample(float x, int mode, float driveNorm)
{
    const float amount = std::max(0.01f, driveNorm * 6.5f);
    if (mode == 0)
    {
        const float k = 1.0f + amount * 0.45f;
        return std::tanh(x * k) / std::tanh(k);
    }
    if (mode == 1) // Tweed even-harmonic tube warmth
    {
        const float k = 1.0f + amount * 1.15f;
        const float bias = 0.08f * driveNorm;
        const float shaped = std::tanh((x + bias) * k) - std::tanh(bias * k);
        const float norm = std::max(0.001f, std::abs(std::tanh((1.0f + bias) * k) - std::tanh(bias * k)));
        return shaped / norm;
    }
    if (mode == 2) // 15 IPS Tape
    {
        const float k = 1.0f + amount * 0.9f;
        return std::atan(x * k * 1.35f) / std::atan(k * 1.35f);
    }
    // Iron-core Console Transformer
    const float k = 1.0f + amount * 1.35f;
    const float core = std::tanh(x * k) + 0.06f * driveNorm * (x * x - 0.33f);
    return juce::jlimit(-1.0f, 1.0f, core / std::tanh(k));
}

float CalibreMasterAudioProcessor::applyBrickwallSample(float x, float ceilingLin)
{
    const float ceil = juce::jlimit(0.05f, 0.999f, ceilingLin);
    const float kneeStart = ceil * 0.92f;
    const float absX = std::abs(x);
    float out = absX;
    if (absX > kneeStart)
    {
        const float over = absX - kneeStart;
        const float head = std::max(1e-4f, ceil - kneeStart);
        out = kneeStart + head * std::tanh(over / head);
    }
    const float clamped = std::min(ceil, out);
    return x < 0.0f ? -clamped : clamped;
}

void CalibreMasterAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || numSamples == 0)
        return;

    if (resetMetersFlag.exchange(false))
    {
        lufsBlocks.fill(0.0);
        lufsBlockCursor = 0;
        lufsBlocksFilled = 0;
        lufsHopAccum = 0.0;
        lufsHopSamples = 0;
        integratedEnergySum = 0.0;
        integratedBlockCount = 0;
        runningTruePeakMax = -96.0f;
        runningClipCount = 0;
        smoothPeakL = -96.0f;
        smoothPeakR = -96.0f;
    }

    if (dryScratchBuffer.getNumSamples() < numSamples)
        dryScratchBuffer.setSize(2, numSamples, false, false, true);
    if (preBypassBuffer.getNumSamples() < numSamples)
        preBypassBuffer.setSize(2, numSamples, false, false, true);

    updateFilters();

    const double sr = currentSampleRate.load();
    const bool bypassed = apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const float inGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("inGain")->load());
    const float polarity = apvts.getRawParameterValue("phaseInvert")->load() > 0.5f ? -1.0f : 1.0f;
    const bool monoCheck = apvts.getRawParameterValue("monoCheck")->load() > 0.5f;
    const bool swapLR = apvts.getRawParameterValue("swapLR")->load() > 0.5f;

    // Input Stage (Trim, Polarity, Mono Sum, L/R Swap)
    {
        auto* l = buffer.getWritePointer(0);
        auto* r = buffer.getWritePointer(1);
        const float g = inGain * polarity;
        for (int i = 0; i < numSamples; ++i)
        {
            float sl = l[i] * g;
            float srSample = r[i] * g;
            if (monoCheck)
            {
                const float m = 0.5f * (sl + srSample);
                sl = m;
                srSample = m;
            }
            else if (swapLR)
            {
                std::swap(sl, srSample);
            }
            l[i] = sl;
            r[i] = srSample;
        }
    }

    // Store Pre-Processing tap for Pre-EQ spectrum overlay
    preBypassBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
    preBypassBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

    float compGrBlockMin = 0.0f;
    float limGrBlockMin = 0.0f;

    if (!bypassed)
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);

        // 01. Parametric Mastering EQ
        if (apvts.getRawParameterValue("eqEnabled")->load() > 0.5f)
        {
            eqHp.process(context);
            eqLowShelf.process(context);
            eqLowMid.process(context);
            eqHighMid.process(context);
            eqHighShelf.process(context);
        }

        // 02. Stereo-Linked Soft-Knee VCA Glue Bus Compressor
        if (apvts.getRawParameterValue("compEnabled")->load() > 0.5f)
        {
            const float threshDb = apvts.getRawParameterValue("compThresh")->load();
            const float ratio    = std::max(1.0f, apvts.getRawParameterValue("compRatio")->load());
            const float attMs    = std::max(0.5f, apvts.getRawParameterValue("compAttack")->load());
            const float relMs    = std::max(20.0f, apvts.getRawParameterValue("compRelease")->load());
            const float kneeDb   = std::max(0.0f, apvts.getRawParameterValue("compKnee")->load());
            const float makeup   = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("compMakeup")->load());
            const float wet      = apvts.getRawParameterValue("compMix")->load() * 0.01f;
            const float dry      = 1.0f - wet;

            const float attCoeff = std::exp(-1.0f / static_cast<float>(sr * (attMs * 0.001)));
            const float relCoeff = std::exp(-1.0f / static_cast<float>(sr * (relMs * 0.001)));
            const float halfKnee = kneeDb * 0.5f;

            auto* l = buffer.getWritePointer(0);
            auto* r = buffer.getWritePointer(1);

            for (int i = 0; i < numSamples; ++i)
            {
                const float detector = std::max(std::abs(l[i]), std::abs(r[i]));
                const float inDb = juce::Decibels::gainToDecibels(detector, -96.0f);

                if (inDb > compEnvDb)
                    compEnvDb = attCoeff * compEnvDb + (1.0f - attCoeff) * inDb;
                else
                    compEnvDb = relCoeff * compEnvDb + (1.0f - relCoeff) * inDb;

                float grDb = 0.0f;
                const float overDb = compEnvDb - threshDb;
                if (kneeDb > 0.01f && overDb > -halfKnee && overDb < halfKnee)
                {
                    const float x = overDb + halfKnee;
                    grDb = -((1.0f - 1.0f / ratio) * (x * x)) / (2.0f * kneeDb);
                }
                else if (overDb >= halfKnee)
                {
                    grDb = -(overDb * (1.0f - 1.0f / ratio));
                }

                if (grDb < compGrBlockMin)
                    compGrBlockMin = grDb;

                const float wetGain = juce::Decibels::decibelsToGain(grDb) * makeup;
                l[i] = l[i] * dry + (l[i] * wetGain) * wet;
                r[i] = r[i] * dry + (r[i] * wetGain) * wet;
            }
        }

        // 03. 4x Oversampled Harmonic Exciter + Tone Shelf
        if (apvts.getRawParameterValue("satEnabled")->load() > 0.5f)
        {
            const int mode = static_cast<int>(apvts.getRawParameterValue("satMode")->load());
            const float driveNorm = apvts.getRawParameterValue("satDrive")->load() * 0.01f;
            const float wet = apvts.getRawParameterValue("satMix")->load() * 0.01f;
            const float dry = 1.0f - wet;

            dryScratchBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
            dryScratchBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

            auto osBlock = satOversampling.processSamplesUp(block);
            const size_t osSamples = osBlock.getNumSamples();
            for (size_t ch = 0; ch < osBlock.getNumChannels(); ++ch)
            {
                auto* ptr = osBlock.getChannelPointer(ch);
                for (size_t i = 0; i < osSamples; ++i)
                    ptr[i] = applySaturationSample(ptr[i], mode, driveNorm);
            }
            satOversampling.processSamplesDown(block);
            satToneFilter.process(context);

            for (int ch = 0; ch < 2; ++ch)
            {
                auto* dst = buffer.getWritePointer(ch);
                const auto* srcDry = dryScratchBuffer.getReadPointer(ch);
                for (int i = 0; i < numSamples; ++i)
                    dst[i] = srcDry[i] * dry + dst[i] * wet;
            }
        }

        // 04. M/S Stereo Imager + Low-End Mono Maker
        if (apvts.getRawParameterValue("imgEnabled")->load() > 0.5f)
        {
            const float width = apvts.getRawParameterValue("imgWidth")->load() * 0.01f;
            auto* l = buffer.getWritePointer(0);
            auto* r = buffer.getWritePointer(1);

            for (int i = 0; i < numSamples; ++i)
            {
                const float mid = 0.5f * (l[i] + r[i]);
                float side = 0.5f * (l[i] - r[i]);
                side = sideMonoMakerHp.processSample(side);
                side = sideAirTilt.processSample(side);
                side *= width;
                l[i] = mid + side;
                r[i] = mid - side;
            }
        }

        // 05. True-Peak Brickwall Maximizer / Limiter
        if (apvts.getRawParameterValue("limEnabled")->load() > 0.5f)
        {
            const float driveGain  = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("limDrive")->load());
            const float ceilingDb  = apvts.getRawParameterValue("limCeiling")->load();
            const float ceilingLin = juce::Decibels::decibelsToGain(ceilingDb);
            const float threshLin  = juce::Decibels::decibelsToGain(std::max(-24.0f, ceilingDb - 0.35f));
            const float relMs      = std::max(10.0f, apvts.getRawParameterValue("limRelease")->load());
            const float relCoeff   = std::exp(-1.0f / static_cast<float>(sr * (relMs * 0.001)));

            auto* l = buffer.getWritePointer(0);
            auto* r = buffer.getWritePointer(1);

            for (int i = 0; i < numSamples; ++i)
            {
                const float sl = l[i] * driveGain;
                const float srSample = r[i] * driveGain;
                const float peak = std::max(std::abs(sl), std::abs(srSample));
                const float desiredGain = (peak > threshLin) ? (threshLin / std::max(peak, 1e-6f)) : 1.0f;

                if (desiredGain < limEnvGain)
                    limEnvGain = desiredGain; // Instant brickwall attack
                else
                    limEnvGain = relCoeff * limEnvGain + (1.0f - relCoeff) * desiredGain;

                const float grDb = juce::Decibels::gainToDecibels(limEnvGain, -48.0f);
                if (grDb < limGrBlockMin)
                    limGrBlockMin = grDb;

                l[i] = applyBrickwallSample(sl * limEnvGain, ceilingLin);
                r[i] = applyBrickwallSample(srSample * limEnvGain, ceilingLin);
            }
        }
    }

    // Output Trim + Monitor Dim (-12 dB)
    const float dimOffset = apvts.getRawParameterValue("dimEnabled")->load() > 0.5f ? -12.0f : 0.0f;
    const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("outGain")->load() + dimOffset);
    buffer.applyGain(outGain);

    // Real-Time Broadcast Telemetry: Peak/RMS, Inter-Sample True Peak, BS.1770 LUFS, Phase & Scope Ring
    const auto* preL = preBypassBuffer.getReadPointer(0);
    const auto* preR = preBypassBuffer.getReadPointer(1);
    const auto* outL = buffer.getReadPointer(0);
    const auto* outR = buffer.getReadPointer(1);

    float peakL = 0.0f, peakR = 0.0f;
    float tpL = 0.0f, tpR = 0.0f;
    double sumSqL = 0.0, sumSqR = 0.0, dotLR = 0.0;

    int wPos = scopeWritePos.load(std::memory_order_relaxed);

    for (int i = 0; i < numSamples; ++i)
    {
        const float sl = outL[i];
        const float srSample = outR[i];
        const float al = std::abs(sl);
        const float ar = std::abs(srSample);
        if (al > peakL) peakL = al;
        if (ar > peakR) peakR = ar;

        sumSqL += static_cast<double>(sl) * sl;
        sumSqR += static_cast<double>(srSample) * srSample;
        dotLR  += static_cast<double>(sl) * srSample;

        // 4-point cubic Hermite inter-sample midpoint true peak
        const float midL = std::abs(-0.0625f * prevL[0] + 0.5625f * prevL[1] + 0.5625f * prevL[2] - 0.0625f * sl);
        const float midR = std::abs(-0.0625f * prevR[0] + 0.5625f * prevR[1] + 0.5625f * prevR[2] - 0.0625f * srSample);
        tpL = std::max(tpL, std::max(al, midL));
        tpR = std::max(tpR, std::max(ar, midR));

        prevL[0] = prevL[1]; prevL[1] = prevL[2]; prevL[2] = sl;
        prevR[0] = prevR[1]; prevR[1] = prevR[2]; prevR[2] = srSample;

        // BS.1770 K-weighted energy accumulation
        const float kl = kHpL.processSample(kShelfL.processSample(sl));
        const float kr = kHpR.processSample(kShelfR.processSample(srSample));
        lufsHopAccum += static_cast<double>(kl) * kl + static_cast<double>(kr) * kr;
        ++lufsHopSamples;

        if (lufsHopSamples >= lufsHopTargetSamples)
        {
            const double meanSq = lufsHopAccum / static_cast<double>(lufsHopSamples);
            lufsHopAccum = 0.0;
            lufsHopSamples = 0;

            lufsBlocks[static_cast<size_t>(lufsBlockCursor)] = meanSq;
            lufsBlockCursor = (lufsBlockCursor + 1) % kLufsWindowBlocks;
            if (lufsBlocksFilled < kLufsWindowBlocks)
                ++lufsBlocksFilled;

            // Momentary (4 x 100ms = 400ms)
            const int mCount = std::min(4, lufsBlocksFilled);
            double mSum = 0.0;
            for (int k = 0; k < mCount; ++k)
            {
                const int idx = (lufsBlockCursor - 1 - k + kLufsWindowBlocks) % kLufsWindowBlocks;
                mSum += lufsBlocks[static_cast<size_t>(idx)];
            }
            const double mAvg = mCount > 0 ? mSum / mCount : 0.0;
            const float mLufs = mAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(mAvg)) : -70.0f;
            meterMomentaryLufs.store(mLufs);

            // Short-Term (30 x 100ms = 3.0s)
            double sSum = 0.0;
            for (int k = 0; k < lufsBlocksFilled; ++k)
                sSum += lufsBlocks[static_cast<size_t>(k)];
            const double sAvg = lufsBlocksFilled > 0 ? sSum / lufsBlocksFilled : 0.0;
            const float sLufs = sAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(sAvg)) : -70.0f;
            meterShortTermLufs.store(sLufs);

            // Integrated (absolute gate > -68 LUFS)
            const double blockLufs = meanSq > 1e-8 ? (-0.691 + 10.0 * std::log10(meanSq)) : -120.0;
            if (blockLufs > -68.0)
            {
                integratedEnergySum += meanSq;
                ++integratedBlockCount;
            }
            const double iAvg = integratedBlockCount > 0 ? (integratedEnergySum / integratedBlockCount) : 0.0;
            const float iLufs = iAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(iAvg)) : -70.0f;
            meterIntegratedLufs.store(iLufs);
        }

        // Write scope ring buffer
        const size_t idx = static_cast<size_t>(wPos);
        ringPreMono[idx]  = 0.5f * (preL[i] + preR[i]);
        ringPostMono[idx] = 0.5f * (sl + srSample);
        ringPostL[idx]    = sl;
        ringPostR[idx]    = srSample;
        wPos = (wPos + 1) % kScopeRingSize;
    }

    scopeWritePos.store(wPos, std::memory_order_release);

    const float peakLDb = juce::Decibels::gainToDecibels(peakL, -96.0f);
    const float peakRDb = juce::Decibels::gainToDecibels(peakR, -96.0f);
    const float rmsLDb  = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSqL / numSamples)), -96.0f);
    const float rmsRDb  = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSqR / numSamples)), -96.0f);

    const float decayStep = static_cast<float>(numSamples) / static_cast<float>(sr) * 28.0f;
    smoothPeakL = peakLDb > smoothPeakL ? peakLDb : std::max(-96.0f, smoothPeakL - decayStep);
    smoothPeakR = peakRDb > smoothPeakR ? peakRDb : std::max(-96.0f, smoothPeakR - decayStep);

    const float frameTpMax = juce::Decibels::gainToDecibels(std::max(tpL, tpR), -96.0f);
    if (frameTpMax > runningTruePeakMax)
        runningTruePeakMax = frameTpMax;
    if (frameTpMax >= -0.05f)
        ++runningClipCount;

    const double denom = std::sqrt(sumSqL * sumSqR);
    const float phaseCorr = denom > 1e-8 ? juce::jlimit(-1.0f, 1.0f, static_cast<float>(dotLR / denom)) : 1.0f;

    const float iLufsNow = meterIntegratedLufs.load();
    const float avgRmsDb = 0.5f * (rmsLDb + rmsRDb);
    const float plr = (runningTruePeakMax > -60.0f && iLufsNow > -60.0f)
        ? std::max(0.0f, runningTruePeakMax - iLufsNow)
        : std::max(0.0f, frameTpMax - avgRmsDb);

    meterPeakL.store(smoothPeakL);
    meterPeakR.store(smoothPeakR);
    meterRmsL.store(rmsLDb);
    meterRmsR.store(rmsRDb);
    meterTruePeakMax.store(runningTruePeakMax);
    meterDynamicRange.store(plr);
    meterCompGr.store(compGrBlockMin);
    meterLimGr.store(limGrBlockMin);
    meterPhaseCorr.store(phaseCorr);
    meterClipCount.store(runningClipCount);
}

juce::AudioProcessorEditor* CalibreMasterAudioProcessor::createEditor()
{
    return new CalibreMasterAudioProcessorEditor(*this);
}

void CalibreMasterAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty("activeTargetIndex", activeTargetIndex.load(), nullptr);
    state.setProperty("activePresetIndex", activePresetIndex.load(), nullptr);
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void CalibreMasterAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
    {
        auto tree = juce::ValueTree::fromXml(*xmlState);
        if (tree.hasProperty("activeTargetIndex"))
            activeTargetIndex.store(static_cast<int>(tree.getProperty("activeTargetIndex")));
        if (tree.hasProperty("activePresetIndex"))
            activePresetIndex.store(static_cast<int>(tree.getProperty("activePresetIndex")));
        apvts.replaceState(tree);
        slotStateA = apvts.copyState();
        slotStateB = apvts.copyState();
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CalibreMasterAudioProcessor();
}
