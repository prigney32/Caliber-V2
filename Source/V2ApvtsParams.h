#pragma once

#include "V2DSPContracts.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>
#include <memory>
#include <vector>

namespace calibre::v2::params {

inline juce::String dynBandParamId(int bandIndex, const char* suffix)
{
    return "dynB" + juce::String(bandIndex + 1) + suffix;
}

inline constexpr const char* kMatchBlendId = "v2MatchBlend";
inline constexpr const char* kMatchApplyId = "v2MatchApply";
inline constexpr const char* kMatchModeId  = "v2MatchMode";

inline void appendDynamicAndMatchParams(
    std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
{
    using Attributes = juce::AudioParameterFloatAttributes;

    // 8-band Dynamic EQ parameters (1-indexed IDs: dynB1On .. dynB8Range)
    for (int band = 0; band < kNumDynBands; ++band)
    {
        const juce::String labelPrefix = "Dyn B" + juce::String(band + 1) + " ";

        params.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID { dynBandParamId(band, "On"), 1 },
            labelPrefix + "Enable",
            false));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { dynBandParamId(band, "Thresh"), 1 },
            labelPrefix + "Threshold",
            juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f),
            -18.0f,
            Attributes().withLabel("dB")));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { dynBandParamId(band, "Ratio"), 1 },
            labelPrefix + "Ratio",
            juce::NormalisableRange<float>(1.0f, 20.0f, 0.05f, 0.45f),
            2.0f,
            Attributes().withLabel(":1")));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { dynBandParamId(band, "Range"), 1 },
            labelPrefix + "Range",
            juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f),
            6.0f,
            Attributes().withLabel("dB")));
    }

    // Spectral Matcher controls
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { kMatchBlendId, 1 },
        "Spectral Match Blend",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f),
        0.0f,
        Attributes().withLabel("%")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { kMatchApplyId, 1 },
        "Spectral Match Apply",
        false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { kMatchModeId, 1 },
        "Spectral Match Mode",
        juce::StringArray { "Off", "Dynamic Bias", "Static Target" },
        0));
}

} // namespace calibre::v2::params