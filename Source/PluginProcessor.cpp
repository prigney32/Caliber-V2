#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <algorithm>

juce::String CalibreMasterAudioProcessor::eqParamId(int bandIndex, const char* suffix)
{
    return "eqB" + juce::String(bandIndex + 1) + suffix;
}

const std::array<CalibreMasterAudioProcessor::EqModulePreset, 6>&
CalibreMasterAudioProcessor::getEqPresets()
{
    static const std::array<EqModulePreset, 6> presets {{
        { "Flat Mastering Init", true, 28.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
          { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } },

        { "Sub Clean & Air Lift", true, 30.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 0.9f, 0.4f, -1.1f, 0.0f, 0.6f, 0.5f, 1.6f },
          { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } },

        { "Warm Analog Tilt", true, 26.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 1.4f, 0.9f, -0.7f, 0.3f, -0.5f, 0.4f, 1.1f },
          { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } },

        { "Vocal & Mid Focus", true, 32.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 0.4f, -0.4f, -1.3f, 0.8f, 1.4f, -0.6f, 1.2f },
          { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } },

        { "Modern Rock Punch", true, 34.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 1.2f, 1.4f, -2.0f, -0.5f, 1.5f, 1.2f, 1.8f },
          { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } },

        { "Club Sub Weight", true, 28.0f,
          { 48, 115, 310, 950, 2600, 6200, 12500 },
          { 2.4f, 0.8f, -1.6f, -0.4f, 0.8f, 1.1f, 2.2f },
          { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f },
          { 0, 1, 1, 1, 1, 1, 2 } }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::CompModulePreset, 6>&
CalibreMasterAudioProcessor::getCompPresets()
{
    static const std::array<CompModulePreset, 6> presets {{
        { "Transparent Mastering Glue", true, -15.0f, 2.0f, 24.0f, 170.0f, 10.0f, 1.2f, 70.0f },
        { "Console Bus 2 dB Punch",     true, -18.0f, 3.0f, 30.0f, 110.0f,  6.0f, 2.2f, 85.0f },
        { "Parallel Density Lift",      true, -24.0f, 4.2f, 10.0f, 140.0f,  8.0f, 4.5f, 35.0f },
        { "Opto Smooth Leveling",       true, -14.0f, 1.7f, 35.0f, 280.0f, 16.0f, 1.0f, 65.0f },
        { "Dense Commercial Master",    true, -21.0f, 3.5f, 12.0f, 120.0f,  5.0f, 3.2f, 85.0f },
        { "Bypass / Flat Init",         false,-16.0f, 2.0f, 20.0f, 180.0f,  8.0f, 0.0f, 100.0f }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::SatModulePreset, 6>&
CalibreMasterAudioProcessor::getSatPresets()
{
    static const std::array<SatModulePreset, 6> presets {{
        { "Subtle Mastering Polish", true,  0, 14.0f,  0.2f, 25.0f },
        { "Fender Tweed Warmth",     true,  1, 36.0f,  0.8f, 48.0f },
        { "Tape 15 IPS Silk",        true,  2, 32.0f, -0.4f, 55.0f },
        { "Console Iron Grit",       true,  3, 44.0f,  1.2f, 45.0f },
        { "High-End Air Exciter",    true,  1, 26.0f,  3.2f, 32.0f },
        { "Bypass / Clean Path",     false, 0,  0.0f,  0.0f,  0.0f }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::ImgModulePreset, 6>&
CalibreMasterAudioProcessor::getImgPresets()
{
    static const std::array<ImgModulePreset, 6> presets {{
        { "Balanced Mastering Width",  true,  108.0f, true,  110.0f,  0.5f },
        { "Wide Acoustic Stage",       true,  122.0f, true,   95.0f,  1.4f },
        { "Club Mono Bass (<145 Hz)",  true,  118.0f, true,  145.0f,  0.9f },
        { "Focused Center Punch",      true,   92.0f, true,  130.0f, -0.4f },
        { "Extra Wide Side Air",       true,  135.0f, true,  120.0f,  2.2f },
        { "Unity Stereo Init",         false, 100.0f, false, 100.0f,  0.0f }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::LimModulePreset, 6>&
CalibreMasterAudioProcessor::getLimPresets()
{
    static const std::array<LimModulePreset, 6> presets {{
        { "Streaming Safe (-1.0 dBTP)",   true, 4.0f, -1.0f,  90.0f },
        { "Apple Digital Master (-1.0)",  true, 2.5f, -1.0f, 125.0f },
        { "CD Commercial Loud (-0.3)",    true, 7.0f, -0.3f,  65.0f },
        { "Club Maximum Push (-0.5)",     true, 9.5f, -0.5f,  45.0f },
        { "Broadcast EBU Safe (-1.0)",    true, 1.0f, -1.0f, 180.0f },
        { "Unity Ceiling Protection",     true, 0.0f, -1.0f,  80.0f }
    }};
    return presets;
}

const std::array<CalibreMasterAudioProcessor::GlobalPresetRef, 6>&
CalibreMasterAudioProcessor::getFactoryPresets()
{
    static const std::array<GlobalPresetRef, 6> presets {{
        { "Transparent Streaming", -14.0f, 1, 0, 0, 0, 0 },
        { "Tweed Warmth & Glue",   -13.0f, 2, 1, 1, 0, 0 },
        { "Modern Rock Punch",     -11.0f, 4, 1, 3, 2, 2 },
        { "Tape 15 IPS Indie",     -14.0f, 2, 3, 2, 1, 1 },
        { "Club & Electronic Push", -9.0f, 5, 4, 2, 2, 3 },
        { "Flat Mastering Init",   -14.0f, 0, 5, 5, 5, 5 }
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

    // 01. 7-Band Multi-Band Parametric Mastering EQ + HPF
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqEnabled"), "EQ Active", true));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("hpEnabled"), "HPF Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("hpFreq"), "HPF Cutoff",
        juce::NormalisableRange<float>(20.0f, 160.0f, 1.0f, 0.5f), 28.0f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB1On"), "EQ Band 1 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB1Type"), "EQ Band 1 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB1Freq"), "EQ Band 1 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 48.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB1Gain"), "EQ Band 1 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.8f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB1Q"), "EQ Band 1 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 0.7f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB2On"), "EQ Band 2 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB2Type"), "EQ Band 2 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 1));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB2Freq"), "EQ Band 2 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 115.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB2Gain"), "EQ Band 2 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.3f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB2Q"), "EQ Band 2 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.0f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB3On"), "EQ Band 3 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB3Type"), "EQ Band 3 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 1));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB3Freq"), "EQ Band 3 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 310.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB3Gain"), "EQ Band 3 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), -0.9f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB3Q"), "EQ Band 3 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.2f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB4On"), "EQ Band 4 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB4Type"), "EQ Band 4 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 1));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB4Freq"), "EQ Band 4 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 950.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB4Gain"), "EQ Band 4 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB4Q"), "EQ Band 4 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.1f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB5On"), "EQ Band 5 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB5Type"), "EQ Band 5 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 1));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB5Freq"), "EQ Band 5 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 2600.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB5Gain"), "EQ Band 5 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.6f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB5Q"), "EQ Band 5 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.0f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB6On"), "EQ Band 6 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB6Type"), "EQ Band 6 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 1));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB6Freq"), "EQ Band 6 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 6200.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB6Gain"), "EQ Band 6 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.5f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB6Q"), "EQ Band 6 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 1.1f));

    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqB7On"), "EQ Band 7 Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("eqB7Type"), "EQ Band 7 Type",
        juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, 2));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB7Freq"), "EQ Band 7 Freq",
        juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), 12500.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB7Gain"), "EQ Band 7 Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 1.3f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("eqB7Q"), "EQ Band 7 Q",
        juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), 0.7f));

    // 02. Glue Bus Compressor (with Knee)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("compEnabled"), "Compressor Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compThresh"), "Comp Threshold",
        juce::NormalisableRange<float>(-36.0f, 0.0f, 0.5f), -15.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compRatio"), "Comp Ratio",
        juce::NormalisableRange<float>(1.2f, 10.0f, 0.1f, 0.6f), 2.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compAttack"), "Comp Attack",
        juce::NormalisableRange<float>(0.5f, 100.0f, 0.5f, 0.45f), 24.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compRelease"), "Comp Release",
        juce::NormalisableRange<float>(40.0f, 1000.0f, 5.0f, 0.45f), 170.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compKnee"), "Comp Knee",
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.5f), 10.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compMakeup"), "Comp Makeup",
        juce::NormalisableRange<float>(0.0f, 12.0f, 0.1f), 1.2f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compMix"), "Comp Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 70.0f));

    // 03. Harmonic Exciter (4x Oversampled)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("satEnabled"), "Exciter Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("satMode"), "Exciter Mode",
        juce::StringArray { "Clean", "Tweed", "Tape 15", "Transformer" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satDrive"), "Exciter Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 14.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satTone"), "Exciter Tone",
        juce::NormalisableRange<float>(-6.0f, 6.0f, 0.1f), 0.2f));
  p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("satMix"), "Exciter Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 25.0f));

    // 04. M/S Stereo Imager + Low-End Mono Maker
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("imgEnabled"), "Imager Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("imgWidth"), "Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 108.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("monoMakerOn"), "Mono Maker Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("monoMakerFreq"), "Mono Maker Freq",
        juce::NormalisableRange<float>(40.0f, 250.0f, 5.0f), 110.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("sideTilt"), "Side Air",
        juce::NormalisableRange<float>(-6.0f, 6.0f, 0.1f), 0.5f));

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
    const double sr = sampleRate > 1000.0 ? sampleRate : 48000.0;
    currentSampleRate.store(sr);
    lufsHopTargetSamples = std::max(1, static_cast<int>(std::round(sr * 0.1)));

    juce::dsp::ProcessSpec stereoSpec { sr, static_cast<juce::uint32>(samplesPerBlock), 2 };
    juce::dsp::ProcessSpec monoSpec   { sr, static_cast<juce::uint32>(samplesPerBlock), 1 };

    eqHp.prepare(stereoSpec);
    for (auto& band : eqBands)
        band.prepare(stereoSpec);

    satOversampling.initProcessing(static_cast<size_t>(samplesPerBlock));
    satOversampling.reset();
    satToneFilter.prepare(stereoSpec);

    sideMonoMakerHp.prepare(monoSpec);
    sideAirTilt.prepare(monoSpec);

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

void CalibreMasterAudioProcessor::applyEqPreset(int index)
{
    const auto& presets = getEqPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];

    setParameterValue("eqEnabled", 1.0f);
    setParameterValue("hpEnabled", pr.hpEnabled ? 1.0f : 0.0f);
    setParameterValue("hpFreq", pr.hpFreq);
    for (int i = 0; i < kNumEqBands; ++i)
    {
        setParameterValue(eqParamId(i, "On"),   1.0f);
        setParameterValue(eqParamId(i, "Type"), static_cast<float>(pr.types[static_cast<size_t>(i)]));
        setParameterValue(eqParamId(i, "Freq"), pr.freqs[static_cast<size_t>(i)]);
        setParameterValue(eqParamId(i, "Gain"), pr.gains[static_cast<size_t>(i)]);
        setParameterValue(eqParamId(i, "Q"),    pr.qs[static_cast<size_t>(i)]);
    }
}

void CalibreMasterAudioProcessor::applyCompPreset(int index)
{
    const auto& presets = getCompPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    setParameterValue("compEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("compThresh",  pr.thresh);
    setParameterValue("compRatio",   pr.ratio);
    setParameterValue("compAttack",  pr.attack);
    setParameterValue("compRelease", pr.release);
    setParameterValue("compKnee",    pr.knee);
    setParameterValue("compMakeup",  pr.makeup);
    setParameterValue("compMix",     pr.mix);
}

void CalibreMasterAudioProcessor::applySatPreset(int index)
{
    const auto& presets = getSatPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    setParameterValue("satEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("satMode",    static_cast<float>(pr.mode));
    setParameterValue("satDrive",   pr.drive);
    setParameterValue("satTone",    pr.tone);
    setParameterValue("satMix",     pr.mix);
}

void CalibreMasterAudioProcessor::applyImgPreset(int index)
{
    const auto& presets = getImgPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    setParameterValue("imgEnabled",    pr.enabled ? 1.0f : 0.0f);
    setParameterValue("imgWidth",      pr.width);
    setParameterValue("monoMakerOn",   pr.monoMakerOn ? 1.0f : 0.0f);
    setParameterValue("monoMakerFreq", pr.monoMakerFreq);
    setParameterValue("sideTilt",      pr.sideTilt);
}

void CalibreMasterAudioProcessor::applyLimPreset(int index)
{
    const auto& presets = getLimPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    setParameterValue("limEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("limDrive",   pr.drive);
    setParameterValue("limCeiling", pr.ceiling);
    setParameterValue("limRelease", pr.release);
}

void CalibreMasterAudioProcessor::applyFactoryPreset(int index)
{
    const auto& presets = getFactoryPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    activePresetIndex.store(index);
    applyEqPreset(pr.eqIdx);
    applyCompPreset(pr.compIdx);
    applySatPreset(pr.satIdx);
    applyImgPreset(pr.imgIdx);
    applyLimPreset(pr.limIdx);
}

void CalibreMasterAudioProcessor::flattenEqBands()
{
    for (int i = 0; i < kNumEqBands; ++i)
        setParameterValue(eqParamId(i, "Gain"), 0.0f);
}

void CalibreMasterAudioProcessor::selectSlot(int slotIndex)
{
    const int target = slotIndex == 0 ? 0 : 1;
    if (target == activeSlot) return;

    if (activeSlot == 0) slotStateA = apvts.copyState();
    else                 slotStateB = apvts.copyState();

    activeSlot = target;
    const auto& nextTree = (activeSlot == 0) ? slotStateA : slotStateB;
    if (nextTree.isValid())
        apvts.replaceState(nextTree.createCopy());
}

void CalibreMasterAudioProcessor::copyActiveSlotToOther()
{
    auto snapshot = apvts.copyState();
    if (activeSlot == 0) slotStateB = snapshot;
    else                 slotStateA = snapshot;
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

    for (int i = 0; i < kNumEqBands; ++i)
    {
        const bool on = apvts.getRawParameterValue(eqParamId(i, "On"))->load() > 0.5f;
        const int type = static_cast<int>(apvts.getRawParameterValue(eqParamId(i, "Type"))->load());
        const float freq = juce::jlimit(20.0f, nyquistLimit,
            apvts.getRawParameterValue(eqParamId(i, "Freq"))->load());
        const float gainLin = juce::Decibels::decibelsToGain(
            on ? apvts.getRawParameterValue(eqParamId(i, "Gain"))->load() : 0.0f);
        const float q = apvts.getRawParameterValue(eqParamId(i, "Q"))->load();

        if (type == 0)
            *eqBands[static_cast<size_t>(i)].state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, freq, 0.707f, gainLin);
        else if (type == 2)
            *eqBands[static_cast<size_t>(i)].state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, freq, 0.707f, gainLin);
        else
            *eqBands[static_cast<size_t>(i)].state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, freq, q, gainLin);
    }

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
    if (mode == 1)
    {
        const float k = 1.0f + amount * 1.15f;
        const float bias = 0.08f * driveNorm;
        const float shaped = std::tanh((x + bias) * k) - std::tanh(bias * k);
        const float norm = std::max(0.001f, std::abs(std::tanh((1.0f + bias) * k) - std::tanh(bias * k)));
        return shaped / norm;
    }
    if (mode == 2)
    {
        const float k = 1.0f + amount * 0.9f;
        return std::atan(x * k * 1.35f) / std::atan(k * 1.35f);
    }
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

    preBypassBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
    preBypassBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

    float compGrBlockMin = 0.0f;
    float limGrBlockMin = 0.0f;

    if (!bypassed)
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);

        // 01. 7-Band Multi-Band Parametric EQ + HPF
        if (apvts.getRawParameterValue("eqEnabled")->load() > 0.5f)
        {
            eqHp.process(context);
            for (auto& band : eqBands)
                band.process(context);
        }

        // 02. Stereo-Linked Soft-Knee VCA Bus Compressor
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

        // 03. 4x Oversampled Harmonic Exciter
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

        // 04. M/S Stereo Imager + Mono Maker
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

        // 05. True-Peak Brickwall Maximizer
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
                    limEnvGain = desiredGain;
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

    const float dimOffset = apvts.getRawParameterValue("dimEnabled")->load() > 0.5f ? -12.0f : 0.0f;
    const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("outGain")->load() + dimOffset);
    buffer.applyGain(outGain);

    // Telemetry + Scope Ring Buffer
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

        const float midL = std::abs(-0.0625f * prevL[0] + 0.5625f * prevL[1] + 0.5625f * prevL[2] - 0.0625f * sl);
        const float midR = std::abs(-0.0625f * prevR[0] + 0.5625f * prevR[1] + 0.5625f * prevR[2] - 0.0625f * srSample);
        tpL = std::max(tpL, std::max(al, midL));
        tpR = std::max(tpR, std::max(ar, midR));

        prevL[0] = prevL[1]; prevL[1] = prevL[2]; prevL[2] = sl;
        prevR[0] = prevR[1]; prevR[1] = prevR[2]; prevR[2] = srSample;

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

            const int mCount = std::min(4, lufsBlocksFilled);
            double mSum = 0.0;
            for (int k = 0; k < mCount; ++k)
                mSum += lufsBlocks[static_cast<size_t>((lufsBlockCursor - 1 - k + kLufsWindowBlocks) % kLufsWindowBlocks)];
            const double mAvg = mCount > 0 ? mSum / mCount : 0.0;
            meterMomentaryLufs.store(mAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(mAvg)) : -70.0f);

            double sSum = 0.0;
            for (int k = 0; k < lufsBlocksFilled; ++k)
                sSum += lufsBlocks[static_cast<size_t>(k)];
            const double sAvg = lufsBlocksFilled > 0 ? sSum / lufsBlocksFilled : 0.0;
            meterShortTermLufs.store(sAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(sAvg)) : -70.0f);

            const double blockLufs = meanSq > 1e-8 ? (-0.691 + 10.0 * std::log10(meanSq)) : -120.0;
            if (blockLufs > -68.0)
            {
                integratedEnergySum += meanSq;
                ++integratedBlockCount;
            }
            const double iAvg = integratedBlockCount > 0 ? (integratedEnergySum / integratedBlockCount) : 0.0;
            meterIntegratedLufs.store(iAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(iAvg)) : -70.0f);
        }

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
    if (frameTpMax > runningTruePeakMax) runningTruePeakMax = frameTpMax;
    if (frameTpMax >= -0.05f) ++runningClipCount;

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
