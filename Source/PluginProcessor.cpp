#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <algorithm>

CalibreMasterAudioProcessor::CalibreMasterAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "CalibreMasterState", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
CalibreMasterAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    // Global & Input
    p.push_back(std::make_unique<juce::AudioParameterBool>("globalBypass", "Global Bypass", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("inGain", "Input Gain", -12.0f, 12.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>("monoCheck", "Mono Check", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>("phaseInvert", "Phase Invert", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("outGain", "Output Trim", -12.0f, 6.0f, 0.0f));

    // 01. Parametric EQ
    p.push_back(std::make_unique<juce::AudioParameterBool>("eqEnabled", "EQ Active", true));
    p.push_back(std::make_unique<juce::AudioParameterBool>("hpEnabled", "HPF Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("hpFreq", "HPF Freq",
        juce::NormalisableRange<float>(20.0f, 160.0f, 1.0f, 0.5f), 28.0f));

    p.push_back(std::make_unique<juce::AudioParameterFloat>("lowFreq", "Low Shelf Freq",
        juce::NormalisableRange<float>(30.0f, 320.0f, 1.0f, 0.5f), 80.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("lowGain", "Low Shelf Gain", -12.0f, 12.0f, 0.8f));

    p.push_back(std::make_unique<juce::AudioParameterFloat>("lowMidFreq", "Low-Mid Freq",
        juce::NormalisableRange<float>(120.0f, 2000.0f, 1.0f, 0.45f), 310.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("lowMidGain", "Low-Mid Gain", -12.0f, 12.0f, -0.9f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("lowMidQ", "Low-Mid Q", 0.4f, 8.0f, 1.2f));

    p.push_back(std::make_unique<juce::AudioParameterFloat>("highMidFreq", "Presence Freq",
        juce::NormalisableRange<float>(800.0f, 10000.0f, 1.0f, 0.45f), 3200.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("highMidGain", "Presence Gain", -12.0f, 12.0f, 0.7f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("highMidQ", "Presence Q", 0.4f, 8.0f, 1.0f));

    p.push_back(std::make_unique<juce::AudioParameterFloat>("highFreq", "Air Shelf Freq",
        juce::NormalisableRange<float>(2500.0f, 18000.0f, 1.0f, 0.5f), 11500.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("highGain", "Air Shelf Gain", -12.0f, 12.0f, 1.2f));

    // 02. Glue Bus Compressor
    p.push_back(std::make_unique<juce::AudioParameterBool>("compEnabled", "Comp Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compThresh", "Comp Threshold", -36.0f, 0.0f, -15.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compRatio", "Comp Ratio", 1.2f, 10.0f, 2.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compAttack", "Comp Attack",
        juce::NormalisableRange<float>(0.5f, 100.0f, 0.5f, 0.5f), 22.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compRelease", "Comp Release",
        juce::NormalisableRange<float>(40.0f, 1000.0f, 5.0f, 0.5f), 160.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compMakeup", "Comp Makeup", 0.0f, 12.0f, 1.2f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("compMix", "Comp Mix", 0.0f, 100.0f, 70.0f));

    // 03. Harmonic Exciter
    p.push_back(std::make_unique<juce::AudioParameterBool>("satEnabled", "Exciter Active", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>("satMode", "Exciter Mode",
        juce::StringArray { "Clean", "Tweed", "Tape 15", "Transformer" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("satDrive", "Exciter Drive", 0.0f, 100.0f, 12.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("satTone", "Exciter Tone", -6.0f, 6.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("satMix", "Exciter Mix", 0.0f, 100.0f, 25.0f));

    // 04. M/S Stereo Imager
    p.push_back(std::make_unique<juce::AudioParameterBool>("imgEnabled", "Imager Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("imgWidth", "Stereo Width", 0.0f, 200.0f, 106.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>("monoMakerOn", "Mono Maker Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("monoMakerFreq", "Mono Maker Freq", 40.0f, 250.0f, 100.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("sideTilt", "Side Air", -6.0f, 6.0f, 0.4f));

    // 05. True-Peak Maximizer
    p.push_back(std::make_unique<juce::AudioParameterBool>("limEnabled", "Limiter Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("limDrive", "Maximizer Push", 0.0f, 18.0f, 4.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("limCeiling", "True-Peak Ceiling", -3.0f, -0.1f, -1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("limRelease", "Limiter Release",
        juce::NormalisableRange<float>(10.0f, 500.0f, 5.0f, 0.5f), 90.0f));
    return { p.begin(), p.end() };
}

void CalibreMasterAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 48000.0;

    juce::dsp::ProcessSpec stereoSpec { currentSampleRate, static_cast<juce::uint32>(samplesPerBlock), 2 };
    juce::dsp::ProcessSpec monoSpec   { currentSampleRate, static_cast<juce::uint32>(samplesPerBlock), 1 };

    eqHp.prepare(stereoSpec);
    eqLowShelf.prepare(stereoSpec);
    eqLowMid.prepare(stereoSpec);
    eqHighMid.prepare(stereoSpec);
    eqHighShelf.prepare(stereoSpec);

    busComp.prepare(stereoSpec);
    satToneFilter.prepare(stereoSpec);

    sideMonoMakerHp.prepare(monoSpec);
    sideAirTilt.prepare(monoSpec);

    brickwallLimiter.prepare(stereoSpec);

    dryScratchBuffer.setSize(2, samplesPerBlock);
    updateFilters();
}

void CalibreMasterAudioProcessor::releaseResources()
{
}

bool CalibreMasterAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void CalibreMasterAudioProcessor::updateFilters()
{
    auto sr = currentSampleRate;
    auto hpOn = apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    auto hpFreq = hpOn ? apvts.getRawParameterValue("hpFreq")->load() : 10.0f;

    *eqHp.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, hpFreq, 0.707f);
    *eqLowShelf.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        sr, apvts.getRawParameterValue("lowFreq")->load(), 0.707f,
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("lowGain")->load()));
    *eqLowMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        sr, apvts.getRawParameterValue("lowMidFreq")->load(),
        apvts.getRawParameterValue("lowMidQ")->load(),
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("lowMidGain")->load()));
    *eqHighMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        sr, apvts.getRawParameterValue("highMidFreq")->load(),
        apvts.getRawParameterValue("highMidQ")->load(),
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("highMidGain")->load()));
    *eqHighShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, apvts.getRawParameterValue("highFreq")->load(), 0.707f,
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("highGain")->load()));

    *satToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, 3200.0f, 0.707f,
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue("satTone")->load()));

    auto monoMakerOn = apvts.getRawParameterValue("monoMakerOn")->load() > 0.5f;
    auto mmFreq = monoMakerOn ? apvts.getRawParameterValue("monoMakerFreq")->load() : 10.0f;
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
    // Iron-core Transformer
    const float k = 1.0f + amount * 1.35f;
    const float core = std::tanh(x * k) + 0.06f * driveNorm * (x * x - 0.33f);
    return juce::jlimit(-1.0f, 1.0f, core / std::tanh(k));
}

void CalibreMasterAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || numSamples == 0)
        return;

    if (dryScratchBuffer.getNumSamples() < numSamples)
        dryScratchBuffer.setSize(2, numSamples, false, false, true);

    updateFilters();

    const bool bypassed = apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const float inGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("inGain")->load());
    const float polarity = apvts.getRawParameterValue("phaseInvert")->load() > 0.5f ? -1.0f : 1.0f;
    const bool monoCheck = apvts.getRawParameterValue("monoCheck")->load() > 0.5f;

    buffer.applyGain(inGain * polarity);

    if (monoCheck)
    {
        auto* l = buffer.getWritePointer(0);
        auto* r = buffer.getWritePointer(1);
        for (int i = 0; i < numSamples; ++i)
        {
            const float m = 0.5f * (l[i] + r[i]);
            l[i] = m;
            r[i] = m;
        }
    }

    float compGrEst = 0.0f;
    float limGrEst = 0.0f;

    if (!bypassed)
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);

        // 01. Parametric EQ
        if (apvts.getRawParameterValue("eqEnabled")->load() > 0.5f)
        {
            eqHp.process(context);
            eqLowShelf.process(context);
            eqLowMid.process(context);
            eqHighMid.process(context);
            eqHighShelf.process(context);
        }

        // 02. Glue Bus Compressor (parallel wet/dry)
        if (apvts.getRawParameterValue("compEnabled")->load() > 0.5f)
        {
            const float prePeak = buffer.getMagnitude(0, numSamples);
            dryScratchBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
            dryScratchBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

            busComp.setThreshold(apvts.getRawParameterValue("compThresh")->load());
            busComp.setRatio(apvts.getRawParameterValue("compRatio")->load());
            busComp.setAttack(apvts.getRawParameterValue("compAttack")->load());
            busComp.setRelease(apvts.getRawParameterValue("compRelease")->load());
            busComp.process(context);

            const float postPeak = buffer.getMagnitude(0, numSamples);
            if (prePeak > 1e-5f && postPeak < prePeak)
                compGrEst = juce::Decibels::gainToDecibels(postPeak / prePeak);

            const float makeup = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("compMakeup")->load());
            const float wet = apvts.getRawParameterValue("compMix")->load() * 0.01f;
            const float dry = 1.0f - wet;

            for (int ch = 0; ch < 2; ++ch)
            {
                auto* dst = buffer.getWritePointer(ch);
                const auto* srcDry = dryScratchBuffer.getReadPointer(ch);
                for (int i = 0; i < numSamples; ++i)
                    dst[i] = srcDry[i] * dry + (dst[i] * makeup) * wet;
            }
        }

        // 03. Harmonic Exciter
        if (apvts.getRawParameterValue("satEnabled")->load() > 0.5f)
        {
            const int mode = static_cast<int>(apvts.getRawParameterValue("satMode")->load());
            const float driveNorm = apvts.getRawParameterValue("satDrive")->load() * 0.01f;
            const float wet = apvts.getRawParameterValue("satMix")->load() * 0.01f;
            const float dry = 1.0f - wet;

            dryScratchBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
            dryScratchBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

            for (int ch = 0; ch < 2; ++ch)
            {
                auto* dst = buffer.getWritePointer(ch);
                for (int i = 0; i < numSamples; ++i)
                    dst[i] = applySaturationSample(dst[i], mode, driveNorm);
            }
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

        // 05. True-Peak Brickwall Maximizer
        if (apvts.getRawParameterValue("limEnabled")->load() > 0.5f)
        {
            const float drive = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("limDrive")->load());
            const float ceilingDb = apvts.getRawParameterValue("limCeiling")->load();
            const float ceilingLin = juce::Decibels::decibelsToGain(ceilingDb);
            const float releaseMs = apvts.getRawParameterValue("limRelease")->load();

            buffer.applyGain(drive);
            const float preLimPeak = buffer.getMagnitude(0, numSamples);

            brickwallLimiter.setThreshold(ceilingDb);
            brickwallLimiter.setRelease(releaseMs);
            brickwallLimiter.process(context);

            // Safety true-peak clamp
            for (int ch = 0; ch < 2; ++ch)
            {
                auto* dst = buffer.getWritePointer(ch);
                for (int i = 0; i < numSamples; ++i)
                    dst[i] = juce::jlimit(-ceilingLin, ceilingLin, dst[i]);
            }

            const float postLimPeak = buffer.getMagnitude(0, numSamples);
            if (preLimPeak > 1e-5f && postLimPeak < preLimPeak)
                limGrEst = juce::Decibels::gainToDecibels(postLimPeak / preLimPeak);
        }
    }

    const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("outGain")->load());
    buffer.applyGain(outGain);

    // Update atomic metering for UI
    const float peakL = juce::Decibels::gainToDecibels(buffer.getMagnitude(0, 0, numSamples), -96.0f);
    const float peakR = juce::Decibels::gainToDecibels(buffer.getMagnitude(1, 0, numSamples), -96.0f);
    meterPeakL.store(peakL);
    meterPeakR.store(peakR);
    meterCompGr.store(compGrEst);
    meterLimGr.store(limGrEst);
}

juce::AudioProcessorEditor* CalibreMasterAudioProcessor::createEditor()
{
    return new CalibreMasterAudioProcessorEditor(*this);
}

void CalibreMasterAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void CalibreMasterAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CalibreMasterAudioProcessor();
}
