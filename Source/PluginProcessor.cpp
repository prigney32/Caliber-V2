#include "PluginProcessor.h"
#include "V2ApvtsParams.h"
#include "TonalZones.h"
#include "PluginEditor.h"
#include <cmath>
#include <algorithm>

juce::String CaliberV2AudioProcessor::eqParamId(int bandIndex, const char* suffix)
{
    return "eqB" + juce::String(bandIndex + 1) + suffix;
}

const std::array<CaliberV2AudioProcessor::EqModulePreset, 120>&
CaliberV2AudioProcessor::getEqPresets()
{
    static std::array<EqModulePreset, 120> presets {{
        { "Mastering", "Flat Mastering Init",      true, true, 28.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, {  0.0f,  0.0f,  0.0f,  0.0f,  0.0f,  0.0f,  0.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Sub Clean & Air Lift",     true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, {  0.9f,  0.4f, -1.1f,  0.0f,  0.6f,  0.5f,  1.6f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Warm Analog Tilt",         true, true, 26.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, {  1.4f,  0.9f, -0.7f,  0.3f, -0.5f,  0.4f,  1.1f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Modern Rock Punch",        true, true, 34.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, {  1.2f,  1.4f, -2.0f, -0.5f,  1.5f,  1.2f,  1.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Club Sub Weight",          true, true, 28.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, {  2.4f,  0.8f, -1.6f, -0.4f,  0.8f,  1.1f,  2.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Open & Airy Highs",        true, true, 32.0f, { 50.0f, 120.0f, 300.0f, 900.0f, 2800.0f, 6800.0f, 13000.0f }, {  0.5f,  0.0f, -0.9f, -0.2f,  0.7f,  1.1f,  2.3f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Mud Cut & Clarity",        true, true, 34.0f, { 52.0f, 130.0f, 280.0f, 800.0f, 2500.0f, 5800.0f, 12000.0f }, {  0.4f,  0.0f, -2.2f, -0.6f,  1.0f,  0.8f,  1.4f }, { 0.7f, 1.0f, 1.4f, 1.2f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Vinyl Roll-Off Warm",      true, true, 38.0f, { 55.0f, 125.0f, 320.0f, 950.0f, 2400.0f, 6000.0f, 11500.0f }, {  1.0f,  0.8f, -0.5f,  0.2f, -0.6f, -0.9f, -1.5f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Gentle Mid Smile",         true, true, 28.0f, { 48.0f, 115.0f, 310.0f, 1000.0f,2600.0f, 6200.0f, 12500.0f }, {  1.3f,  0.5f, -0.8f, -0.9f,  0.6f,  0.9f,  1.5f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Mastering", "Broadcast Safe Balance",   true, true, 36.0f, { 55.0f, 120.0f, 290.0f, 950.0f, 2800.0f, 6000.0f, 12000.0f }, { -0.5f,  0.3f, -1.2f,  0.4f,  1.1f,  0.5f,  0.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Pop Lead Presence & Air",    true, true, 85.0f, { 60.0f, 145.0f, 260.0f, 1100.0f, 3200.0f, 6500.0f, 12000.0f }, { -0.8f,  0.6f, -2.2f,  0.5f,  2.1f, -0.9f,  2.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Warm Intimate Ballad",       true, true, 75.0f, { 58.0f, 140.0f, 280.0f, 950.0f,  2800.0f, 6200.0f, 11500.0f }, { -0.6f,  1.2f, -1.4f,  0.4f,  1.0f, -0.6f,  1.6f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Modern Rap Forward",         true, true, 90.0f, { 62.0f, 150.0f, 250.0f, 1050.0f, 3000.0f, 6000.0f, 12500.0f }, { -1.2f,  0.4f, -2.6f,  0.8f,  2.4f,  0.6f,  2.2f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Rock Vocal Grit Cut",        true, true, 95.0f, { 65.0f, 160.0f, 290.0f, 1150.0f, 2800.0f, 5200.0f, 11000.0f }, { -1.4f,  0.2f, -2.4f,  1.2f,  2.6f,  0.8f,  1.4f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "R&B Silky Top Air",          true, true, 80.0f, { 60.0f, 145.0f, 270.0f, 950.0f,  2900.0f, 6800.0f, 13000.0f }, { -0.8f,  0.8f, -1.8f,  0.2f,  1.2f, -0.8f,  2.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Country Twang Presence",     true, true, 85.0f, { 60.0f, 150.0f, 280.0f, 1100.0f, 3100.0f, 6000.0f, 11500.0f }, { -1.0f,  0.4f, -2.0f,  0.8f,  2.2f,  0.6f,  1.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Broadcast / Podcast Voice",  true, true, 80.0f, { 60.0f, 135.0f, 260.0f, 900.0f,  2800.0f, 6200.0f, 11500.0f }, { -0.6f,  1.4f, -2.2f,  0.4f,  1.6f, -0.6f,  1.2f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Backing Vocal Tuck",         true, true, 120.0f,{ 70.0f, 180.0f, 320.0f, 1000.0f, 2600.0f, 5800.0f, 11500.0f }, { -2.0f, -1.0f, -2.2f, -0.8f,  0.6f, -1.0f,  1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "De-Ess Harshness Tamer",     true, true, 85.0f, { 60.0f, 145.0f, 270.0f, 1000.0f, 3000.0f, 6800.0f, 12500.0f }, { -0.8f,  0.6f, -1.8f,  0.4f,  1.0f, -2.6f,  1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.6f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Vocals", "Choir / Harmony Air",        true, true, 100.0f,{ 65.0f, 160.0f, 300.0f, 950.0f,  2800.0f, 6600.0f, 12500.0f }, { -1.6f, -0.6f, -1.8f, -0.4f,  0.8f,  0.4f,  2.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Fender Chime & Bite",         true, true, 85.0f, { 55.0f, 130.0f, 280.0f, 1150.0f, 2500.0f, 5600.0f, 11000.0f }, { -1.0f,  0.7f, -2.0f,  1.2f,  1.9f,  0.8f,  1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Electric Rhythm Tight",       true, true, 90.0f, { 60.0f, 140.0f, 270.0f, 900.0f,  2400.0f, 4800.0f, 10000.0f }, { -1.5f,  0.4f, -2.4f,  0.6f,  1.5f,  1.0f, -0.5f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Lead Guitar Solo Cut",        true, true, 95.0f, { 65.0f, 160.0f, 320.0f, 1200.0f, 2800.0f, 5200.0f, 10500.0f }, { -2.0f,  0.0f, -1.8f,  1.8f,  2.6f,  1.2f,  0.8f }, { 0.7f, 1.0f, 1.2f, 1.2f, 1.2f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Acoustic Strum Body",         true, true, 75.0f, { 55.0f, 130.0f, 260.0f, 850.0f,  2600.0f, 6500.0f, 12000.0f }, { -1.2f,  1.4f, -2.2f,  0.3f,  1.2f,  1.4f,  2.0f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Acoustic Fingerstyle Air",    true, true, 70.0f, { 55.0f, 135.0f, 290.0f, 950.0f,  3000.0f, 7000.0f, 13000.0f }, { -0.8f,  0.8f, -1.6f,  0.5f,  1.0f,  1.6f,  2.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Heavy Rhythm Chunk",          true, true, 80.0f, { 60.0f, 135.0f, 260.0f, 750.0f,  2300.0f, 4600.0f, 9500.0f  }, { -0.5f,  1.8f, -2.6f, -1.0f,  1.8f,  1.4f, -0.8f }, { 0.7f, 1.1f, 1.4f, 1.2f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Warm Jazz Archtop",           true, true, 75.0f, { 55.0f, 140.0f, 320.0f, 900.0f,  2200.0f, 4800.0f, 9500.0f  }, { -0.8f,  1.2f, -1.0f,  0.9f, -0.6f, -1.2f, -2.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Vintage British Bite",        true, true, 85.0f, { 60.0f, 145.0f, 300.0f, 1050.0f, 2600.0f, 5000.0f, 10000.0f }, { -1.4f,  0.6f, -1.8f,  1.5f,  2.2f,  1.0f,  0.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Modern Metal Scoop",          true, true, 85.0f, { 60.0f, 130.0f, 250.0f, 650.0f,  2800.0f, 5500.0f, 10500.0f }, {  0.0f,  2.0f, -2.8f, -2.2f,  2.2f,  1.6f, -0.5f }, { 0.7f, 1.1f, 1.3f, 1.3f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Guitar", "Slide / Resonator Twang",     true, true, 90.0f, { 60.0f, 150.0f, 320.0f, 1100.0f, 2900.0f, 6000.0f, 11500.0f }, { -1.5f,  0.3f, -2.0f,  1.4f,  2.4f,  1.5f,  1.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Concert Grand Clarity",         true, true, 38.0f, { 48.0f, 125.0f, 340.0f, 1000.0f, 2600.0f, 5800.0f, 11500.0f }, {  0.6f,  0.8f, -1.5f,  0.4f,  1.1f,  1.3f,  1.5f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Upright Piano Warmth",          true, true, 48.0f, { 55.0f, 140.0f, 320.0f, 900.0f,  2400.0f, 5200.0f, 10500.0f }, { -0.6f,  1.1f, -2.0f,  0.8f,  0.6f,  0.4f,  0.8f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Rhodes Suitcase Silk",          true, true, 45.0f, { 55.0f, 130.0f, 290.0f, 850.0f,  2200.0f, 5400.0f, 11000.0f }, {  0.4f,  1.4f, -1.8f,  0.6f,  1.2f,  0.7f,  0.5f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Wurlitzer Bark & Mid",          true, true, 55.0f, { 60.0f, 145.0f, 310.0f, 950.0f,  2500.0f, 5000.0f, 10000.0f }, { -0.8f,  0.8f, -1.5f,  1.5f,  1.8f,  0.5f, -0.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Clavinet Funk Clack",           true, true, 65.0f, { 60.0f, 150.0f, 300.0f, 1100.0f, 2800.0f, 5600.0f, 11000.0f }, { -1.4f,  0.2f, -2.0f,  1.2f,  2.2f,  1.4f,  1.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Hammond B3 Organ Roar",         true, true, 42.0f, { 52.0f, 125.0f, 290.0f, 900.0f,  2300.0f, 5200.0f, 10500.0f }, {  0.8f,  1.0f, -1.4f,  1.1f,  1.4f,  0.9f,  0.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Analog Polysynth Pad",          true, true, 50.0f, { 55.0f, 130.0f, 300.0f, 850.0f,  2500.0f, 6500.0f, 12500.0f }, { -0.5f,  0.5f, -1.8f, -0.4f,  0.6f,  1.2f,  2.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "EDM Pluck Synth Shine",         true, true, 70.0f, { 60.0f, 140.0f, 310.0f, 1000.0f, 3000.0f, 6800.0f, 13000.0f }, { -1.6f, -0.4f, -1.5f,  0.5f,  1.6f,  1.8f,  2.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Lead Synth Solo Cut",           true, true, 80.0f, { 65.0f, 150.0f, 320.0f, 1100.0f, 2800.0f, 6000.0f, 12000.0f }, { -2.0f, -0.5f, -1.6f,  1.4f,  2.2f,  1.5f,  1.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Keys", "Sub Synth Bass Foundation",     true, true, 26.0f, { 45.0f, 95.0f,  260.0f, 800.0f,  2200.0f, 5000.0f, 10000.0f }, {  2.6f,  1.4f, -1.8f, -0.8f,  0.5f, -0.8f, -1.8f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Sub Weight & Growl",            true, true, 32.0f, { 55.0f, 120.0f, 320.0f, 1100.0f, 2600.0f, 5200.0f, 10500.0f }, {  2.4f,  1.5f, -1.8f,  1.9f,  1.1f, -0.6f, -1.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Sub Heavy 808 Anchor",          true, true, 26.0f, { 48.0f, 95.0f,  260.0f, 750.0f,  2000.0f, 4500.0f, 9500.0f  }, {  3.0f,  1.2f, -2.2f,  0.4f, -0.4f, -1.2f, -2.2f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Fingerstyle Electric Low",      true, true, 34.0f, { 55.0f, 125.0f, 300.0f, 900.0f,  2200.0f, 4800.0f, 10000.0f }, {  1.8f,  1.2f, -1.6f,  0.8f,  0.4f, -0.8f, -1.6f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Pick Attack & Clank",           true, true, 36.0f, { 55.0f, 120.0f, 290.0f, 1000.0f, 2800.0f, 5400.0f, 10500.0f }, {  1.4f,  0.8f, -2.2f,  1.2f,  2.2f,  1.2f, -0.4f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Motown P-Bass Warmth",          true, true, 35.0f, { 55.0f, 130.0f, 280.0f, 750.0f,  1900.0f, 4200.0f, 9000.0f  }, {  1.6f,  1.8f, -1.2f,  0.5f, -0.8f, -1.6f, -2.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Synth Bass Grunt",              true, true, 30.0f, { 50.0f, 110.0f, 270.0f, 950.0f,  2500.0f, 5000.0f, 10000.0f }, {  2.2f,  1.4f, -1.8f,  1.6f,  1.4f,  0.2f, -0.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Upright Double Bass Round",     true, true, 38.0f, { 58.0f, 135.0f, 320.0f, 850.0f,  2100.0f, 4800.0f, 9800.0f  }, {  1.2f,  1.6f, -1.8f,  0.4f,  0.8f, -0.4f, -1.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Modern Metal Djent Bass",       true, true, 35.0f, { 55.0f, 115.0f, 260.0f, 950.0f,  2600.0f, 5200.0f, 10000.0f }, {  2.0f,  1.0f, -2.6f,  1.4f,  2.4f,  1.5f, -0.6f }, { 0.7f, 1.0f, 1.4f, 1.1f, 1.2f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Funk Slap & Pop Scoop",         true, true, 34.0f, { 52.0f, 110.0f, 320.0f, 650.0f,  2700.0f, 5800.0f, 11500.0f }, {  2.4f,  1.2f, -2.4f, -1.8f,  1.8f,  1.6f,  1.0f }, { 0.7f, 1.0f, 1.3f, 1.3f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Bass", "Distorted Fuzz Bass",           true, true, 38.0f, { 55.0f, 125.0f, 300.0f, 900.0f,  2400.0f, 4800.0f, 9500.0f  }, {  1.8f,  1.2f, -2.0f,  1.5f,  1.8f,  0.6f, -1.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Kick Thump & Snare Crack",     true, true, 32.0f, { 55.0f, 110.0f, 340.0f, 900.0f,  2400.0f, 4500.0f, 11000.0f }, {  2.2f,  1.1f, -2.4f, -0.4f,  1.2f,  1.9f,  1.6f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Modern Pop Drum Bus",          true, true, 30.0f, { 50.0f, 105.0f, 320.0f, 850.0f,  2500.0f, 5500.0f, 12000.0f }, {  2.0f,  0.8f, -2.2f, -0.6f,  1.0f,  1.5f,  2.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Hip-Hop Boom Bap Kit",         true, true, 30.0f, { 55.0f, 110.0f, 300.0f, 800.0f,  2200.0f, 4800.0f, 10500.0f }, {  2.4f,  1.4f, -1.8f,  0.0f,  1.0f,  1.2f,  0.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "EDM Club Kick & Snare",        true, true, 28.0f, { 48.0f, 100.0f, 310.0f, 850.0f,  2600.0f, 6000.0f, 12500.0f }, {  2.8f,  1.0f, -2.6f, -0.8f,  1.2f,  1.6f,  2.2f }, { 0.7f, 1.0f, 1.3f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Rock Kit Punch & Shells",      true, true, 34.0f, { 55.0f, 115.0f, 330.0f, 900.0f,  2400.0f, 4800.0f, 11000.0f }, {  1.8f,  1.2f, -2.2f, -0.4f,  1.4f,  1.6f,  1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Vintage 70s Dry Kit",          true, true, 38.0f, { 58.0f, 125.0f, 320.0f, 900.0f,  2200.0f, 4600.0f, 10000.0f }, {  1.0f,  1.4f, -1.6f,  0.4f,  0.6f, -0.4f, -1.0f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Metal Double Kick Clarity",    true, true, 36.0f, { 55.0f, 110.0f, 280.0f, 750.0f,  3000.0f, 5500.0f, 11500.0f }, {  2.2f,  0.6f, -2.8f, -1.2f,  2.2f,  2.0f,  1.4f }, { 0.7f, 1.0f, 1.4f, 1.2f, 1.1f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Parallel Crush Bus",           true, true, 32.0f, { 52.0f, 110.0f, 300.0f, 850.0f,  2500.0f, 5200.0f, 11500.0f }, {  2.6f,  1.2f, -2.0f, -0.4f,  1.6f,  1.8f,  1.8f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Airy Overhead Shimmer",        true, true, 65.0f, { 60.0f, 140.0f, 340.0f, 950.0f,  3000.0f, 7000.0f, 13000.0f }, { -1.5f, -0.8f, -1.8f, -0.4f,  0.8f,  1.6f,  2.6f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Drums", "Acoustic Jazz Room",           true, true, 36.0f, { 55.0f, 120.0f, 330.0f, 900.0f,  2400.0f, 5600.0f, 11500.0f }, {  0.8f,  0.6f, -1.4f,  0.2f,  0.6f,  0.8f,  1.2f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Arena Rock", "Arena Rock - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Rock", "Rock - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Alt Rock", "Alt Rock - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Modern Country", "Modern Country - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Indie Rock", "Indie Rock - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Open & Dynamic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Warm & Natural", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Smooth Vintage Glue", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Balanced Radio Ready", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Punchy Mid-Forward", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Wide & Polished", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Bright & Airy Edge", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Driven & Energetic", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Thick & Aggressive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } },
        { "Grunge Rock", "Grunge Rock - Loud Competitive", true, true, 30.0f, { 48.0f, 115.0f, 310.0f, 950.0f, 2600.0f, 6200.0f, 12500.0f }, { 1.2f, 0.9f, -1.1f, 0.2f, 1.1f, 1.0f, 1.4f }, { 0.7f, 1.0f, 1.2f, 1.1f, 1.0f, 1.1f, 0.7f }, { 0, 1, 1, 1, 1, 1, 2 } }
    }};
        static const bool genreEqDifferentiated = []() {
        const float genreHp[6] = { 28.0f, 32.0f, 34.0f, 30.0f, 36.0f, 33.0f };
        const float genreFreqs[6][7] = {
            { 46.0f, 110.0f, 290.0f,  950.0f, 2700.0f, 6400.0f, 13000.0f },
            { 50.0f, 120.0f, 310.0f, 1000.0f, 2600.0f, 5800.0f, 12000.0f },
            { 52.0f, 125.0f, 280.0f,  850.0f, 2800.0f, 6200.0f, 12500.0f },
            { 48.0f, 115.0f, 270.0f, 1100.0f, 3100.0f, 6800.0f, 13500.0f },
            { 55.0f, 135.0f, 330.0f,  900.0f, 2400.0f, 5600.0f, 11500.0f },
            { 48.0f, 110.0f, 260.0f,  750.0f, 2500.0f, 5200.0f, 10500.0f }
        };
        const float genreBase[6][7] = {
            {  1.6f,  1.1f, -1.5f,  0.2f,  1.3f,  1.2f,  1.8f },
            {  1.2f,  1.3f, -1.3f,  0.5f,  1.4f,  0.9f,  1.2f },
            {  1.4f,  0.8f, -1.8f, -0.4f,  1.6f,  1.3f,  1.5f },
            {  1.3f,  0.7f, -1.6f,  0.4f,  1.5f,  1.4f,  2.1f },
            {  0.6f,  1.1f, -0.9f,  0.7f,  0.8f,  0.6f,  1.1f },
            {  1.8f,  1.6f, -2.1f, -0.6f,  1.9f,  0.8f,  0.4f }
        };
        const float styleDelta[10][7] = {
            { -0.3f, -0.2f,  0.3f,  0.0f, -0.2f,  0.1f,  0.3f },
            {  0.5f,  0.7f, -0.2f,  0.3f, -0.5f, -0.6f, -0.7f },
            {  0.4f,  0.6f, -0.4f,  0.4f, -0.3f, -0.4f, -0.3f },
            {  0.1f,  0.0f, -0.4f,  0.1f,  0.3f,  0.3f,  0.4f },
            { -0.2f,  0.3f, -0.6f,  0.9f,  0.8f,  0.2f, -0.1f },
            {  0.4f, -0.2f, -0.5f, -0.3f,  0.4f,  0.7f,  0.9f },
            { -0.3f, -0.3f, -0.4f,  0.1f,  0.7f,  1.1f,  1.4f },
            {  0.5f,  0.6f, -0.7f,  0.5f,  0.9f,  0.5f,  0.3f },
            {  0.9f,  0.9f, -0.9f,  0.3f,  0.6f,  0.1f, -0.3f },
            {  0.8f,  0.4f, -1.0f, -0.2f,  1.0f,  0.9f,  1.1f }
        };
        for (int g = 0; g < 6; ++g) {
            for (int s = 0; s < 10; ++s) {
                auto& p = presets[static_cast<size_t>(60 + g * 10 + s)];
                p.hpFreq = genreHp[g] + (s == 1 ? -2.0f : (s == 9 ? 3.0f : 0.0f));
                for (int b = 0; b < 7; ++b) {
                    p.freqs[static_cast<size_t>(b)] = genreFreqs[g][b];
                    p.gains[static_cast<size_t>(b)] = genreBase[g][b] + styleDelta[s][b];
                }
            }
        }
        return true;
    }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::CompModulePreset, 120>& CaliberV2AudioProcessor::getCompPresets()
{
    static std::array<CompModulePreset, 120> presets {{
        { "Mastering", "Transparent Mastering Glue", true, -15.0f, 2.0f, 24.0f, 170.0f, 10.0f, 1.2f,  70.0f },
        { "Mastering", "Console Bus 2 dB Punch",     true, -18.0f, 3.0f, 30.0f, 110.0f,  6.0f, 2.2f,  85.0f },
        { "Mastering", "Parallel Density Lift",      true, -24.0f, 4.2f, 10.0f, 140.0f,  8.0f, 4.5f,  35.0f },
        { "Mastering", "Opto Smooth Leveling",       true, -14.0f, 1.7f, 35.0f, 280.0f, 16.0f, 1.0f,  65.0f },
        { "Mastering", "Dense Commercial Master",    true, -21.0f, 3.5f, 12.0f, 120.0f,  5.0f, 3.2f,  85.0f },
        { "Mastering", "Bypass / Flat Init",         false,-16.0f, 2.0f, 20.0f, 180.0f,  8.0f, 0.0f, 100.0f },
        { "Mastering", "Gentle 1.5:1 Kiss",          true, -13.0f, 1.5f, 28.0f, 220.0f, 12.0f, 0.8f,  60.0f },
        { "Mastering", "Club Glue & Pump",           true, -20.0f, 4.0f, 18.0f,  95.0f,  6.0f, 2.8f,  75.0f },
        { "Mastering", "Warm Vintage Tape Glue",     true, -17.0f, 2.2f, 22.0f, 240.0f, 14.0f, 1.5f,  70.0f },
        { "Mastering", "Broadcast Tight Leveler",    true, -22.0f, 3.8f,  8.0f, 160.0f,  6.0f, 3.4f,  90.0f },
        { "Vocals", "Smooth Leveler",             true, -19.0f, 3.0f, 12.0f, 145.0f, 14.0f, 2.6f,  85.0f },
        { "Vocals", "Pop Lead Lock",              true, -22.0f, 4.0f,  8.0f, 105.0f,  8.0f, 3.6f,  90.0f },
        { "Vocals", "Intimate Opto Cushion",      true, -16.0f, 2.2f, 20.0f, 220.0f, 16.0f, 1.8f,  75.0f },
        { "Vocals", "Modern Rap Punch",           true, -21.0f, 4.2f,  6.0f,  95.0f,  6.0f, 3.4f,  90.0f },
        { "Vocals", "Rock Vocal Aggression",      true, -23.0f, 4.8f, 10.0f, 110.0f,  8.0f, 4.0f,  85.0f },
        { "Vocals", "R&B Silky Glue",             true, -18.0f, 2.6f, 16.0f, 180.0f, 14.0f, 2.2f,  80.0f },
        { "Vocals", "Broadcast Voice Leveler",    true, -22.0f, 3.8f,  8.0f, 130.0f, 10.0f, 3.2f,  90.0f },
        { "Vocals", "Parallel Vocal Density",     true, -26.0f, 5.0f,  8.0f, 120.0f,  8.0f, 4.5f,  35.0f },
        { "Vocals", "Backing Vocal Control",      true, -20.0f, 3.4f, 14.0f, 140.0f, 10.0f, 2.6f,  85.0f },
        { "Vocals", "Gentle Dynamic Kiss",        true, -15.0f, 1.8f, 24.0f, 240.0f, 16.0f, 1.2f,  65.0f },
        { "Guitar", "Sustain & Tightness",           true, -17.0f, 2.6f, 22.0f, 150.0f,  9.0f, 1.8f,  80.0f },
        { "Guitar", "Country Chicken Pickin",        true, -22.0f, 4.5f,  8.0f, 110.0f,  6.0f, 3.5f,  85.0f },
        { "Guitar", "Acoustic Strum Control",        true, -18.0f, 2.8f, 18.0f, 160.0f, 10.0f, 2.0f,  75.0f },
        { "Guitar", "Fingerstyle Smooth",            true, -16.0f, 2.2f, 26.0f, 210.0f, 12.0f, 1.4f,  70.0f },
        { "Guitar", "Heavy Rhythm Glue",             true, -19.0f, 3.2f, 20.0f, 120.0f,  7.0f, 2.2f,  80.0f },
        { "Guitar", "Lead Solo Sustain",             true, -21.0f, 3.6f, 14.0f, 190.0f,  8.0f, 3.0f,  85.0f },
        { "Guitar", "Funk Clean Snap",               true, -20.0f, 4.0f, 12.0f,  95.0f,  5.0f, 2.8f,  80.0f },
        { "Guitar", "Warm Jazz Archtop",             true, -15.0f, 2.0f, 30.0f, 240.0f, 14.0f, 1.2f,  65.0f },
        { "Guitar", "Parallel Acoustic Body",        true, -26.0f, 4.5f, 10.0f, 140.0f,  8.0f, 4.2f,  40.0f },
        { "Guitar", "Rock Rhythm Punch",             true, -18.0f, 3.0f, 25.0f, 130.0f,  7.0f, 2.0f,  85.0f },
        { "Keys", "Piano Dynamic Cushion",           true, -15.0f, 1.8f, 32.0f, 260.0f, 16.0f, 1.2f,  65.0f },
        { "Keys", "Pop Piano Forward",               true, -19.0f, 3.2f, 16.0f, 150.0f,  9.0f, 2.4f,  85.0f },
        { "Keys", "Upright Felt Tamer",              true, -17.0f, 2.4f, 24.0f, 200.0f, 12.0f, 1.6f,  75.0f },
        { "Keys", "Rhodes Smooth Level",             true, -18.0f, 2.6f, 20.0f, 220.0f, 12.0f, 1.8f,  75.0f },
        { "Keys", "Wurlitzer Bite Control",          true, -19.0f, 3.4f, 14.0f, 130.0f,  8.0f, 2.5f,  85.0f },
        { "Keys", "Clavinet Funk Clamp",             true, -21.0f, 4.2f,  9.0f,  95.0f,  6.0f, 3.0f,  85.0f },
        { "Keys", "Hammond B3 Glue",                 true, -17.0f, 2.5f, 22.0f, 180.0f, 10.0f, 1.6f,  75.0f },
        { "Keys", "Synth Pad Lush Hold",             true, -16.0f, 2.0f, 28.0f, 300.0f, 14.0f, 1.2f,  60.0f },
        { "Keys", "Pluck Synth Snap",                true, -18.0f, 3.0f, 20.0f, 110.0f,  7.0f, 2.0f,  80.0f },
        { "Keys", "Mono Lead Anchor",                true, -20.0f, 3.5f, 12.0f, 140.0f,  8.0f, 2.6f,  85.0f },
        { "Bass", "Rock-Solid Anchor",               true, -20.0f, 3.8f, 15.0f, 130.0f,  7.0f, 3.0f,  90.0f },
        { "Bass", "808 Sub Consistency",             true, -21.0f, 4.0f, 18.0f, 140.0f,  6.0f, 2.8f,  90.0f },
        { "Bass", "Fingerstyle Even Low",            true, -18.0f, 3.2f, 20.0f, 160.0f,  9.0f, 2.2f,  85.0f },
        { "Bass", "Pick Attack Tightener",           true, -19.0f, 3.6f, 12.0f, 115.0f,  6.0f, 2.6f,  85.0f },
        { "Bass", "Motown Opto Level",               true, -17.0f, 2.5f, 28.0f, 240.0f, 14.0f, 1.8f,  80.0f },
        { "Bass", "Funk Slap Peak Tamer",            true, -22.0f, 4.5f,  6.0f, 100.0f,  5.0f, 3.4f,  90.0f },
        { "Bass", "Synth Bass Punch",                true, -19.0f, 3.4f, 16.0f, 125.0f,  7.0f, 2.4f,  85.0f },
        { "Bass", "Upright Bass Cushion",            true, -16.0f, 2.4f, 26.0f, 220.0f, 12.0f, 1.6f,  75.0f },
        { "Bass", "Metal Djent Clamp",               true, -22.0f, 4.2f, 10.0f, 105.0f,  6.0f, 3.2f,  90.0f },
        { "Bass", "Parallel Bass Grit",              true, -26.0f, 5.0f,  8.0f, 120.0f,  7.0f, 4.5f,  40.0f },
        { "Drums", "Parallel Bus Smash",             true, -22.0f, 4.2f, 30.0f,  95.0f,  5.0f, 3.8f,  55.0f },
        { "Drums", "SSL Style Bus Glue",             true, -17.0f, 3.0f, 30.0f, 100.0f,  6.0f, 2.0f,  80.0f },
        { "Drums", "Boom Bap Knock",                 true, -20.0f, 3.8f, 22.0f, 110.0f,  6.0f, 3.0f,  75.0f },
        { "Drums", "EDM Kit Punch",                  true, -19.0f, 3.5f, 25.0f,  90.0f,  5.0f, 2.6f,  75.0f },
        { "Drums", "Rock Room Crush",                true, -24.0f, 4.8f, 12.0f, 120.0f,  6.0f, 4.2f,  45.0f },
        { "Drums", "Vintage 70s Thump",              true, -18.0f, 2.6f, 24.0f, 170.0f, 10.0f, 2.0f,  75.0f },
        { "Drums", "Snappy Transient Lift",          true, -18.0f, 3.2f, 35.0f,  85.0f,  5.0f, 2.2f,  80.0f },
        { "Drums", "New York Parallel Pump",         true, -25.0f, 5.0f, 10.0f, 130.0f,  6.0f, 4.5f,  35.0f },
        { "Drums", "Overhead Smooth Glue",           true, -16.0f, 2.2f, 28.0f, 210.0f, 12.0f, 1.4f,  70.0f },
        { "Drums", "Jazz Kit Light Touch",           true, -14.0f, 1.6f, 32.0f, 250.0f, 14.0f, 0.9f,  60.0f },
        { "Arena Rock", "Arena Rock Glue 1", true, -15.5f, 2.1f, 36.0f, 145.0f, 9.0f, 1.8f, 75.0f },
        { "Arena Rock", "Arena Rock Glue 2", true, -16.1f, 2.2f, 34.7f, 139.4f, 8.6f, 1.9f, 77.2f },
        { "Arena Rock", "Arena Rock Glue 3", true, -16.6f, 2.3f, 33.3f, 133.9f, 8.1f, 2.1f, 79.4f },
        { "Arena Rock", "Arena Rock Glue 4", true, -17.2f, 2.4f, 32.0f, 128.3f, 7.7f, 2.2f, 81.7f },
        { "Arena Rock", "Arena Rock Glue 5", true, -17.7f, 2.5f, 30.7f, 122.8f, 7.2f, 2.3f, 83.9f },
        { "Arena Rock", "Arena Rock Glue 6", true, -18.3f, 2.7f, 29.3f, 117.2f, 6.8f, 2.5f, 86.1f },
        { "Arena Rock", "Arena Rock Glue 7", true, -18.8f, 2.8f, 28.0f, 111.7f, 6.3f, 2.6f, 88.3f },
        { "Arena Rock", "Arena Rock Glue 8", true, -19.4f, 2.9f, 26.7f, 106.1f, 5.9f, 2.7f, 90.6f },
        { "Arena Rock", "Arena Rock Glue 9", true, -19.9f, 3.0f, 25.3f, 100.6f, 5.4f, 2.9f, 92.8f },
        { "Arena Rock", "Arena Rock Glue 10", true, -20.5f, 3.1f, 24.0f, 95.0f, 5.0f, 3.0f, 95.0f },
        { "Rock", "Rock Glue 1", true, -14.0f, 2.0f, 28.0f, 165.0f, 10.0f, 1.4f, 70.0f },
        { "Rock", "Rock Glue 2", true, -14.6f, 2.1f, 26.7f, 159.4f, 9.6f, 1.5f, 72.2f },
        { "Rock", "Rock Glue 3", true, -15.1f, 2.2f, 25.3f, 153.9f, 9.1f, 1.7f, 74.4f },
        { "Rock", "Rock Glue 4", true, -15.7f, 2.3f, 24.0f, 148.3f, 8.7f, 1.8f, 76.7f },
        { "Rock", "Rock Glue 5", true, -16.2f, 2.4f, 22.7f, 142.8f, 8.2f, 1.9f, 78.9f },
        { "Rock", "Rock Glue 6", true, -16.8f, 2.6f, 21.3f, 137.2f, 7.8f, 2.1f, 81.1f },
        { "Rock", "Rock Glue 7", true, -17.3f, 2.7f, 20.0f, 131.7f, 7.3f, 2.2f, 83.3f },
        { "Rock", "Rock Glue 8", true, -17.9f, 2.8f, 18.7f, 126.1f, 6.9f, 2.3f, 85.6f },
        { "Rock", "Rock Glue 9", true, -18.4f, 2.9f, 17.3f, 120.6f, 6.4f, 2.5f, 87.8f },
        { "Rock", "Rock Glue 10", true, -19.0f, 3.0f, 16.0f, 115.0f, 6.0f, 2.6f, 90.0f },
        { "Alt Rock", "Alt Rock Glue 1", true, -15.0f, 2.3f, 24.0f, 140.0f, 8.5f, 1.6f, 72.0f },
        { "Alt Rock", "Alt Rock Glue 2", true, -15.6f, 2.4f, 22.7f, 134.4f, 8.1f, 1.7f, 74.2f },
        { "Alt Rock", "Alt Rock Glue 3", true, -16.1f, 2.5f, 21.3f, 128.9f, 7.6f, 1.9f, 76.4f },
        { "Alt Rock", "Alt Rock Glue 4", true, -16.7f, 2.6f, 20.0f, 123.3f, 7.2f, 2.0f, 78.7f },
        { "Alt Rock", "Alt Rock Glue 5", true, -17.2f, 2.7f, 18.7f, 117.8f, 6.7f, 2.1f, 80.9f },
        { "Alt Rock", "Alt Rock Glue 6", true, -17.8f, 2.9f, 17.3f, 112.2f, 6.3f, 2.3f, 83.1f },
        { "Alt Rock", "Alt Rock Glue 7", true, -18.3f, 3.0f, 16.0f, 106.7f, 5.8f, 2.4f, 85.3f },
        { "Alt Rock", "Alt Rock Glue 8", true, -18.9f, 3.1f, 14.7f, 101.1f, 5.4f, 2.5f, 87.6f },
        { "Alt Rock", "Alt Rock Glue 9", true, -19.4f, 3.2f, 13.3f, 95.6f, 4.9f, 2.7f, 89.8f },
        { "Alt Rock", "Alt Rock Glue 10", true, -20.0f, 3.3f, 12.0f, 90.0f, 4.5f, 2.8f, 92.0f },
        { "Modern Country", "Modern Country Glue 1", true, -12.0f, 1.5f, 31.0f, 190.0f, 12.0f, 0.9f, 62.0f },
        { "Modern Country", "Modern Country Glue 2", true, -12.6f, 1.6f, 29.7f, 184.4f, 11.6f, 1.0f, 64.2f },
        { "Modern Country", "Modern Country Glue 3", true, -13.1f, 1.7f, 28.3f, 178.9f, 11.1f, 1.2f, 66.4f },
        { "Modern Country", "Modern Country Glue 4", true, -13.7f, 1.8f, 27.0f, 173.3f, 10.7f, 1.3f, 68.7f },
        { "Modern Country", "Modern Country Glue 5", true, -14.2f, 1.9f, 25.7f, 167.8f, 10.2f, 1.4f, 70.9f },
        { "Modern Country", "Modern Country Glue 6", true, -14.8f, 2.1f, 24.3f, 162.2f, 9.8f, 1.6f, 73.1f },
        { "Modern Country", "Modern Country Glue 7", true, -15.3f, 2.2f, 23.0f, 156.7f, 9.3f, 1.7f, 75.3f },
        { "Modern Country", "Modern Country Glue 8", true, -15.9f, 2.3f, 21.7f, 151.1f, 8.9f, 1.8f, 77.6f },
        { "Modern Country", "Modern Country Glue 9", true, -16.4f, 2.4f, 20.3f, 145.6f, 8.4f, 2.0f, 79.8f },
        { "Modern Country", "Modern Country Glue 10", true, -17.0f, 2.5f, 19.0f, 140.0f, 8.0f, 2.1f, 82.0f },
        { "Indie Rock", "Indie Rock Glue 1", true, -12.5f, 1.6f, 34.0f, 205.0f, 13.0f, 1.0f, 60.0f },
        { "Indie Rock", "Indie Rock Glue 2", true, -13.1f, 1.7f, 32.7f, 199.4f, 12.6f, 1.1f, 62.2f },
        { "Indie Rock", "Indie Rock Glue 3", true, -13.6f, 1.8f, 31.3f, 193.9f, 12.1f, 1.3f, 64.4f },
        { "Indie Rock", "Indie Rock Glue 4", true, -14.2f, 1.9f, 30.0f, 188.3f, 11.7f, 1.4f, 66.7f },
        { "Indie Rock", "Indie Rock Glue 5", true, -14.7f, 2.0f, 28.7f, 182.8f, 11.2f, 1.5f, 68.9f },
        { "Indie Rock", "Indie Rock Glue 6", true, -15.3f, 2.2f, 27.3f, 177.2f, 10.8f, 1.7f, 71.1f },
        { "Indie Rock", "Indie Rock Glue 7", true, -15.8f, 2.3f, 26.0f, 171.7f, 10.3f, 1.8f, 73.3f },
        { "Indie Rock", "Indie Rock Glue 8", true, -16.4f, 2.4f, 24.7f, 166.1f, 9.9f, 1.9f, 75.6f },
        { "Indie Rock", "Indie Rock Glue 9", true, -16.9f, 2.5f, 23.3f, 160.6f, 9.4f, 2.1f, 77.8f },
        { "Indie Rock", "Indie Rock Glue 10", true, -17.5f, 2.6f, 22.0f, 155.0f, 9.0f, 2.2f, 80.0f },
        { "Grunge Rock", "Grunge Rock Glue 1", true, -16.5f, 2.8f, 20.0f, 130.0f, 7.5f, 2.2f, 78.0f },
        { "Grunge Rock", "Grunge Rock Glue 2", true, -17.1f, 2.9f, 18.7f, 124.4f, 7.1f, 2.3f, 80.2f },
        { "Grunge Rock", "Grunge Rock Glue 3", true, -17.6f, 3.0f, 17.3f, 118.9f, 6.6f, 2.5f, 82.4f },
        { "Grunge Rock", "Grunge Rock Glue 4", true, -18.2f, 3.1f, 16.0f, 113.3f, 6.2f, 2.6f, 84.7f },
        { "Grunge Rock", "Grunge Rock Glue 5", true, -18.7f, 3.2f, 14.7f, 107.8f, 5.7f, 2.7f, 86.9f },
        { "Grunge Rock", "Grunge Rock Glue 6", true, -19.3f, 3.4f, 13.3f, 102.2f, 5.3f, 2.9f, 89.1f },
        { "Grunge Rock", "Grunge Rock Glue 7", true, -19.8f, 3.5f, 12.0f, 96.7f, 4.8f, 3.0f, 91.3f },
        { "Grunge Rock", "Grunge Rock Glue 8", true, -20.4f, 3.6f, 10.7f, 91.1f, 4.4f, 3.1f, 93.6f },
        { "Grunge Rock", "Grunge Rock Glue 9", true, -20.9f, 3.7f, 9.3f, 85.6f, 3.9f, 3.3f, 95.8f },
        { "Grunge Rock", "Grunge Rock Glue 10", true, -21.5f, 3.8f, 8.0f, 80.0f, 3.5f, 3.4f, 98.0f },
    }};
    static const bool getCompPresetsSynced = []() { const auto& eqs = getEqPresets(); for (size_t i = 0; i < 120; ++i) { presets[i].category = eqs[i].category; presets[i].name = eqs[i].name; } return true; }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::SatModulePreset, 120>&
CaliberV2AudioProcessor::getSatPresets()
{
    static std::array<SatModulePreset, 120> presets {{
        { "Mastering", "Subtle Mastering Polish",    true, 0, 14.0f,  0.2f, 25.0f },
        { "Mastering", "Fender Tweed Warmth",        true, 1, 36.0f,  0.8f, 48.0f },
        { "Mastering", "Tape 15 IPS Silk",           true, 2, 32.0f, -0.4f, 55.0f },
        { "Mastering", "Console Iron Grit",          true, 3, 44.0f,  1.2f, 45.0f },
        { "Mastering", "High-End Air Exciter",       true, 1, 26.0f,  3.2f, 32.0f },
        { "Mastering", "Bypass / Clean Path",        false,0,  0.0f,  0.0f,  0.0f },
        { "Mastering", "Tape 30 IPS Clarity",        true, 2, 24.0f,  0.6f, 42.0f },
        { "Mastering", "Warm Tube Bus Glue",         true, 1, 28.0f, -0.2f, 38.0f },
        { "Mastering", "Modern Transformer Edge",    true, 3, 30.0f,  0.8f, 35.0f },
        { "Mastering", "Gentle Harmonic Lift",       true, 0, 20.0f,  0.5f, 30.0f },
        { "Vocals", "Tube Sheen & Silk",          true, 1, 26.0f,  1.6f, 36.0f },
        { "Vocals", "Tape Warmth Body",           true, 2, 28.0f,  0.2f, 44.0f },
        { "Vocals", "Airy Top-End Exciter",       true, 1, 22.0f,  3.2f, 30.0f },
        { "Vocals", "Rock Grit Edge",             true, 3, 44.0f,  1.2f, 46.0f },
        { "Vocals", "Rap Presence Push",          true, 3, 38.0f,  1.4f, 40.0f },
        { "Vocals", "Subtle Console Polish",      true, 0, 16.0f,  0.4f, 28.0f },
        { "Vocals", "Warm Radio Saturation",      true, 2, 42.0f, -0.8f, 52.0f },
        { "Vocals", "R&B Gloss Harmonic",         true, 1, 24.0f,  2.2f, 34.0f },
        { "Vocals", "Intimate Vintage Tape",      true, 2, 32.0f, -0.4f, 48.0f },
        { "Vocals", "Clean Vocal Transparency",   true, 0, 12.0f,  0.2f, 20.0f },
        { "Guitar", "Tweed Edge & Body",             true, 1, 42.0f,  1.1f, 52.0f },
        { "Guitar", "Warm Tape Rhythm",              true, 2, 34.0f, -0.3f, 48.0f },
        { "Guitar", "Iron Amp Bite",                 true, 3, 48.0f,  1.4f, 46.0f },
        { "Guitar", "Clean Tube Sparkle",            true, 1, 22.0f,  2.2f, 35.0f },
        { "Guitar", "Acoustic Tape Sheen",           true, 2, 20.0f,  1.0f, 32.0f },
        { "Guitar", "Lead Sustain Drive",            true, 1, 52.0f,  1.0f, 55.0f },
        { "Guitar", "Subtle Console Warmth",         true, 0, 18.0f,  0.4f, 30.0f },
        { "Guitar", "Blues Crunch Harmonics",        true, 3, 50.0f,  0.6f, 50.0f },
        { "Guitar", "Airy Acoustic Exciter",         true, 1, 24.0f,  3.0f, 30.0f },
        { "Guitar", "Dark Vintage Tape",             true, 2, 40.0f, -1.2f, 55.0f },
        { "Keys", "Piano Tape Harmonic Bloom",       true, 2, 22.0f,  0.4f, 34.0f },
        { "Keys", "Rhodes Tube Warmth",              true, 1, 30.0f,  0.2f, 42.0f },
        { "Keys", "Wurlitzer Bark Drive",            true, 3, 38.0f,  0.9f, 46.0f },
        { "Keys", "Clavinet Grit & Snap",            true, 3, 42.0f,  1.4f, 40.0f },
        { "Keys", "Hammond B3 Tube Roar",            true, 1, 46.0f,  0.8f, 52.0f },
        { "Keys", "Analog Synth Tape Glue",          true, 2, 36.0f, -0.4f, 50.0f },
        { "Keys", "Subtle Digital Polish",           true, 0, 16.0f,  0.6f, 28.0f },
        { "Keys", "Bright Synth Air Exciter",        true, 1, 28.0f,  2.8f, 34.0f },
        { "Keys", "Lo-Fi Piano Tape Wobble",         true, 2, 48.0f, -1.4f, 58.0f },
        { "Keys", "Clean Grand Transparency",        true, 0, 12.0f,  0.2f, 20.0f },
        { "Bass", "Harmonics for Small Speakers",    true, 1, 46.0f, -0.6f, 48.0f },
        { "Bass", "Tube DI Warmth",                  true, 1, 34.0f,  0.0f, 44.0f },
        { "Bass", "Tape Fat Low End",                true, 2, 40.0f, -0.8f, 55.0f },
        { "Bass", "Iron Pick Growl",                 true, 3, 52.0f,  1.0f, 46.0f },
        { "Bass", "808 Harmonic Buzz",               true, 1, 50.0f,  0.4f, 42.0f },
        { "Bass", "Motown Tape Saturation",          true, 2, 38.0f, -1.0f, 52.0f },
        { "Bass", "Subtle Console Thickener",        true, 0, 22.0f, -0.2f, 34.0f },
        { "Bass", "Rock Bass Grit",                  true, 3, 58.0f,  0.8f, 50.0f },
        { "Bass", "Clean Sub Polish",                true, 0, 14.0f, -0.4f, 24.0f },
        { "Bass", "Heavy Fuzz Edge",                 true, 3, 68.0f,  1.2f, 54.0f },
        { "Drums", "Iron Console Crunch",            true, 3, 48.0f,  0.9f, 42.0f },
        { "Drums", "Tape 15 IPS Glue",               true, 2, 36.0f, -0.4f, 52.0f },
        { "Drums", "Tube Parallel Fatness",          true, 1, 44.0f,  0.2f, 45.0f },
        { "Drums", "Subtle Kit Polish",              true, 0, 18.0f,  0.4f, 28.0f },
        { "Drums", "Cymbal Air Exciter",             true, 1, 24.0f,  3.2f, 30.0f },
        { "Drums", "Lo-Fi Vinyl Crunch",             true, 2, 54.0f, -1.2f, 58.0f },
        { "Drums", "Aggressive Bus Drive",           true, 3, 56.0f,  1.2f, 44.0f },
        { "Drums", "Warm Analog Shells",             true, 2, 30.0f, -0.6f, 46.0f },
        { "Drums", "Rock Drum Grit",                 true, 3, 46.0f,  0.6f, 40.0f },
        { "Drums", "Clean Transient Sheen",          true, 0, 16.0f,  0.8f, 24.0f },
        { "Arena Rock", "Arena Rock Drive 1", true, 0, 18.0f, 0.1f, 26.0f },
        { "Arena Rock", "Arena Rock Drive 2", true, 3, 20.2f, 0.2f, 28.7f },
        { "Arena Rock", "Arena Rock Drive 3", true, 0, 22.4f, 0.3f, 31.3f },
        { "Arena Rock", "Arena Rock Drive 4", true, 3, 24.7f, 0.4f, 34.0f },
        { "Arena Rock", "Arena Rock Drive 5", true, 0, 26.9f, 0.5f, 36.7f },
        { "Arena Rock", "Arena Rock Drive 6", true, 3, 29.1f, 0.7f, 39.3f },
        { "Arena Rock", "Arena Rock Drive 7", true, 0, 31.3f, 0.8f, 42.0f },
        { "Arena Rock", "Arena Rock Drive 8", true, 3, 33.6f, 0.9f, 44.7f },
        { "Arena Rock", "Arena Rock Drive 9", true, 0, 35.8f, 1.0f, 47.3f },
        { "Arena Rock", "Arena Rock Drive 10", true, 3, 38.0f, 1.1f, 50.0f },
        { "Rock", "Rock Drive 1", true, 3, 14.0f, -0.1f, 22.0f },
        { "Rock", "Rock Drive 2", true, 2, 16.2f, 0.0f, 24.7f },
        { "Rock", "Rock Drive 3", true, 3, 18.4f, 0.1f, 27.3f },
        { "Rock", "Rock Drive 4", true, 2, 20.7f, 0.2f, 30.0f },
        { "Rock", "Rock Drive 5", true, 3, 22.9f, 0.3f, 32.7f },
        { "Rock", "Rock Drive 6", true, 2, 25.1f, 0.5f, 35.3f },
        { "Rock", "Rock Drive 7", true, 3, 27.3f, 0.6f, 38.0f },
        { "Rock", "Rock Drive 8", true, 2, 29.6f, 0.7f, 40.7f },
        { "Rock", "Rock Drive 9", true, 3, 31.8f, 0.8f, 43.3f },
        { "Rock", "Rock Drive 10", true, 2, 34.0f, 0.9f, 46.0f },
        { "Alt Rock", "Alt Rock Drive 1", true, 2, 20.0f, 0.0f, 24.0f },
        { "Alt Rock", "Alt Rock Drive 2", true, 1, 22.2f, 0.1f, 26.7f },
        { "Alt Rock", "Alt Rock Drive 3", true, 2, 24.4f, 0.2f, 29.3f },
        { "Alt Rock", "Alt Rock Drive 4", true, 1, 26.7f, 0.3f, 32.0f },
        { "Alt Rock", "Alt Rock Drive 5", true, 2, 28.9f, 0.4f, 34.7f },
        { "Alt Rock", "Alt Rock Drive 6", true, 1, 31.1f, 0.6f, 37.3f },
        { "Alt Rock", "Alt Rock Drive 7", true, 2, 33.3f, 0.7f, 40.0f },
        { "Alt Rock", "Alt Rock Drive 8", true, 1, 35.6f, 0.8f, 42.7f },
        { "Alt Rock", "Alt Rock Drive 9", true, 2, 37.8f, 0.9f, 45.3f },
        { "Alt Rock", "Alt Rock Drive 10", true, 1, 40.0f, 1.0f, 48.0f },
        { "Modern Country", "Modern Country Drive 1", true, 1, 8.0f, 0.3f, 16.0f },
        { "Modern Country", "Modern Country Drive 2", true, 0, 10.2f, 0.4f, 18.7f },
        { "Modern Country", "Modern Country Drive 3", true, 1, 12.4f, 0.5f, 21.3f },
        { "Modern Country", "Modern Country Drive 4", true, 0, 14.7f, 0.6f, 24.0f },
        { "Modern Country", "Modern Country Drive 5", true, 1, 16.9f, 0.7f, 26.7f },
        { "Modern Country", "Modern Country Drive 6", true, 0, 19.1f, 0.9f, 29.3f },
        { "Modern Country", "Modern Country Drive 7", true, 1, 21.3f, 1.0f, 32.0f },
        { "Modern Country", "Modern Country Drive 8", true, 0, 23.6f, 1.1f, 34.7f },
        { "Modern Country", "Modern Country Drive 9", true, 1, 25.8f, 1.2f, 37.3f },
        { "Modern Country", "Modern Country Drive 10", true, 0, 28.0f, 1.3f, 40.0f },
        { "Indie Rock", "Indie Rock Drive 1", true, 3, 12.0f, -0.3f, 20.0f },
        { "Indie Rock", "Indie Rock Drive 2", true, 2, 14.2f, -0.2f, 22.7f },
        { "Indie Rock", "Indie Rock Drive 3", true, 3, 16.4f, -0.1f, 25.3f },
        { "Indie Rock", "Indie Rock Drive 4", true, 2, 18.7f, 0.0f, 28.0f },
        { "Indie Rock", "Indie Rock Drive 5", true, 3, 20.9f, 0.1f, 30.7f },
        { "Indie Rock", "Indie Rock Drive 6", true, 2, 23.1f, 0.3f, 33.3f },
        { "Indie Rock", "Indie Rock Drive 7", true, 3, 25.3f, 0.4f, 36.0f },
        { "Indie Rock", "Indie Rock Drive 8", true, 2, 27.6f, 0.5f, 38.7f },
        { "Indie Rock", "Indie Rock Drive 9", true, 3, 29.8f, 0.6f, 41.3f },
        { "Indie Rock", "Indie Rock Drive 10", true, 2, 32.0f, 0.7f, 44.0f },
        { "Grunge Rock", "Grunge Rock Drive 1", true, 2, 26.0f, -0.4f, 30.0f },
        { "Grunge Rock", "Grunge Rock Drive 2", true, 1, 28.2f, -0.3f, 32.7f },
        { "Grunge Rock", "Grunge Rock Drive 3", true, 2, 30.4f, -0.2f, 35.3f },
        { "Grunge Rock", "Grunge Rock Drive 4", true, 1, 32.7f, -0.1f, 38.0f },
        { "Grunge Rock", "Grunge Rock Drive 5", true, 2, 34.9f, 0.0f, 40.7f },
        { "Grunge Rock", "Grunge Rock Drive 6", true, 1, 37.1f, 0.2f, 43.3f },
        { "Grunge Rock", "Grunge Rock Drive 7", true, 2, 39.3f, 0.3f, 46.0f },
        { "Grunge Rock", "Grunge Rock Drive 8", true, 1, 41.6f, 0.4f, 48.7f },
        { "Grunge Rock", "Grunge Rock Drive 9", true, 2, 43.8f, 0.5f, 51.3f },
        { "Grunge Rock", "Grunge Rock Drive 10", true, 1, 46.0f, 0.6f, 54.0f },
    }};
    static const bool getSatPresetsSynced = []() { const auto& eqs = getEqPresets(); for (size_t i = 0; i < 120; ++i) { presets[i].category = eqs[i].category; presets[i].name = eqs[i].name; } return true; }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::ImgModulePreset, 120>&
CaliberV2AudioProcessor::getImgPresets()
{
    static std::array<ImgModulePreset, 120> presets {{
        { "Mastering", "Balanced Mastering Width",   true, 108.0f, true,  110.0f,  0.5f },
        { "Mastering", "Wide Acoustic Stage",        true, 122.0f, true,   95.0f,  1.4f },
        { "Mastering", "Club Mono Bass (<145 Hz)",   true, 118.0f, true,  145.0f,  0.9f },
        { "Mastering", "Focused Center Punch",       true,  92.0f, true,  130.0f, -0.4f },
        { "Mastering", "Extra Wide Side Air",        true, 135.0f, true,  120.0f,  2.2f },
        { "Mastering", "Unity Stereo Init",          false,100.0f, false, 100.0f,  0.0f },
        { "Mastering", "Sub-Tight Vinyl Safe",       true, 104.0f, true,  180.0f,  0.3f },
        { "Mastering", "Cinematic Wide Horizon",     true, 130.0f, true,  105.0f,  1.8f },
        { "Mastering", "Modern Pop Radio Width",     true, 116.0f, true,  125.0f,  1.0f },
        { "Mastering", "Intimate Narrow Focus",      true,  85.0f, true,  140.0f, -0.6f },
        { "Vocals", "Center Focus + Air Halo",    true,  94.0f, true,  160.0f,  1.0f },
        { "Vocals", "Dead-Center Lead Mono",      true,   0.0f, true,  200.0f, -1.2f },
        { "Vocals", "Intimate Tight Focus",       true,  76.0f, true,  160.0f, -0.4f },
        { "Vocals", "Wide Double-Track Spread",   true, 128.0f, true,  150.0f,  1.4f },
        { "Vocals", "Backing Vocal Halo",         true, 134.0f, true,  180.0f,  1.8f },
        { "Vocals", "Choir Wide Stage",           true, 138.0f, true,  140.0f,  2.0f },
        { "Vocals", "Pop Lead Sheen Width",       true, 106.0f, true,  150.0f,  0.8f },
        { "Vocals", "Podcast Clean Mono",         true,   0.0f, true,  220.0f, -1.5f },
        { "Vocals", "Rock Vocal Focused Mid",     true,  84.0f, true,  170.0f, -0.2f },
        { "Vocals", "Unity Vocal Stereo",         false,100.0f, false, 100.0f,  0.0f },
        { "Guitar", "Wide Double-Track Spread",      true, 124.0f, true,  125.0f,  1.2f },
        { "Guitar", "Lead Center Focus",             true,  80.0f, true,  150.0f, -0.5f },
        { "Guitar", "Acoustic Stereo Bloom",         true, 118.0f, true,  115.0f,  1.0f },
        { "Guitar", "Wall of Rhythm Guitars",        true, 136.0f, true,  140.0f,  1.8f },
        { "Guitar", "Clean Fender Shimmer",          true, 114.0f, true,  120.0f,  0.8f },
        { "Guitar", "Mono Rhythm Pocket",            true,  60.0f, true,  160.0f, -0.8f },
        { "Guitar", "Fingerstyle Room Width",        true, 112.0f, true,  110.0f,  0.6f },
        { "Guitar", "Jazz Archtop Natural",          true,  96.0f, true,  130.0f,  0.0f },
        { "Guitar", "Wide Ambient Swell",            true, 140.0f, true,  100.0f,  2.0f },
        { "Guitar", "Tight Riff Focus",              true,  90.0f, true,  150.0f, -0.2f },
        { "Keys", "Concert Hall Piano Width",        true, 122.0f, true,  100.0f,  0.9f },
        { "Keys", "Intimate Upright Center",         true,  92.0f, true,  120.0f, -0.2f },
        { "Keys", "Rhodes Stereo Tremolo",           true, 120.0f, true,  115.0f,  1.0f },
        { "Keys", "Wurlitzer Focused Mid",           true,  88.0f, true,  130.0f, -0.4f },
        { "Keys", "Hammond Leslie Spread",           true, 128.0f, true,  110.0f,  1.2f },
        { "Keys", "Lush Analog Pad Halo",            true, 138.0f, true,  105.0f,  2.0f },
        { "Keys", "EDM Pluck Width",                 true, 124.0f, true,  140.0f,  1.4f },
        { "Keys", "Mono Lead Synth Anchor",          true,  70.0f, true,  160.0f, -0.6f },
        { "Keys", "Sub Synth Dead Mono",             true,  15.0f, true,  220.0f, -1.6f },
        { "Keys", "Balanced Studio Keys",            true, 108.0f, true,  115.0f,  0.4f },
        { "Bass", "Dead-Center Mono Anchor",         true,  20.0f, true,  220.0f, -1.5f },
        { "Bass", "Pure Sub Mono (<250 Hz)",         true,   0.0f, true,  250.0f, -2.0f },
        { "Bass", "Club 808 Tight Center",           true,  10.0f, true,  240.0f, -1.8f },
        { "Bass", "Fingerstyle Solid Mono",          true,  25.0f, true,  200.0f, -1.2f },
        { "Bass", "Stereo Chorus Bass Top",          true, 110.0f, true,  240.0f,  0.4f },
        { "Bass", "Synth Bass Wide Upper",           true, 116.0f, true,  220.0f,  0.8f },
        { "Bass", "Upright Natural Center",          true,  60.0f, true,  180.0f, -0.6f },
        { "Bass", "Rock Bass Locked Low",            true,  30.0f, true,  210.0f, -1.0f },
        { "Bass", "Djent Wide Grit Top",             true, 106.0f, true,  230.0f,  0.2f },
        { "Bass", "Unity Bypass Bass",               false,100.0f, false, 100.0f,  0.0f },
        { "Drums", "Mono Kick + Wide Overheads",     true, 116.0f, true,  135.0f,  1.1f },
        { "Drums", "Tight Centered Groove",          true,  90.0f, true,  150.0f, -0.3f },
        { "Drums", "Big Arena Room Spread",          true, 130.0f, true,  125.0f,  1.8f },
        { "Drums", "Club Kit Mono Low",              true, 112.0f, true,  160.0f,  0.8f },
        { "Drums", "Vintage Mono-ish Kit",           true,  72.0f, true,  150.0f, -0.8f },
        { "Drums", "Wide Cymbal Air",                true, 126.0f, true,  140.0f,  1.6f },
        { "Drums", "Pop Drum Bus Polish",            true, 110.0f, true,  130.0f,  0.6f },
        { "Drums", "Jazz Natural Kit Stage",         true, 106.0f, true,  110.0f,  0.4f },
        { "Drums", "Metal Kit Wide Toms",            true, 124.0f, true,  145.0f,  1.2f },
        { "Drums", "Unity Stereo Kit",               false,100.0f, false, 100.0f,  0.0f },
        { "Arena Rock", "Arena Rock Width 1", true, 112.0f, true, 85.0f, 0.5f },
        { "Arena Rock", "Arena Rock Width 2", true, 114.2f, true, 88.3f, 0.6f },
        { "Arena Rock", "Arena Rock Width 3", true, 116.4f, true, 91.7f, 0.7f },
        { "Arena Rock", "Arena Rock Width 4", true, 118.7f, true, 95.0f, 0.8f },
        { "Arena Rock", "Arena Rock Width 5", true, 120.9f, true, 98.3f, 0.9f },
        { "Arena Rock", "Arena Rock Width 6", true, 123.1f, true, 101.7f, 1.1f },
        { "Arena Rock", "Arena Rock Width 7", true, 125.3f, true, 105.0f, 1.2f },
        { "Arena Rock", "Arena Rock Width 8", true, 127.6f, true, 108.3f, 1.3f },
        { "Arena Rock", "Arena Rock Width 9", true, 129.8f, true, 111.7f, 1.4f },
        { "Arena Rock", "Arena Rock Width 10", true, 132.0f, true, 115.0f, 1.5f },
        { "Rock", "Rock Width 1", true, 102.0f, true, 90.0f, 0.2f },
        { "Rock", "Rock Width 2", true, 104.2f, true, 93.3f, 0.3f },
        { "Rock", "Rock Width 3", true, 106.4f, true, 96.7f, 0.4f },
        { "Rock", "Rock Width 4", true, 108.7f, true, 100.0f, 0.5f },
        { "Rock", "Rock Width 5", true, 110.9f, true, 103.3f, 0.6f },
        { "Rock", "Rock Width 6", true, 113.1f, true, 106.7f, 0.8f },
        { "Rock", "Rock Width 7", true, 115.3f, true, 110.0f, 0.9f },
        { "Rock", "Rock Width 8", true, 117.6f, true, 113.3f, 1.0f },
        { "Rock", "Rock Width 9", true, 119.8f, true, 116.7f, 1.1f },
        { "Rock", "Rock Width 10", true, 122.0f, true, 120.0f, 1.2f },
        { "Alt Rock", "Alt Rock Width 1", true, 104.0f, true, 95.0f, 0.3f },
        { "Alt Rock", "Alt Rock Width 2", true, 106.2f, true, 98.3f, 0.4f },
        { "Alt Rock", "Alt Rock Width 3", true, 108.4f, true, 101.7f, 0.5f },
        { "Alt Rock", "Alt Rock Width 4", true, 110.7f, true, 105.0f, 0.6f },
        { "Alt Rock", "Alt Rock Width 5", true, 112.9f, true, 108.3f, 0.7f },
        { "Alt Rock", "Alt Rock Width 6", true, 115.1f, true, 111.7f, 0.9f },
        { "Alt Rock", "Alt Rock Width 7", true, 117.3f, true, 115.0f, 1.0f },
        { "Alt Rock", "Alt Rock Width 8", true, 119.6f, true, 118.3f, 1.1f },
        { "Alt Rock", "Alt Rock Width 9", true, 121.8f, true, 121.7f, 1.2f },
        { "Alt Rock", "Alt Rock Width 10", true, 124.0f, true, 125.0f, 1.3f },
        { "Modern Country", "Modern Country Width 1", true, 106.0f, true, 80.0f, 0.7f },
        { "Modern Country", "Modern Country Width 2", true, 108.2f, true, 83.3f, 0.8f },
        { "Modern Country", "Modern Country Width 3", true, 110.4f, true, 86.7f, 0.9f },
        { "Modern Country", "Modern Country Width 4", true, 112.7f, true, 90.0f, 1.0f },
        { "Modern Country", "Modern Country Width 5", true, 114.9f, true, 93.3f, 1.1f },
        { "Modern Country", "Modern Country Width 6", true, 117.1f, true, 96.7f, 1.3f },
        { "Modern Country", "Modern Country Width 7", true, 119.3f, true, 100.0f, 1.4f },
        { "Modern Country", "Modern Country Width 8", true, 121.6f, true, 103.3f, 1.5f },
        { "Modern Country", "Modern Country Width 9", true, 123.8f, true, 106.7f, 1.6f },
        { "Modern Country", "Modern Country Width 10", true, 126.0f, true, 110.0f, 1.7f },
        { "Indie Rock", "Indie Rock Width 1", true, 100.0f, true, 75.0f, 0.1f },
        { "Indie Rock", "Indie Rock Width 2", true, 102.2f, true, 78.3f, 0.2f },
        { "Indie Rock", "Indie Rock Width 3", true, 104.4f, true, 81.7f, 0.3f },
        { "Indie Rock", "Indie Rock Width 4", true, 106.7f, true, 85.0f, 0.4f },
        { "Indie Rock", "Indie Rock Width 5", true, 108.9f, true, 88.3f, 0.5f },
        { "Indie Rock", "Indie Rock Width 6", true, 111.1f, true, 91.7f, 0.7f },
        { "Indie Rock", "Indie Rock Width 7", true, 113.3f, true, 95.0f, 0.8f },
        { "Indie Rock", "Indie Rock Width 8", true, 115.6f, true, 98.3f, 0.9f },
        { "Indie Rock", "Indie Rock Width 9", true, 117.8f, true, 101.7f, 1.0f },
        { "Indie Rock", "Indie Rock Width 10", true, 120.0f, true, 105.0f, 1.1f },
        { "Grunge Rock", "Grunge Rock Width 1", true, 96.0f, true, 100.0f, -0.2f },
        { "Grunge Rock", "Grunge Rock Width 2", true, 98.2f, true, 103.3f, -0.1f },
        { "Grunge Rock", "Grunge Rock Width 3", true, 100.4f, true, 106.7f, 0.0f },
        { "Grunge Rock", "Grunge Rock Width 4", true, 102.7f, true, 110.0f, 0.1f },
        { "Grunge Rock", "Grunge Rock Width 5", true, 104.9f, true, 113.3f, 0.2f },
        { "Grunge Rock", "Grunge Rock Width 6", true, 107.1f, true, 116.7f, 0.4f },
        { "Grunge Rock", "Grunge Rock Width 7", true, 109.3f, true, 120.0f, 0.5f },
        { "Grunge Rock", "Grunge Rock Width 8", true, 111.6f, true, 123.3f, 0.6f },
        { "Grunge Rock", "Grunge Rock Width 9", true, 113.8f, true, 126.7f, 0.7f },
        { "Grunge Rock", "Grunge Rock Width 10", true, 116.0f, true, 130.0f, 0.8f },
    }};
    static const bool getImgPresetsSynced = []() { const auto& eqs = getEqPresets(); for (size_t i = 0; i < 120; ++i) { presets[i].category = eqs[i].category; presets[i].name = eqs[i].name; } return true; }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::LimModulePreset, 120>&
CaliberV2AudioProcessor::getLimPresets()
{
    static std::array<LimModulePreset, 120> presets {{
        { "Mastering", "Streaming Safe (-1.0 dBTP)", true, 4.0f, -1.0f,  90.0f },
        { "Mastering", "Apple Digital Master (-1.0)",true, 2.5f, -1.0f, 125.0f },
        { "Mastering", "CD Commercial Loud (-0.3)",  true, 7.0f, -0.3f,  65.0f },
        { "Mastering", "Club Maximum Push (-0.5)",   true, 9.5f, -0.5f,  45.0f },
        { "Mastering", "Broadcast EBU Safe (-1.0)",  true, 1.0f, -1.0f, 180.0f },
        { "Mastering", "Unity Ceiling Protection",   true, 0.0f, -1.0f,  80.0f },
        { "Mastering", "Gentle Dynamic Master",      true, 2.0f, -1.0f, 140.0f },
        { "Mastering", "Loud Pop Reference (-0.4)",  true, 6.5f, -0.4f,  60.0f },
        { "Mastering", "Vinyl Pre-Master Safe",      true, 1.5f, -1.5f, 160.0f },
        { "Mastering", "YouTube / Web (-1.0 dBTP)",  true, 3.5f, -1.0f, 100.0f },
        { "Vocals", "Smooth Peak Catcher",        true, 2.8f, -1.0f, 110.0f },
        { "Vocals", "Pop Lead In-Your-Face",      true, 4.5f, -0.6f,  75.0f },
        { "Vocals", "Intimate Safety Ceiling",    true, 1.8f, -1.0f, 150.0f },
        { "Vocals", "Modern Rap Loud Lock",       true, 5.2f, -0.5f,  60.0f },
        { "Vocals", "Rock Vocal Aggressive Cap",  true, 4.8f, -0.6f,  65.0f },
        { "Vocals", "Broadcast Compliance (-1.0)",true, 3.0f, -1.0f, 120.0f },
        { "Vocals", "R&B Silky Dynamic Limit",    true, 2.4f, -1.0f, 130.0f },
        { "Vocals", "Backing Vocal Tuck Limit",   true, 3.6f, -0.8f,  95.0f },
        { "Vocals", "Sibilant Spike Tamer",       true, 3.2f, -0.9f,  85.0f },
        { "Vocals", "Unity Vocal Protection",     true, 0.0f, -1.0f,  80.0f },
        { "Guitar", "Pick Transient Tamer",          true, 3.2f, -0.8f,  85.0f },
        { "Guitar", "Acoustic Strum Ceiling",        true, 2.6f, -1.0f, 110.0f },
        { "Guitar", "Electric Rhythm Control",       true, 3.8f, -0.7f,  75.0f },
        { "Guitar", "Lead Solo Level Lock",          true, 4.2f, -0.6f,  90.0f },
        { "Guitar", "Clean Spike Catcher",           true, 2.4f, -1.0f,  95.0f },
        { "Guitar", "Heavy Chug Tightener",          true, 5.0f, -0.5f,  55.0f },
        { "Guitar", "Fingerstyle Gentle Limit",      true, 1.8f, -1.0f, 130.0f },
        { "Guitar", "Jazz Soft Safety",              true, 1.2f, -1.2f, 150.0f },
        { "Guitar", "Funk Slap Transient Cap",       true, 4.0f, -0.8f,  65.0f },
        { "Guitar", "Unity Guitar Safety",           true, 0.0f, -1.0f,  80.0f },
        { "Keys", "Piano Gentle Safety Ceiling",     true, 1.6f, -1.0f, 160.0f },
        { "Keys", "Pop Piano Forward Limit",         true, 3.6f, -0.8f,  95.0f },
        { "Keys", "Rhodes Bark Catcher",             true, 2.8f, -1.0f, 115.0f },
        { "Keys", "Wurlitzer Peak Tamer",            true, 3.2f, -0.8f,  90.0f },
        { "Keys", "Clavinet Snap Limiter",           true, 4.0f, -0.7f,  70.0f },
        { "Keys", "Hammond B3 Level Hold",           true, 3.0f, -0.9f, 120.0f },
        { "Keys", "Synth Pad Smooth Cap",            true, 1.8f, -1.0f, 150.0f },
        { "Keys", "EDM Pluck Peak Control",          true, 4.5f, -0.5f,  55.0f },
        { "Keys", "Lead Synth Loud Push",            true, 4.8f, -0.6f,  70.0f },
        { "Keys", "Sub Synth Steady Floor",          true, 4.0f, -0.8f, 110.0f },
        { "Bass", "Consistent Sub Level",            true, 4.2f, -0.8f, 120.0f },
        { "Bass", "808 Peak Maximizer",              true, 6.0f, -0.5f,  85.0f },
        { "Bass", "Fingerstyle Smooth Cap",          true, 2.8f, -1.0f, 130.0f },
        { "Bass", "Pick Attack Control",             true, 3.8f, -0.8f,  90.0f },
        { "Bass", "Slap Bass Spike Tamer",           true, 4.6f, -0.6f,  65.0f },
        { "Bass", "Synth Bass Dense Push",           true, 5.2f, -0.5f,  80.0f },
        { "Bass", "Upright Safe Ceiling",            true, 2.0f, -1.0f, 150.0f },
        { "Bass", "Metal Bass Solid Lock",           true, 5.0f, -0.6f,  75.0f },
        { "Bass", "Motown Warm Leveler",             true, 3.0f, -1.0f, 140.0f },
        { "Bass", "Unity Bass Protection",           true, 0.0f, -1.0f,  90.0f },
        { "Drums", "Punchy Transient Clip",          true, 5.5f, -0.5f,  45.0f },
        { "Drums", "Pop Drum Bus Loud",              true, 4.8f, -0.6f,  60.0f },
        { "Drums", "Boom Bap Knock Cap",             true, 5.0f, -0.5f,  55.0f },
        { "Drums", "EDM Club Kick Push",             true, 7.0f, -0.4f,  40.0f },
        { "Drums", "Rock Kit Aggressive Cap",        true, 5.8f, -0.5f,  50.0f },
        { "Drums", "Snare Spike Softener",           true, 3.6f, -0.8f,  70.0f },
        { "Drums", "Vintage Dry Safe Limit",         true, 2.4f, -1.0f, 110.0f },
        { "Drums", "Metal Double Kick Lock",         true, 6.2f, -0.4f,  42.0f },
        { "Drums", "Jazz Room Light Catch",          true, 1.5f, -1.2f, 140.0f },
        { "Drums", "Unity Drum Safety",              true, 0.0f, -1.0f,  80.0f },
        { "Arena Rock", "Arena Rock Limiter 1", true, 3.4f, -1.0f, 95.0f },
        { "Arena Rock", "Arena Rock Limiter 2", true, 3.7f, -1.0f, 90.6f },
        { "Arena Rock", "Arena Rock Limiter 3", true, 4.0f, -0.9f, 86.1f },
        { "Arena Rock", "Arena Rock Limiter 4", true, 4.3f, -0.9f, 81.7f },
        { "Arena Rock", "Arena Rock Limiter 5", true, 4.6f, -0.8f, 77.2f },
        { "Arena Rock", "Arena Rock Limiter 6", true, 5.0f, -0.8f, 72.8f },
        { "Arena Rock", "Arena Rock Limiter 7", true, 5.3f, -0.7f, 68.3f },
        { "Arena Rock", "Arena Rock Limiter 8", true, 5.6f, -0.7f, 63.9f },
        { "Arena Rock", "Arena Rock Limiter 9", true, 5.9f, -0.6f, 59.4f },
        { "Arena Rock", "Arena Rock Limiter 10", true, 6.2f, -0.6f, 55.0f },
        { "Rock", "Rock Limiter 1", true, 2.8f, -1.0f, 105.0f },
        { "Rock", "Rock Limiter 2", true, 3.1f, -1.0f, 100.6f },
        { "Rock", "Rock Limiter 3", true, 3.4f, -0.9f, 96.1f },
        { "Rock", "Rock Limiter 4", true, 3.7f, -0.9f, 91.7f },
        { "Rock", "Rock Limiter 5", true, 4.0f, -0.8f, 87.2f },
        { "Rock", "Rock Limiter 6", true, 4.4f, -0.8f, 82.8f },
        { "Rock", "Rock Limiter 7", true, 4.7f, -0.7f, 78.3f },
        { "Rock", "Rock Limiter 8", true, 5.0f, -0.7f, 73.9f },
        { "Rock", "Rock Limiter 9", true, 5.3f, -0.6f, 69.4f },
        { "Rock", "Rock Limiter 10", true, 5.6f, -0.6f, 65.0f },
        { "Alt Rock", "Alt Rock Limiter 1", true, 3.1f, -1.0f, 100.0f },
        { "Alt Rock", "Alt Rock Limiter 2", true, 3.4f, -1.0f, 95.6f },
        { "Alt Rock", "Alt Rock Limiter 3", true, 3.7f, -0.9f, 91.1f },
        { "Alt Rock", "Alt Rock Limiter 4", true, 4.0f, -0.9f, 86.7f },
        { "Alt Rock", "Alt Rock Limiter 5", true, 4.3f, -0.8f, 82.2f },
        { "Alt Rock", "Alt Rock Limiter 6", true, 4.7f, -0.8f, 77.8f },
        { "Alt Rock", "Alt Rock Limiter 7", true, 5.0f, -0.7f, 73.3f },
        { "Alt Rock", "Alt Rock Limiter 8", true, 5.3f, -0.7f, 68.9f },
        { "Alt Rock", "Alt Rock Limiter 9", true, 5.6f, -0.6f, 64.4f },
        { "Alt Rock", "Alt Rock Limiter 10", true, 5.9f, -0.6f, 60.0f },
        { "Modern Country", "Modern Country Limiter 1", true, 2.2f, -1.2f, 115.0f },
        { "Modern Country", "Modern Country Limiter 2", true, 2.5f, -1.2f, 110.6f },
        { "Modern Country", "Modern Country Limiter 3", true, 2.8f, -1.1f, 106.1f },
        { "Modern Country", "Modern Country Limiter 4", true, 3.1f, -1.1f, 101.7f },
        { "Modern Country", "Modern Country Limiter 5", true, 3.4f, -1.0f, 97.2f },
        { "Modern Country", "Modern Country Limiter 6", true, 3.8f, -1.0f, 92.8f },
        { "Modern Country", "Modern Country Limiter 7", true, 4.1f, -0.9f, 88.3f },
        { "Modern Country", "Modern Country Limiter 8", true, 4.4f, -0.9f, 83.9f },
        { "Modern Country", "Modern Country Limiter 9", true, 4.7f, -0.8f, 79.4f },
        { "Modern Country", "Modern Country Limiter 10", true, 5.0f, -0.8f, 75.0f },
        { "Indie Rock", "Indie Rock Limiter 1", true, 1.8f, -1.2f, 130.0f },
        { "Indie Rock", "Indie Rock Limiter 2", true, 2.1f, -1.2f, 125.6f },
        { "Indie Rock", "Indie Rock Limiter 3", true, 2.4f, -1.1f, 121.1f },
        { "Indie Rock", "Indie Rock Limiter 4", true, 2.7f, -1.1f, 116.7f },
        { "Indie Rock", "Indie Rock Limiter 5", true, 3.0f, -1.0f, 112.2f },
        { "Indie Rock", "Indie Rock Limiter 6", true, 3.4f, -1.0f, 107.8f },
        { "Indie Rock", "Indie Rock Limiter 7", true, 3.7f, -0.9f, 103.3f },
        { "Indie Rock", "Indie Rock Limiter 8", true, 4.0f, -0.9f, 98.9f },
        { "Indie Rock", "Indie Rock Limiter 9", true, 4.3f, -0.8f, 94.4f },
        { "Indie Rock", "Indie Rock Limiter 10", true, 4.6f, -0.8f, 90.0f },
        { "Grunge Rock", "Grunge Rock Limiter 1", true, 3.8f, -0.8f, 90.0f },
        { "Grunge Rock", "Grunge Rock Limiter 2", true, 4.1f, -0.8f, 85.6f },
        { "Grunge Rock", "Grunge Rock Limiter 3", true, 4.4f, -0.7f, 81.1f },
        { "Grunge Rock", "Grunge Rock Limiter 4", true, 4.7f, -0.7f, 76.7f },
        { "Grunge Rock", "Grunge Rock Limiter 5", true, 5.0f, -0.6f, 72.2f },
        { "Grunge Rock", "Grunge Rock Limiter 6", true, 5.4f, -0.6f, 67.8f },
        { "Grunge Rock", "Grunge Rock Limiter 7", true, 5.7f, -0.5f, 63.3f },
        { "Grunge Rock", "Grunge Rock Limiter 8", true, 6.0f, -0.5f, 58.9f },
        { "Grunge Rock", "Grunge Rock Limiter 9", true, 6.3f, -0.4f, 54.4f },
        { "Grunge Rock", "Grunge Rock Limiter 10", true, 6.6f, -0.4f, 50.0f },
    }};
    static const bool getLimPresetsSynced = []() { const auto& eqs = getEqPresets(); for (size_t i = 0; i < 120; ++i) { presets[i].category = eqs[i].category; presets[i].name = eqs[i].name; } return true; }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::GlobalPresetSpec, 120>&
CaliberV2AudioProcessor::getFactoryPresets()
{
    static const std::array<GlobalPresetSpec, 120> presets = []() {
        std::array<GlobalPresetSpec, 120> arr {};
        const auto& eqs   = getEqPresets();
        const auto& comps = getCompPresets();
        const auto& sats  = getSatPresets();
        const auto& imgs  = getImgPresets();
        const auto& lims  = getLimPresets();

        for (size_t i = 0; i < 120; ++i)
        {
            const juce::String cat(eqs[i].category);
            float lufs = -14.0f;
            if      (cat == "Mastering") lufs = (i == 3 || i == 4) ? -9.0f : (i == 9 ? -23.0f : -14.0f);
            else if (cat == "Vocals")    lufs = -16.0f;
            else if (cat == "Guitar")    lufs = -16.0f;
            else if (cat == "Keys")      lufs = -18.0f;
            else if (cat == "Bass")      lufs = -14.0f;
            else if (cat == "Drums")     lufs = -12.0f;

            arr[i] = {
                eqs[i].category,
                eqs[i].name,
                lufs,
                eqs[i],
                comps[i],
                sats[i],
                imgs[i],
                lims[i]
            };
        }
        return arr;
    }();
    return presets;
}

const std::array<CaliberV2AudioProcessor::LoudnessTargetSpec, 5>&
CaliberV2AudioProcessor::getLoudnessTargets()
{
    static const std::array<LoudnessTargetSpec, 5> targets {{
        { "Streaming Standard (Spotify / YouTube)", "Streaming -14", -14.0f, -1.0f, 1.5f, "Optimized for loudness normalization without harsh codec overs." },
        { "Apple Digital Masters", "Apple -16", -16.0f, -1.0f, 1.5f, "Preserves full transient punch for AAC/Lossless spatial playback." },
        { "CD / Bandcamp Master", "CD -11", -11.0f, -0.3f, 1.5f, "Competitive commercial density for uncompressed Red Book release." },
        { "Club & Modern Pop Loud", "Club -9", -9.0f, -0.5f, 1.5f, "High RMS energy with tight low-end mono focus for PA systems." },
        { "Broadcast EBU R128 / ATSC", "Broadcast -23", -23.0f, -1.0f, 1.0f, "Strict broadcast television & film sync loudness compliance." }
    }};
    return targets;
}


CaliberV2AudioProcessor::CaliberV2AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "CaliberV2State", createParameterLayout())
{
    formatManager.registerBasicFormats();
    gatedBlockEnergies.reserve(kMaxGatedBlocks);
    lraSortScratch.reserve(kMaxGatedBlocks);
    buildSyntheticReferenceMix(48000.0);

    slotStateA = apvts.copyState();
    slotStateB = apvts.copyState();
}

CaliberV2AudioProcessor::~CaliberV2AudioProcessor()
{
    PRigneyAudio::SuiteHub::SuiteSharedBus::instance().unregisterNode(suiteHubSlot);
    if (aliveFlag)
        aliveFlag->store(false, std::memory_order_release);
}
juce::AudioProcessorValueTreeState::ParameterLayout
CaliberV2AudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    auto pid = [](const char* id) { return juce::ParameterID { id, 1 }; };

    // Global, Input & Output Trim + Loudness-Matched Bypass & Delta Solo
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("globalBypass"), "Global Bypass", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("autoGainMatch"), "Loudness Auto-Gain", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("deltaSolo"), "Delta Monitor", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("inGain"), "Input Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("monoCheck"), "Mono Check", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("phaseInvert"), "Phase Invert", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("swapLR"), "Swap L/R", false));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("outGain"), "Output Trim",
        juce::NormalisableRange<float>(-12.0f, 6.0f, 0.1f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("dimEnabled"), "Monitor Dim -12 dB", false));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(pid("ditherMode"), "Output Dither",
        juce::StringArray { "Dither Off", "24-Bit TPDF", "16-Bit Shaped" }, 0));

    // 01. 7-Band Multi-Band Parametric Mastering EQ + HPF (with Per-Band M/S, Dynamic EQ & Solo)
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("eqEnabled"), "EQ Active", true));
    p.push_back(std::make_unique<juce::AudioParameterInt>(pid("eqSoloBand"), "EQ Solo Band", 0, 8, 0));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("hpEnabled"), "HPF Active", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("hpFreq"), "HPF Cutoff",
        juce::NormalisableRange<float>(20.0f, 160.0f, 1.0f, 0.5f), 28.0f));

    struct BandDefault { int type; float freq; float gain; float q; };
    const std::array<BandDefault, kNumEqBands> defs {{
        { 0,    48.0f,  0.8f, 0.7f },
        { 1,   115.0f,  0.3f, 1.0f },
        { 1,   310.0f, -0.9f, 1.2f },
        { 1,   950.0f,  0.0f, 1.1f },
        { 1,  2600.0f,  0.6f, 1.0f },
        { 1,  6200.0f,  0.5f, 1.1f },
        { 2, 12500.0f,  1.3f, 0.7f }
    }};

    for (int i = 0; i < kNumEqBands; ++i)
    {
        const auto& d = defs[static_cast<size_t>(i)];
        const juce::String num(i + 1);
        p.push_back(std::make_unique<juce::AudioParameterBool>(pid(("eqB" + num + "On").toRawUTF8()),
            "EQ Band " + num + " Active", true));
        p.push_back(std::make_unique<juce::AudioParameterChoice>(pid(("eqB" + num + "Type").toRawUTF8()),
            "EQ Band " + num + " Type", juce::StringArray { "Low Shelf", "Bell", "High Shelf" }, d.type));
        p.push_back(std::make_unique<juce::AudioParameterFloat>(pid(("eqB" + num + "Freq").toRawUTF8()),
            "EQ Band " + num + " Freq", juce::NormalisableRange<float>(25.0f, 18000.0f, 1.0f, 0.30f), d.freq));
        p.push_back(std::make_unique<juce::AudioParameterFloat>(pid(("eqB" + num + "Gain").toRawUTF8()),
            "EQ Band " + num + " Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), d.gain));
        p.push_back(std::make_unique<juce::AudioParameterFloat>(pid(("eqB" + num + "Q").toRawUTF8()),
            "EQ Band " + num + " Q", juce::NormalisableRange<float>(0.4f, 8.0f, 0.05f, 0.5f), d.q));
        p.push_back(std::make_unique<juce::AudioParameterChoice>(pid(("eqB" + num + "Ms").toRawUTF8()),
            "EQ Band " + num + " Routing", juce::StringArray { "Stereo", "Mid Only", "Side Only" }, 0));
        p.push_back(std::make_unique<juce::AudioParameterFloat>(pid(("eqB" + num + "Dyn").toRawUTF8()),
            "EQ Band " + num + " Dynamic", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    }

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
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compScFreq"), "Comp SC HPF",
        juce::NormalisableRange<float>(20.0f, 160.0f, 1.0f, 0.5f), 60.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("compAutoRel"), "Comp Auto-Release", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("compLink"), "Comp Stereo Link", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 100.0f));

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

    // 05. True-Peak 3.0 ms Lookahead Brickwall Maximizer
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("limEnabled"), "Maximizer Active", true));
    p.push_back(std::make_unique<juce::AudioParameterBool>(pid("limLookahead"), "Lookahead True-Peak", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limDrive"), "Maximizer Push",
        juce::NormalisableRange<float>(0.0f, 18.0f, 0.1f), 4.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limCeiling"), "True-Peak Ceiling",
        juce::NormalisableRange<float>(-3.0f, -0.1f, 0.1f), -1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(pid("limRelease"), "Maximizer Release",
        juce::NormalisableRange<float>(10.0f, 500.0f, 5.0f, 0.45f), 90.0f));

    calibre::v2::params::appendDynamicAndMatchParams(p);

    return { p.begin(), p.end() };
}

void CaliberV2AudioProcessor::buildSyntheticReferenceMix(double sr)
{
    const double safeSr = sr > 1000.0 ? sr : 48000.0;
    const int totalSamples = static_cast<int>(safeSr * 8.0); // 8-second seamless loop @ 120 BPM
    juce::AudioBuffer<float> synth(2, totalSamples);
    auto* l = synth.getWritePointer(0);
    auto* r = synth.getWritePointer(1);

    const double twoPi = juce::MathConstants<double>::twoPi;
    const double beatDur = 0.5; // 120 BPM

    for (int i = 0; i < totalSamples; ++i)
    {
        const double t = static_cast<double>(i) / safeSr;
        const double beatPos = std::fmod(t, beatDur) / beatDur;
        const int beatIdx = static_cast<int>(std::floor(t / beatDur)) % 16;

        // 1. Punchy 808/Studio Kick on beats 0, 2, 4, 6...
        double kick = 0.0;
        if ((beatIdx % 2) == 0)
        {
            const double env = std::exp(-beatPos * 9.5);
            const double pitch = 46.0 + 135.0 * std::exp(-beatPos * 28.0);
            kick = 0.34 * env * std::sin(twoPi * pitch * (beatPos * beatDur));
        }

        // 2. Crisp Stereo Snare / Clap on beats 1, 3, 5, 7...
        double snare = 0.0;
        if ((beatIdx % 2) == 1)
        {
            const double sEnv = std::exp(-beatPos * 14.0);
            const double body = 0.14 * std::sin(twoPi * 195.0 * t) * std::exp(-beatPos * 22.0);
            const double nL = std::sin(t * 19453.7) * 43758.5453;
            const double nR = std::sin(t * 23171.3) * 39123.1271;
            const double whiteL = (nL - std::floor(nL)) * 2.0 - 1.0;
            const double whiteR = (nR - std::floor(nR)) * 2.0 - 1.0;
            snare = body + 0.15 * sEnv * whiteL;
            r[i] = static_cast<float>(0.15 * sEnv * whiteR);
        }
        else
        {
            r[i] = 0.0f;
        }

        // 3. Warm Bassline (Am - F - C - G)
        static constexpr std::array<double, 4> bassRoots { 55.0, 43.65, 65.41, 49.0 };
        const double root = bassRoots[static_cast<size_t>((beatIdx / 4) % 4)];
        const double bassEnv = 0.75 + 0.25 * std::cos(twoPi * beatPos);
        const double bass = 0.18 * bassEnv * (std::sin(twoPi * root * t) + 0.35 * std::sin(twoPi * root * 2.0 * t));

        // 4. Wide Stereo Synth Pad + Air Shimmer
        const double padL = 0.09 * (std::sin(twoPi * (root * 4.0) * t)
                                  + 0.7 * std::sin(twoPi * (root * 5.0 + 0.6) * t)
                                  + 0.4 * std::sin(twoPi * (root * 8.0) * t));
        const double padR = 0.09 * (std::sin(twoPi * (root * 4.0 - 0.5) * t)
                                  + 0.7 * std::sin(twoPi * (root * 5.0) * t)
                                  + 0.4 * std::sin(twoPi * (root * 8.0 + 0.8) * t));

        // 5. 16th-note Hi-Hat Air
        const double sixteenthPos = std::fmod(t, beatDur * 0.25) / (beatDur * 0.25);
        const double hatEnv = std::exp(-sixteenthPos * 26.0);
        const double hatNoise = std::sin(t * 47123.9) * 19283.7;
        const double hat = 0.045 * hatEnv * ((hatNoise - std::floor(hatNoise)) * 2.0 - 1.0);

        l[i] = static_cast<float>(kick + snare + bass + padL + hat);
        r[i] = static_cast<float>(kick + r[i] + bass + padR - hat * 0.85);
    }

    const juce::SpinLock::ScopedLockType sl(refBufferLock);
    referenceBuffer = std::move(synth);
    referenceSampleRate = safeSr;
    referenceReadPos = 0.0;
    atomicRefTotalFrames.store(referenceBuffer.getNumSamples(), std::memory_order_relaxed);
    atomicRefSampleRate.store(safeSr, std::memory_order_relaxed);
    atomicRefReadPos.store(0.0, std::memory_order_relaxed);
}

void CaliberV2AudioProcessor::useBuiltInReferenceMix()
{
    hasCustomRefFile.store(false);
    buildSyntheticReferenceMix(currentSampleRate.load());
    const juce::SpinLock::ScopedLockType sl(refBufferLock);
    activeSourceLabel = "Built-In Stereo Reference Mix";
}

bool CaliberV2AudioProcessor::loadReferenceAudioFile(const juce::File& file)
{
    if (!file.existsAsFile())
        return false;

    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
    if (reader == nullptr || reader->lengthInSamples <= 0)
        return false;

    const double fileSr = reader->sampleRate > 1000.0 ? reader->sampleRate : 48000.0;
    const int maxFrames = static_cast<int>(std::min<juce::int64>(reader->lengthInSamples,
        static_cast<juce::int64>(fileSr * 300.0))); // Up to 5 mins in RAM
    juce::AudioBuffer<float> loaded(2, maxFrames);
    loaded.clear();
    reader->read(&loaded, 0, maxFrames, 0, true, reader->numChannels > 1);
    if (reader->numChannels == 1)
        loaded.copyFrom(1, 0, loaded, 0, 0, maxFrames);

    {
        const juce::SpinLock::ScopedLockType sl(refBufferLock);
        referenceBuffer = std::move(loaded);
        referenceSampleRate = fileSr;
        referenceReadPos = 0.0;
        atomicRefTotalFrames.store(referenceBuffer.getNumSamples(), std::memory_order_relaxed);
        atomicRefSampleRate.store(fileSr, std::memory_order_relaxed);
        atomicRefReadPos.store(0.0, std::memory_order_relaxed);
        activeSourceLabel = file.getFileName() + " (" + juce::String(fileSr / 1000.0, 1) + " kHz)";
    }
    hasCustomRefFile.store(true);
    auditionPlaying.store(true);
    return true;
}

juce::String CaliberV2AudioProcessor::getActiveSourceName() const
{
    if (auditionPlaying.load())
    {
        const juce::SpinLock::ScopedLockType sl(refBufferLock);
        return activeSourceLabel;
    }
    if (wrapperType == wrapperType_Standalone)
        return liveInputEnabled.load() ? "Hardware Live In" : "Standalone Idle";
    return "DAW / Live Input";
}

float CaliberV2AudioProcessor::getAuditionNormalizedPosition() const
{
    const int total = atomicRefTotalFrames.load(std::memory_order_relaxed);
    if (total <= 1) return 0.0f;
    return juce::jlimit(0.0f, 1.0f,
        static_cast<float>(atomicRefReadPos.load(std::memory_order_relaxed) / static_cast<double>(total)));
}

void CaliberV2AudioProcessor::setAuditionNormalizedPosition(float normPos)
{
    const juce::SpinLock::ScopedLockType sl(refBufferLock);
    const int total = referenceBuffer.getNumSamples();
    if (total > 1)
    {
        referenceReadPos = juce::jlimit(0.0, static_cast<double>(total - 1),
            static_cast<double>(juce::jlimit(0.0f, 1.0f, normPos)) * static_cast<double>(total));
        atomicRefReadPos.store(referenceReadPos, std::memory_order_relaxed);
    }
}

double CaliberV2AudioProcessor::getAuditionCurrentSeconds() const
{
    const double sr = atomicRefSampleRate.load(std::memory_order_relaxed);
    return sr > 1000.0 ? (atomicRefReadPos.load(std::memory_order_relaxed) / sr) : 0.0;
}

double CaliberV2AudioProcessor::getAuditionTotalSeconds() const
{
    const double sr = atomicRefSampleRate.load(std::memory_order_relaxed);
    const int total = atomicRefTotalFrames.load(std::memory_order_relaxed);
    return sr > 1000.0 ? (static_cast<double>(total) / sr) : 0.0;
}

float CaliberV2AudioProcessor::getEffectiveEqBandGainDb(int bandIndex) const noexcept
{
    if (bandIndex < 0 || bandIndex >= kNumEqBands) return 0.0f;
    const auto idx = static_cast<size_t>(bandIndex);
    const bool on = apvts.getRawParameterValue(eqParamId(bandIndex, "On"))->load() > 0.5f;
    if (!on) return 0.0f;
    return lastEqGain[idx] > -900.0f
        ? lastEqGain[idx]
        : apvts.getRawParameterValue(eqParamId(bandIndex, "Gain"))->load();
}

void CaliberV2AudioProcessor::startV2Scan(calibre::v2::ScanMode mode, bool /*resetProfile*/) noexcept
{
    syncScanWorkerBandFrequencies();
    if (mode == calibre::v2::ScanMode::Reference && hasCustomRefFile.load())
    {
        const juce::SpinLock::ScopedTryLockType sl(refBufferLock);
        if (sl.isLocked() && referenceBuffer.getNumSamples() >= 4096)
        {
            scanWorker.ingestReferenceBufferDirect(referenceBuffer, referenceSampleRate);
            return;
        }
    }
    scanWorker.startScan(mode, true);
}

void CaliberV2AudioProcessor::stopV2Scan(calibre::v2::ScanMode mode) noexcept
{
    juce::ignoreUnused(mode);
    scanWorker.stopScan();
}

void CaliberV2AudioProcessor::resetV2Profiles() noexcept
{
    scanWorker.resetProfiles();
    trackPrintValid.store(false);
    scanActiveEnabled.store(false);
    trackPrintOffsetDb.fill(0.0f);
    liveSmoothOffsetDb.fill(0.0f);
    v2MatchAppliedActive = false;
}

void CaliberV2AudioProcessor::applyV2MatchToEq(bool autoArmIfOff)
{
    const auto& snap = scanWorker.getLatestSnapshot();
    if (snap.version == 0)
        return;

    auto setParamGesture = [](juce::RangedAudioParameter* param, float plainValue)
    {
        if (param == nullptr) return;
        param->beginChangeGesture();
        param->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, param->convertTo0to1(plainValue)));
        param->endChangeGesture();
    };

    float blendPct = 100.0f;
    if (auto* rawBlend = apvts.getRawParameterValue(calibre::v2::params::kMatchBlendId))
        blendPct = rawBlend->load();

    int modeIdx = 0;
    if (auto* rawMode = apvts.getRawParameterValue(calibre::v2::params::kMatchModeId))
        modeIdx = static_cast<int>(std::lround(rawMode->load()));

    syncScanWorkerBandFrequencies();

    if (!v2MatchAppliedActive)
    {
        captureBaseEqGains();
        v2MatchAppliedActive = true;
    }

    if (autoArmIfOff)
    {
        if (blendPct <= 0.5f)
        {
            blendPct = 75.0f;
            setParamGesture(apvts.getParameter(calibre::v2::params::kMatchBlendId), 75.0f);
        }
        if (modeIdx == 0)
        {
            modeIdx = 2;
            setParamGesture(apvts.getParameter(calibre::v2::params::kMatchModeId), 2.0f);
        }
    }

    setParamGesture(apvts.getParameter("eqEnabled"), 1.0f);

    const float blend01 = (modeIdx == 0) ? 0.0f : juce::jlimit(0.0f, 1.0f, blendPct * 0.01f);
    const float overlapComp = 0.85f;
    const int count = std::min(kNumEqBands, calibre::v2::kNumDynBands);

    for (int i = 0; i < count; ++i)
    {
        const size_t idx = static_cast<size_t>(i);
        setParamGesture(apvts.getParameter(eqParamId(i, "On")), 1.0f);

        const float rawOffset = juce::jlimit(-9.0f, 9.0f, snap.suggestedOffsetDb[idx]);
        const float scaledOffset = rawOffset * blend01 * overlapComp;
        const float baseDb = basePresetEqGainDb[idx];

        if (modeIdx == 0)
        {
            setParamGesture(apvts.getParameter(eqParamId(i, "Gain")), juce::jlimit(-12.0f, 12.0f, baseDb));
            setParamGesture(apvts.getParameter(eqParamId(i, "Dyn")),  0.0f);
        }
        else if (modeIdx == 1)
        {
            const float staticDb = juce::jlimit(-12.0f, 12.0f, baseDb + scaledOffset * 0.50f);
            const float dynDb    = juce::jlimit(-12.0f, 12.0f, scaledOffset * 0.65f);
            setParamGesture(apvts.getParameter(eqParamId(i, "Gain")), staticDb);
            setParamGesture(apvts.getParameter(eqParamId(i, "Dyn")),  dynDb);
        }
        else
        {
            const float staticDb = juce::jlimit(-12.0f, 12.0f, baseDb + scaledOffset);
            setParamGesture(apvts.getParameter(eqParamId(i, "Gain")), staticDb);
            setParamGesture(apvts.getParameter(eqParamId(i, "Dyn")),  0.0f);
        }
    }
}

void CaliberV2AudioProcessor::syncScanWorkerBandFrequencies() noexcept
{
    std::array<float, calibre::v2::kNumDynBands> freqs {};
    const int count = std::min(kNumEqBands, calibre::v2::kNumDynBands);
    for (int i = 0; i < count; ++i)
    {
        if (auto* raw = apvts.getRawParameterValue(eqParamId(i, "Freq")))
            freqs[static_cast<size_t>(i)] = raw->load();
    }
    scanWorker.setBandFrequencies(freqs);
    v2BandDetectors.updateFrequencies(freqs);
}

void CaliberV2AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    doubleConvPreparedCh     = std::max(2, getTotalNumInputChannels() + getTotalNumOutputChannels());
    doubleConvPreparedFrames = std::max(8192, samplesPerBlock * 4);
    doubleConvScratch.setSize(doubleConvPreparedCh, doubleConvPreparedFrames, false, true, false);
    suiteIdleSilentSamples   = 0;
    const double sr = sampleRate > 1000.0 ? sampleRate : 48000.0;
    currentSampleRate.store(sr);
    maxPreparedBlockSize = std::max(512, samplesPerBlock);
    lufsHopTargetSamples = std::max(1, static_cast<int>(std::round(sr * 0.1)));

    if (!hasCustomRefFile.load())
        buildSyntheticReferenceMix(sr);

    juce::dsp::ProcessSpec stereoSpec { sr, static_cast<juce::uint32>(maxPreparedBlockSize), 2 };
    juce::dsp::ProcessSpec monoSpec   { sr, static_cast<juce::uint32>(maxPreparedBlockSize), 1 };

    eqHp64.reset();
    eqSoloFilter64.reset();
    lastSoloBand = -1;
    lastSoloFreq = -1.0f;
    lastSoloQ    = -1.0f;
    compScHp64.reset();
    lastCompScFreq = -1.0f;
    for (int i = 0; i < kNumEqBands; ++i)
    {
        const auto idx = static_cast<size_t>(i);
        eqBands64[idx].reset();
        eqMidBands64[idx].reset();
        eqSideBands64[idx].reset();
        eqDynDet64[idx].reset();
        eqDynDetFilters[idx].prepare(monoSpec);
        eqDynEnvDb[idx] = -96.0f;
        lastEqFreq[idx] = -1.0f;
        lastEqGain[idx] = -999.0f;
        lastEqQ[idx]    = -1.0f;
        lastEqType[idx] = -1;
    }
    lastHpFreq = -1.0f;

    satOversampling.initProcessing(static_cast<size_t>(maxPreparedBlockSize));
    satOversampling.reset();
    satToneFilter.prepare(stereoSpec);
    satTone64.reset();
    lastSatTone = -999.0f;

    sideMonoMakerHp.prepare(monoSpec);
    sideAirTilt.prepare(monoSpec);
    sideMonoMaker64.reset();
    sideAirTilt64.reset();
    lastMmFreq   = -1.0f;
    lastSideTilt = -999.0f;
    imgSideLowState = 0.0f;
    imgMidFast = 0.0f;
    imgMidSlow = 0.0f;
    imgCorrLR  = 0.0f;
    imgCorrLL  = 1e-6f;
    imgCorrRR  = 1e-6f;

    limOversampling.initProcessing(static_cast<size_t>(maxPreparedBlockSize));
    limOversampling.reset();
    limDelaySamples = juce::jlimit(64, kMaxLookaheadSamples - 1, static_cast<int>(std::round(sr * 4.0 * 0.003)));
    limDelayL.fill(0.0f);
    limDelayR.fill(0.0f);
    limDelayPos   = 0;
    limDequeHead  = 0;
    limDequeTail  = 0;
    limSampleTick = 0;

    const float nyqSafe = static_cast<float>(sr * 0.45);
    lastLiveSr = sr;
    for (size_t b = 0; b < 8; ++b)
    {
        const float safeBandHz = juce::jlimit(20.0f, nyqSafe, kTonalZoneFreqs[b]);
        tpBandPass[b].coefficients   = juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, safeBandHz, 1.8f);
        tpBandPass[b].reset();
        liveBandPass[b].coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, safeBandHz, 1.8f);
        liveBandPass[b].reset();
    }

    scanWorker.prepare(sr, 128);
    dynamicEqHelper.prepare(sr);
    {
        std::array<float, calibre::v2::kNumDynBands> initFreqs {};
        const int count = std::min(kNumEqBands, calibre::v2::kNumDynBands);
        for (int i = 0; i < count; ++i)
            if (auto* raw = apvts.getRawParameterValue(eqParamId(i, "Freq")))
                initFreqs[static_cast<size_t>(i)] = raw->load();
        for (int i = count; i < calibre::v2::kNumDynBands; ++i)
            initFreqs[static_cast<size_t>(i)] = 1000.0f;
        v2BandDetectors.prepare(sr, initFreqs);
    }
    syncScanWorkerBandFrequencies();

    kShelf64.reset();
    kHp64.reset();
    kShelf64.setHighShelf64(sr, 1681.97, 0.71, juce::Decibels::decibelsToGain(4.0));
    kHp64.setHighPass64(sr, 38.14, 0.5);

    chunkWorkBuffer.setSize(2, maxPreparedBlockSize, false, true, true);
    dryScratchBuffer.setSize(2, maxPreparedBlockSize, false, true, true);
    preBypassBuffer.setSize(2, maxPreparedBlockSize, false, true, true);

    compEnvDb = -96.0f;
    compFastEnvDb = -96.0f;
    compEnvDbR = -96.0f;
    compFastEnvDbR = -96.0f;
    limEnvGain = 1.0f;
    dcR_xL = 0.0; dcR_yL = 0.0; dcR_xR = 0.0; dcR_yR = 0.0;
    ditherErrL = 0.0f;  ditherErrR = 0.0f;
    ditherErr2L = 0.0f; ditherErr2R = 0.0f;
    prevL = { 0.0f, 0.0f, 0.0f };
    prevR = { 0.0f, 0.0f, 0.0f };
    preEnergySmooth = 1e-6;
    postEnergySmooth = 1e-6;
    autoGainSmoothDb = 0.0f;
    resetMeters();
    updateFilters();

    satDryDelayL.fill(0.0f);
    satDryDelayR.fill(0.0f);
    satDryDelayPos = 0;

    const bool bypInit = apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const bool satOn   = !bypInit && (apvts.getRawParameterValue("satEnabled")->load() > 0.5f);
    const bool limOn   = !bypInit && (apvts.getRawParameterValue("limEnabled")->load() > 0.5f);
    const bool laOn    = apvts.getRawParameterValue("limLookahead")->load() > 0.5f;
    const int satLat   = satOn ? static_cast<int>(std::round(satOversampling.getLatencyInSamples())) : 0;
    const int limLat   = limOn ? (static_cast<int>(std::round(limOversampling.getLatencyInSamples())) + (laOn ? (limDelaySamples / 4) : 0)) : 0;
    setLatencySamples(satLat + limLat);
    dspPrepared.store(true, std::memory_order_release);
}
void CaliberV2AudioProcessor::releaseResources()
{
    satOversampling.reset();
    limOversampling.reset();
    dcR_xL = 0.0; dcR_yL = 0.0; dcR_xR = 0.0; dcR_yR = 0.0;
    ditherErrL = 0.0f; ditherErrR = 0.0f;
    ditherErr2L = 0.0f; ditherErr2R = 0.0f;
}

bool CaliberV2AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto outSet = layouts.getMainOutputChannelSet();
    const auto inSet  = layouts.getMainInputChannelSet();
    if (outSet != juce::AudioChannelSet::stereo())
        return false;
    if (wrapperType == wrapperType_Standalone && inSet.isDisabled())
        return true;
    return inSet == juce::AudioChannelSet::stereo() || inSet == juce::AudioChannelSet::mono();
}

void CaliberV2AudioProcessor::setParameterValue(const juce::String& paramId, float plainValue)
{
    if (auto* param = apvts.getParameter(paramId))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainValue));
        param->endChangeGesture();
    }
}

void CaliberV2AudioProcessor::applyValueTreeToParamsSafe(const juce::ValueTree& tree)
{
    if (!tree.isValid()) return;
    for (int i = 0; i < tree.getNumChildren(); ++i)
    {
        const auto child = tree.getChild(i);
        if (!child.hasType("PARAM")) continue;
        const juce::String id = child.getProperty("id").toString();
        if (id.isEmpty() || !child.hasProperty("value")) continue;
        if (auto* param = apvts.getParameter(id))
        {
            const float plain = static_cast<float>(child.getProperty("value"));
            if (auto* ch = dynamic_cast<juce::AudioParameterChoice*>(param))
            {
                const int maxIdx = std::max(0, ch->choices.size() - 1);
                *ch = juce::jlimit(0, maxIdx, juce::roundToInt(plain));
            }
            else if (auto* bl = dynamic_cast<juce::AudioParameterBool*>(param))
            {
                *bl = (plain >= 0.5f);
            }
            else
            {
                param->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, param->convertTo0to1(plain)));
            }
        }
    }
}

void CaliberV2AudioProcessor::setCurrentProgram(int index)
{
    applyFactoryPreset(index);
}

const juce::String CaliberV2AudioProcessor::getProgramName(int index)
{
    const auto& presets = getFactoryPresets();
    const int clamped = juce::jlimit(0, static_cast<int>(presets.size()) - 1, index);
    const auto& pr = presets[static_cast<size_t>(clamped)];
    return juce::String(pr.category) + " - " + pr.name;
}

void CaliberV2AudioProcessor::applyEqSpec(const EqModulePreset& pr)
{
    setParameterValue("eqEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("hpEnabled", pr.hpEnabled ? 1.0f : 0.0f);
    setParameterValue("hpFreq", pr.hpFreq);
    for (int i = 0; i < kNumEqBands; ++i)
    {
        setParameterValue(eqParamId(i, "On"),   1.0f);
        setParameterValue(eqParamId(i, "Type"), static_cast<float>(pr.types[static_cast<size_t>(i)]));
        setParameterValue(eqParamId(i, "Freq"), pr.freqs[static_cast<size_t>(i)]);
        setParameterValue(eqParamId(i, "Gain"), pr.gains[static_cast<size_t>(i)]);
        setParameterValue(eqParamId(i, "Q"),    pr.qs[static_cast<size_t>(i)]);
        setParameterValue(eqParamId(i, "Ms"),   0.0f);
        setParameterValue(eqParamId(i, "Dyn"),  0.0f);
    }
    captureBaseEqGains();
}

void CaliberV2AudioProcessor::applyCompSpec(const CompModulePreset& pr)
{
    setParameterValue("compEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("compThresh",  pr.thresh);
    setParameterValue("compRatio",   pr.ratio);
    setParameterValue("compAttack",  pr.attack);
    setParameterValue("compRelease", pr.release);
    setParameterValue("compKnee",    pr.knee);
    setParameterValue("compMakeup",  pr.makeup);
    setParameterValue("compMix",     pr.mix);
}

void CaliberV2AudioProcessor::applySatSpec(const SatModulePreset& pr)
{
    setParameterValue("satEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("satMode",    static_cast<float>(pr.mode));
    setParameterValue("satDrive",   pr.drive);
    setParameterValue("satTone",    pr.tone);
    setParameterValue("satMix",     pr.mix);
}

void CaliberV2AudioProcessor::applyImgSpec(const ImgModulePreset& pr)
{
    setParameterValue("imgEnabled",    pr.enabled ? 1.0f : 0.0f);
    setParameterValue("imgWidth",      pr.width);
    setParameterValue("monoMakerOn",   pr.monoMakerOn ? 1.0f : 0.0f);
    setParameterValue("monoMakerFreq", pr.monoMakerFreq);
    setParameterValue("sideTilt",      pr.sideTilt);
}

void CaliberV2AudioProcessor::applyLimSpec(const LimModulePreset& pr)
{
    setParameterValue("limEnabled", pr.enabled ? 1.0f : 0.0f);
    setParameterValue("limDrive",   pr.drive);
    setParameterValue("limCeiling", pr.ceiling);
    setParameterValue("limRelease", pr.release);
}

void CaliberV2AudioProcessor::applyEqPreset(int index)
{
    const auto& presets = getEqPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    applyEqSpec(presets[static_cast<size_t>(index)]);
}

void CaliberV2AudioProcessor::applyCompPreset(int index)
{
    const auto& presets = getCompPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    applyCompSpec(presets[static_cast<size_t>(index)]);
}

void CaliberV2AudioProcessor::applySatPreset(int index)
{
    const auto& presets = getSatPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    applySatSpec(presets[static_cast<size_t>(index)]);
}

void CaliberV2AudioProcessor::applyImgPreset(int index)
{
    const auto& presets = getImgPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    applyImgSpec(presets[static_cast<size_t>(index)]);
}

void CaliberV2AudioProcessor::applyLimPreset(int index)
{
    const auto& presets = getLimPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    applyLimSpec(presets[static_cast<size_t>(index)]);
}

CaliberV2AudioProcessor::V2PresetOverlay CaliberV2AudioProcessor::makeVocalV2Overlay()
{
    V2PresetOverlay v2 {};
    v2.resetMatchApply = true;
    v2.matchBlendPct   = 0.0f;
    v2.matchModeIndex  = 0;

    // Gentle de-harsh / presence control on upper-mid & air Dyn-8 bands (indices 4..6)
    v2.bands[4] = { true,  -22.0f, 2.2f, -3.0f };
    v2.bands[5] = { true,  -20.0f, 2.5f, -3.5f };
    v2.bands[6] = { true,  -19.0f, 2.0f, -2.5f };
    return v2;
}

CaliberV2AudioProcessor::V2PresetOverlay CaliberV2AudioProcessor::makeDrumsV2Overlay()
{
    V2PresetOverlay v2 {};
    v2.resetMatchApply = true;
    v2.matchBlendPct   = 0.0f;
    v2.matchModeIndex  = 0;

    // Low-end weight & boxiness control on Dyn-8 bands (1, 2, 5)
    v2.bands[1] = { true,  -18.0f, 2.5f, -3.0f };
    v2.bands[2] = { true,  -20.0f, 2.2f, -3.5f };
    v2.bands[5] = { true,  -21.0f, 2.0f, -2.5f };
    return v2;
}

CaliberV2AudioProcessor::V2PresetOverlay CaliberV2AudioProcessor::makeMasteringV2Overlay()
{
    V2PresetOverlay v2 {};
    v2.resetMatchApply = true;
    v2.matchBlendPct   = 0.0f;
    v2.matchModeIndex  = 0;

    // Subtle bus-level Dyn-8 glue across low-mid and harshness bands (2, 3, 5, 6)
    v2.bands[2] = { true,  -24.0f, 1.8f, -2.0f };
    v2.bands[3] = { true,  -24.0f, 1.8f, -2.0f };
    v2.bands[5] = { true,  -23.0f, 2.0f, -2.0f };
    v2.bands[6] = { true,  -22.0f, 1.8f, -1.5f };
    return v2;
}

CaliberV2AudioProcessor::V2PresetOverlay CaliberV2AudioProcessor::v2OverlayForPresetIndex(int index)
{
    const auto& presets = getFactoryPresets();
    if (index < 0 || index >= static_cast<int>(presets.size()))
        return V2PresetOverlay {};

    const char* cat = presets[static_cast<size_t>(index)].category;
    if (cat == nullptr)
        return V2PresetOverlay {};

    if (std::strcmp(cat, "Vocals") == 0)    return makeVocalV2Overlay();
    if (std::strcmp(cat, "Drums") == 0)     return makeDrumsV2Overlay();
    if (std::strcmp(cat, "Mastering") == 0) return makeMasteringV2Overlay();
    return V2PresetOverlay {};
}

void CaliberV2AudioProcessor::applyV2PresetOverlay(const V2PresetOverlay& v2)
{
    using namespace calibre::v2::params;

    for (int b = 0; b < calibre::v2::kNumDynBands; ++b)
    {
        const auto& spec = v2.bands[static_cast<size_t>(b)];
        setParameterValue(dynBandParamId(b, "On"),     spec.enabled ? 1.0f : 0.0f);
        setParameterValue(dynBandParamId(b, "Thresh"), spec.threshDb);
        setParameterValue(dynBandParamId(b, "Ratio"),  spec.ratio);
        setParameterValue(dynBandParamId(b, "Range"),  spec.rangeDb);
    }

    if (v2.resetMatchApply)
    {
        setParameterValue(kMatchApplyId, 0.0f);
        setParameterValue(kMatchBlendId, v2.matchBlendPct);
        setParameterValue(kMatchModeId,  static_cast<float>(v2.matchModeIndex));
    }
}

void CaliberV2AudioProcessor::applyFactoryPreset(int index)
{
    const auto& presets = getFactoryPresets();
    if (index < 0 || index >= static_cast<int>(presets.size())) return;
    const auto& pr = presets[static_cast<size_t>(index)];
    activePresetIndex.store(index);
    liveAutoEnabled.store(false);
    scanActiveEnabled.store(false);
    v2MatchAppliedActive = false;
    liveSmoothOffsetDb.fill(0.0f);

    applyEqSpec(pr.eq);
    applyCompSpec(pr.comp);
    applySatSpec(pr.sat);
    applyImgSpec(pr.img);
    applyLimSpec(pr.lim);
    captureBaseEqGains();

    const int pickerId = index + 1;
    uiEqPresetId.store(pickerId);
    uiCompPresetId.store(pickerId);
    uiSatPresetId.store(pickerId);
    uiImgPresetId.store(pickerId);
    uiLimPresetId.store(pickerId);

    // Category-based V2 Dyn-8 overlay (keeps all 120 indices/specs intact; match stays off)
    // Decoupled: Dynamics (dynB*) and Match are not altered by factory preset recall
}

void CaliberV2AudioProcessor::flattenEqBands()
{
    for (int i = 0; i < kNumEqBands; ++i)
    {
        setParameterValue(eqParamId(i, "Gain"), 0.0f);
        setParameterValue(eqParamId(i, "Dyn"),  0.0f);
        setParameterValue(eqParamId(i, "Ms"),   0.0f);
    }
    captureBaseEqGains();
}

void CaliberV2AudioProcessor::selectSlot(int slotIndex)
{
    const int target = slotIndex == 0 ? 0 : 1;
    if (target == activeSlot) return;

    auto packSlot = [this]() -> juce::ValueTree
    {
        auto s = apvts.copyState();
        s.setProperty("slotPresetIdx",  activePresetIndex.load(), nullptr);
        s.setProperty("slotTargetIdx",  activeTargetIndex.load(), nullptr);
        s.setProperty("slotZoneIdx",    tonalZoneIndex.load(), nullptr);
        s.setProperty("slotTpValid",    trackPrintValid.load(), nullptr);
        s.setProperty("slotScanOn",     scanActiveEnabled.load(), nullptr);
        s.setProperty("slotLiveOn",     liveAutoEnabled.load(), nullptr);
        s.setProperty("slotMatchAmt",   trackPrintMatchAmt.load(), nullptr);
        for (int i = 0; i < 7; ++i)
            s.setProperty("slotBaseEq" + juce::String(i), basePresetEqGainDb[static_cast<size_t>(i)], nullptr);
        for (int b = 0; b < 8; ++b)
        {
            s.setProperty("slotTpOff" + juce::String(b),   trackPrintOffsetDb[static_cast<size_t>(b)], nullptr);
            s.setProperty("slotTpMix" + juce::String(b),   trackPrintMixNorm[static_cast<size_t>(b)], nullptr);
            s.setProperty("slotLiveOff" + juce::String(b), liveSmoothOffsetDb[static_cast<size_t>(b)], nullptr);
        }
        return s;
    };

    if (activeSlot == 0) slotStateA = packSlot();
    else                 slotStateB = packSlot();

    pendingTrackPrintApply.store(false);
    activeSlot = target;
    const auto& nextTree = (activeSlot == 0) ? slotStateA : slotStateB;
    if (nextTree.isValid())
    {
        if (nextTree.hasProperty("slotPresetIdx")) activePresetIndex.store(static_cast<int>(nextTree.getProperty("slotPresetIdx")));
        if (nextTree.hasProperty("slotTargetIdx")) activeTargetIndex.store(static_cast<int>(nextTree.getProperty("slotTargetIdx")));
        if (nextTree.hasProperty("slotZoneIdx"))   tonalZoneIndex.store(static_cast<int>(nextTree.getProperty("slotZoneIdx")));
        if (nextTree.hasProperty("slotTpValid"))   trackPrintValid.store(static_cast<bool>(nextTree.getProperty("slotTpValid")));
        if (nextTree.hasProperty("slotScanOn"))    scanActiveEnabled.store(static_cast<bool>(nextTree.getProperty("slotScanOn")));
        if (nextTree.hasProperty("slotLiveOn"))    liveAutoEnabled.store(static_cast<bool>(nextTree.getProperty("slotLiveOn")));
        if (nextTree.hasProperty("slotMatchAmt"))  trackPrintMatchAmt.store(juce::jlimit(0.0f, 1.0f, static_cast<float>(nextTree.getProperty("slotMatchAmt"))));

        bool hasBase = false;
        for (int i = 0; i < 7; ++i)
        {
            const juce::Identifier k("slotBaseEq" + juce::String(i));
            if (nextTree.hasProperty(k))
            {
                basePresetEqGainDb[static_cast<size_t>(i)] = static_cast<float>(nextTree.getProperty(k));
                hasBase = true;
            }
        }
        for (int b = 0; b < 8; ++b)
        {
            const juce::Identifier kOff("slotTpOff" + juce::String(b));
            const juce::Identifier kMix("slotTpMix" + juce::String(b));
            const juce::Identifier kLive("slotLiveOff" + juce::String(b));
            if (nextTree.hasProperty(kOff))  trackPrintOffsetDb[static_cast<size_t>(b)] = static_cast<float>(nextTree.getProperty(kOff));
            if (nextTree.hasProperty(kMix))  trackPrintMixNorm[static_cast<size_t>(b)]  = static_cast<float>(nextTree.getProperty(kMix));
            if (nextTree.hasProperty(kLive)) liveSmoothOffsetDb[static_cast<size_t>(b)] = static_cast<float>(nextTree.getProperty(kLive));
        }

        applyValueTreeToParamsSafe(nextTree);
        if (!hasBase)
            captureBaseEqGains();

        lastLiveSr = 0.0;
        liveSamplesAccum = 0;
        liveSumSqL = liveSumSqR = liveSumLR = 0.0;
        liveMidSq = liveSideSq = 0.0;
        livePeakLin = 0.0f;
        liveBandSum.fill(0.0);
    }
}

void CaliberV2AudioProcessor::copyActiveSlotToOther()
{
    auto snapshot = apvts.copyState();
    snapshot.setProperty("slotPresetIdx",  activePresetIndex.load(), nullptr);
    snapshot.setProperty("slotTargetIdx",  activeTargetIndex.load(), nullptr);
    snapshot.setProperty("slotZoneIdx",    tonalZoneIndex.load(), nullptr);
    snapshot.setProperty("slotTpValid",    trackPrintValid.load(), nullptr);
    snapshot.setProperty("slotScanOn",     scanActiveEnabled.load(), nullptr);
    snapshot.setProperty("slotLiveOn",     liveAutoEnabled.load(), nullptr);
    snapshot.setProperty("slotMatchAmt",   trackPrintMatchAmt.load(), nullptr);
    for (int i = 0; i < 7; ++i)
        snapshot.setProperty("slotBaseEq" + juce::String(i), basePresetEqGainDb[static_cast<size_t>(i)], nullptr);
    for (int b = 0; b < 8; ++b)
    {
        snapshot.setProperty("slotTpOff" + juce::String(b),   trackPrintOffsetDb[static_cast<size_t>(b)], nullptr);
        snapshot.setProperty("slotTpMix" + juce::String(b),   trackPrintMixNorm[static_cast<size_t>(b)], nullptr);
        snapshot.setProperty("slotLiveOff" + juce::String(b), liveSmoothOffsetDb[static_cast<size_t>(b)], nullptr);
    }

    if (activeSlot == 0) slotStateB = snapshot;
    else                 slotStateA = snapshot;
}

void CaliberV2AudioProcessor::resetMeters()
{
    resetMetersFlag.store(true);
    meterTruePeakMax.store(-96.0f);
    meterMomentaryLufs.store(-70.0f);
    meterShortTermLufs.store(-70.0f);
    meterIntegratedLufs.store(-70.0f);
    meterDynamicRange.store(0.0f);
    meterLraLu.store(0.0f);
    meterClipCount.store(0);
}

void CaliberV2AudioProcessor::copyLatestScopeSamples(
    float* preMonoOut, float* postMonoOut, float* postLOut, float* postROut, int count,
    float* refMonoOut) const
{
    const int clampedCount = juce::jlimit(0, kScopeRingSize, count);
    const int head = scopeWritePos.load(std::memory_order_acquire);
    int readPos = (head - clampedCount + kScopeRingSize) % kScopeRingSize;

    for (int i = 0; i < clampedCount; ++i)
    {
        const size_t rIdx = static_cast<size_t>(readPos);
        if (preMonoOut != nullptr)  preMonoOut[i]  = ringPreMono[rIdx];
        if (postMonoOut != nullptr) postMonoOut[i] = ringPostMono[rIdx];
        if (postLOut != nullptr)    postLOut[i]    = ringPostL[rIdx];
        if (postROut != nullptr)    postROut[i]    = ringPostR[rIdx];
        if (refMonoOut != nullptr)  refMonoOut[i]  = ringRefMono[rIdx];
        readPos = (readPos + 1) % kScopeRingSize;
    }
}

void CaliberV2AudioProcessor::updateFilters()
{
    const double sr = currentSampleRate.load() > 1000.0 ? currentSampleRate.load() : 48000.0;
    const float nyquistLimit = static_cast<float>(sr * 0.47);

    const bool hpOn = apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const float hpFreq = juce::jlimit(10.0f, nyquistLimit,
        hpOn ? apvts.getRawParameterValue("hpFreq")->load() : 10.0f);
    if (std::abs(hpFreq - lastHpFreq) > 0.01f)
    {
        eqHp64.setHighPass64(sr, static_cast<double>(hpFreq), 0.7071067811865476);
        lastHpFreq = hpFreq;
    }

    const float scFreq = juce::jlimit(20.0f, nyquistLimit, apvts.getRawParameterValue("compScFreq")->load());
    if (std::abs(scFreq - lastCompScFreq) > 0.05f)
    {
        compScHp64.setHighPass64(sr, static_cast<double>(scFreq), 0.7071067811865476);
        lastCompScFreq = scFreq;
    }

    for (int i = 0; i < kNumEqBands; ++i)
    {
        const auto idx = static_cast<size_t>(i);
        const bool on = apvts.getRawParameterValue(eqParamId(i, "On"))->load() > 0.5f;
        const int type = static_cast<int>(apvts.getRawParameterValue(eqParamId(i, "Type"))->load());
        const float freq = juce::jlimit(20.0f, nyquistLimit,
            apvts.getRawParameterValue(eqParamId(i, "Freq"))->load());
        const float baseGainDb = on ? apvts.getRawParameterValue(eqParamId(i, "Gain"))->load() : 0.0f;
        const float dynRangeDb = on ? apvts.getRawParameterValue(eqParamId(i, "Dyn"))->load() : 0.0f;

        float effectiveGainDb = baseGainDb;
        if (std::abs(dynRangeDb) > 0.05f && on)
        {
            const float threshDb = -50.0f;
            const float over = juce::jlimit(0.0f, 18.0f, eqDynEnvDb[idx] - threshDb);
            const float normAmt = over / 18.0f;
            effectiveGainDb = juce::jlimit(-18.0f, 18.0f, baseGainDb + dynRangeDb * normAmt);
        }

        const float q = apvts.getRawParameterValue(eqParamId(i, "Q"))->load();

        if (std::abs(freq - lastEqFreq[idx]) > 0.05f
            || std::abs(effectiveGainDb - lastEqGain[idx]) > 0.02f
            || std::abs(q - lastEqQ[idx]) > 0.005f
            || type != lastEqType[idx])
        {
            const double gainLin = juce::Decibels::decibelsToGain(static_cast<double>(effectiveGainDb));
            auto setBandCoeffs = [&](Biquad64& bq)
            {
                if (type == 0)      bq.setLowShelf64 (sr, static_cast<double>(freq), 0.7071067811865476, gainLin);
                else if (type == 2) bq.setHighShelf64(sr, static_cast<double>(freq), 0.7071067811865476, gainLin);
                else                bq.setPeaking64  (sr, static_cast<double>(freq), static_cast<double>(q), gainLin);
            };
            setBandCoeffs(eqBands64[idx]);
            setBandCoeffs(eqMidBands64[idx]);
            setBandCoeffs(eqSideBands64[idx]);

            if (std::abs(freq - lastEqFreq[idx]) > 0.05f || std::abs(q - lastEqQ[idx]) > 0.005f)
                eqDynDet64[idx].setBandPass64(sr, static_cast<double>(freq), std::max(0.7, static_cast<double>(q)));

            lastEqFreq[idx] = freq;
            lastEqGain[idx] = effectiveGainDb;
            lastEqQ[idx]    = q;
            lastEqType[idx] = type;
        }
    }

    const float satTone = apvts.getRawParameterValue("satTone")->load();
    if (std::abs(satTone - lastSatTone) > 0.01f)
    {
        satTone64.setHighShelf64(sr, std::min(3200.0, sr * 0.45), 0.7071067811865476,
                                 juce::Decibels::decibelsToGain(static_cast<double>(satTone)));
        lastSatTone = satTone;
    }

    const bool monoMakerOn = apvts.getRawParameterValue("monoMakerOn")->load() > 0.5f;
    const float mmFreq = juce::jlimit(10.0f, nyquistLimit,
        monoMakerOn ? apvts.getRawParameterValue("monoMakerFreq")->load() : 10.0f);
    const float sideTilt = apvts.getRawParameterValue("sideTilt")->load();
    if (std::abs(mmFreq - lastMmFreq) > 0.05f)
    {
        sideMonoMaker64.setHighPass64(sr, static_cast<double>(mmFreq), 0.7071067811865476);
        lastMmFreq = mmFreq;
    }
    if (std::abs(sideTilt - lastSideTilt) > 0.01f)
    {
        sideAirTilt64.setHighShelf64(sr, std::min(1800.0, sr * 0.45), 0.7071067811865476,
                                     juce::Decibels::decibelsToGain(static_cast<double>(sideTilt)));
        lastSideTilt = sideTilt;
    }
}
float CaliberV2AudioProcessor::applySaturationSample(float x, int mode, float driveNorm)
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

float CaliberV2AudioProcessor::applyBrickwallSample(float x, float ceilingLin)
{
    const float ceil = juce::jlimit(0.05f, 0.999f, ceilingLin);
    const float kneeStart = ceil * 0.94f;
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

void CaliberV2AudioProcessor::finalizeTrackPrintScan()
{
    std::array<float, 8> avgDb {{ 0.0f }};
    float meanDb = 0.0f;
    for (size_t b = 0; b < 8; ++b)
    {
        const double avgLin = std::max(1e-6, tpBandSum[b] / static_cast<double>(std::max(1, tpSamplesAccum)));
        avgDb[b] = static_cast<float>(20.0 * std::log10(avgLin));
        meanDb += avgDb[b];
    }
    meanDb /= 8.0f;

    const int rawZ = tonalZoneIndex.load();
    const bool hasZone = (rawZ >= 1 && rawZ <= kNumTonalZones);
    float refMean = 0.0f;
    if (hasZone)
    {
        for (size_t b = 0; b < 8; ++b) refMean += kTonalZones[static_cast<size_t>(rawZ - 1)].db[b];
        refMean /= 8.0f;
    }

    for (size_t b = 0; b < 8; ++b)
    {
        const float refNorm = hasZone ? (kTonalZones[static_cast<size_t>(rawZ - 1)].db[b] - refMean) : 0.0f;
        const float mixNorm = avgDb[b] - meanDb;
        trackPrintMixNorm[b] = mixNorm;
        trackPrintOffsetDb[b] = juce::jlimit(-4.5f, 4.5f, (refNorm - mixNorm));
    }
    liveSmoothOffsetDb = trackPrintOffsetDb;
    trackPrintValid.store(true);
    trackPrintScanning.store(false);
    scanActiveEnabled.store(true);
    applyTrackPrintToEq();

    if (trackPrintScanMode.load() == 2 && tpSamplesAccum > 4096)
    {
        const double invN   = 1.0 / static_cast<double>(tpSamplesAccum);
        const double rmsLin = std::sqrt(std::max(1e-12, 0.5 * (tpSumSqL + tpSumSqR) * invN));
        const float  rmsDb  = static_cast<float>(20.0 * std::log10(rmsLin));
        const float  peakDb = static_cast<float>(20.0 * std::log10(std::max(1e-6f, tpPeakLin)));
        const float  crest  = juce::jlimit(3.0f, 24.0f, peakDb - rmsDb);

        const double midRms  = std::sqrt(std::max(1e-12, tpMidSq * invN));
        const double sideRms = std::sqrt(std::max(1e-12, tpSideSq * invN));
        const float  widthRatio = static_cast<float>(sideRms / midRms);
        const double corrDenom  = std::sqrt(std::max(1e-12, tpSumSqL * tpSumSqR));
        const float  corr       = juce::jlimit(-1.0f, 1.0f, static_cast<float>(tpSumLR / corrDenom));

        const float amt = juce::jlimit(0.0f, 1.0f, trackPrintMatchAmt.load());

        const float autoCompThresh = juce::jlimit(-24.0f, -6.0f, rmsDb + 6.0f - (crest - 10.0f) * 0.45f * amt);
        const float autoCompRatio  = juce::jlimit(1.5f, 4.0f, 2.0f + (crest - 11.0f) * 0.12f * amt);
        const float autoCompMix    = juce::jlimit(25.0f, 100.0f, 65.0f + (crest - 10.0f) * 2.5f * amt);
        // setParameterValue("compThresh", autoCompThresh);
        // setParameterValue("compRatio",  autoCompRatio);
        // setParameterValue("compMix",    autoCompMix);

        const float airDeficit = 0.5f * (trackPrintOffsetDb[6] + trackPrintOffsetDb[7]);
        const float autoSatDrive = juce::jlimit(0.0f, 35.0f, (10.0f + std::max(0.0f, airDeficit) * 5.0f) * amt);
        const float autoSatMix   = juce::jlimit(10.0f, 50.0f, (20.0f + std::max(0.0f, airDeficit) * 6.0f) * amt);
        // setParameterValue("satDrive", autoSatDrive);
        // setParameterValue("satMix",   autoSatMix);

        float targetWidth = 100.0f;
        if (corr > 0.35f && widthRatio < 0.45f)
            targetWidth = 100.0f + juce::jlimit(0.0f, 28.0f, (0.45f - widthRatio) * 80.0f * amt);
        else if (corr < 0.25f || widthRatio > 0.70f)
            targetWidth = 100.0f - juce::jlimit(0.0f, 22.0f, (widthRatio - 0.55f) * 50.0f * amt);
        const float targetMonoHz = (corr < 0.30f) ? 140.0f : 95.0f;
        const float targetSideTilt = juce::jlimit(-2.0f, 2.5f, airDeficit * 0.4f * amt);
        // setParameterValue("imgWidth",      targetWidth);
        // setParameterValue("monoMakerFreq", targetMonoHz);
        // setParameterValue("sideTilt",      targetSideTilt);

        const float headroom = -peakDb;
        const float autoLimDrive = juce::jlimit(0.0f, 9.0f, (std::max(0.0f, -9.5f - rmsDb) * 0.55f + std::max(0.0f, headroom) * 0.35f) * amt);
        // setParameterValue("limDrive",   autoLimDrive);
        // setParameterValue("limCeiling", -0.3f);
    }
}

void CaliberV2AudioProcessor::startOrStopTrackPrintScan()
{
    if (trackPrintScanning.load())
    {
        if (trackPrintScanMode.load() == 2 && tpSamplesAccum > 4096)
        {
            finalizeTrackPrintScan();
            return;
        }
        trackPrintScanning.store(false);
        trackPrintProgress.store(0.0f);
        return;
    }

    const double sr = currentSampleRate.load() > 1000.0 ? currentSampleRate.load() : 48000.0;
    const float nyqSafe = static_cast<float>(sr * 0.45);
    for (size_t b = 0; b < 8; ++b)
    {
        const float safeHz = juce::jlimit(20.0f, nyqSafe, kTonalZoneFreqs[b]);
        tpBandSum[b] = 0.0;
        tpBandPass[b].coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, safeHz, 1.8f);
        tpBandPass[b].reset();
        liveBandPass[b].coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, safeHz, 1.8f);
        liveBandPass[b].reset();
    }
    tpSamplesAccum = 0;
    tpSumSqL = tpSumSqR = tpSumLR = 0.0;
    tpMidSq = tpSideSq = 0.0;
    tpPeakLin = 0.0f;
    trackPrintProgress.store(0.0f);
    trackPrintScanning.store(true);
}

void CaliberV2AudioProcessor::recomputeTrackPrintForZone(int zoneIdx)
{
    if (!trackPrintValid.load()) return;
    const bool hasZone = (zoneIdx >= 0 && zoneIdx < kNumTonalZones);
    float refMean = 0.0f;
    if (hasZone)
    {
        for (size_t b = 0; b < 8; ++b) refMean += kTonalZones[static_cast<size_t>(zoneIdx)].db[b];
        refMean /= 8.0f;
    }
    for (size_t b = 0; b < 8; ++b)
    {
        const float refNorm = hasZone ? (kTonalZones[static_cast<size_t>(zoneIdx)].db[b] - refMean) : 0.0f;
        trackPrintOffsetDb[b] = juce::jlimit(-4.5f, 4.5f, refNorm - trackPrintMixNorm[b]);
    }
    if (scanActiveEnabled.load() && !liveAutoEnabled.load())
    {
        liveSmoothOffsetDb = trackPrintOffsetDb;
        applyTrackPrintToEq();
    }
}

void CaliberV2AudioProcessor::captureBaseEqGains()
{
    for (int i = 0; i < kNumEqBands; ++i)
    {
        const juce::String num(i + 1);
        if (auto* raw = apvts.getRawParameterValue(("eqB" + num + "Gain").toRawUTF8()))
            basePresetEqGainDb[static_cast<size_t>(i)] = raw->load();
    }
}

void CaliberV2AudioProcessor::applyTrackPrintToEq()
{
    const bool useLive = liveAutoEnabled.load();
    const bool useActiveScan = scanActiveEnabled.load() && trackPrintValid.load();
    if (!useLive && !trackPrintValid.load()) return;

    int v2Mode = 0;
    if (auto* rawMode = apvts.getRawParameterValue(calibre::v2::params::kMatchModeId))
        v2Mode = static_cast<int>(std::lround(rawMode->load()));

    setParameterValue("eqEnabled", 1.0f);

    std::array<float, 8> raw;
    for (size_t b = 0; b < 8; ++b)
        raw[b] = (useLive || useActiveScan) ? liveSmoothOffsetDb[b] : trackPrintOffsetDb[b];

    std::array<float, 8> smoothed;
    smoothed[0] = (raw[0] + raw[0] + raw[1]) / 3.0f;
    for (size_t b = 1; b < 7; ++b)
        smoothed[b] = (raw[b - 1] + raw[b] + raw[b + 1]) / 3.0f;
    smoothed[7] = (raw[6] + raw[7] + raw[7]) / 3.0f;

    const std::array<float, 7> mappedDb {{
        0.5f * (smoothed[0] + smoothed[1]),
        smoothed[2],
        smoothed[3],
        smoothed[4],
        smoothed[5],
        smoothed[6],
        smoothed[7]
    }};

    const std::array<float, 7> targetFreqs {{ 45.0f, 150.0f, 400.0f, 1000.0f, 3000.0f, 8000.0f, 16000.0f }};
    const float amt = juce::jlimit(0.0f, 1.0f, trackPrintMatchAmt.load());
    const float overlapComp = 0.78f;
    const bool useDynBias = (v2Mode == 1);

    for (int i = 0; i < kNumEqBands; ++i)
    {
        const size_t idx = static_cast<size_t>(i);
        setParameterValue(eqParamId(i, "On"), 1.0f);
        if (activePresetIndex.load() < 0)
            setParameterValue(eqParamId(i, "Freq"), targetFreqs[idx]);

        const float offsetDb = mappedDb[idx] * amt * overlapComp;
        const float baseDb   = basePresetEqGainDb[idx];

        const float targetGain = juce::jlimit(-12.0f, 12.0f,
            useDynBias ? (baseDb + offsetDb * 0.40f) : (baseDb + offsetDb));
        if (auto* rawGain = apvts.getRawParameterValue(eqParamId(i, "Gain")))
            if (std::abs(rawGain->load() - targetGain) > 0.05f)
                setParameterValue(eqParamId(i, "Gain"), targetGain);

        if (useDynBias)
        {
            const float targetDyn = juce::jlimit(-12.0f, 12.0f, offsetDb * 0.60f);
            if (auto* rawDyn = apvts.getRawParameterValue(eqParamId(i, "Dyn")))
                if (std::abs(rawDyn->load() - targetDyn) > 0.05f)
                    setParameterValue(eqParamId(i, "Dyn"), targetDyn);
        }
        else if (!useLive)
        {
            if (auto* rawDyn = apvts.getRawParameterValue(eqParamId(i, "Dyn")))
                if (std::abs(rawDyn->load()) > 0.05f)
                    setParameterValue(eqParamId(i, "Dyn"), 0.0f);
        }
    }
}

bool CaliberV2AudioProcessor::saveTrackPrintToFile(const juce::File& file) const
{
    if (!trackPrintValid.load()) return false;
    juce::XmlElement root("TrackPrint");
    root.setAttribute("version", 2);
    for (size_t b = 0; b < 8; ++b)
    {
        root.setAttribute("b" + juce::String(static_cast<int>(b)), static_cast<double>(trackPrintOffsetDb[b]));
        root.setAttribute("m" + juce::String(static_cast<int>(b)), static_cast<double>(trackPrintMixNorm[b]));
    }
    return root.writeTo(file);
}

bool CaliberV2AudioProcessor::loadTrackPrintFromFile(const juce::File& file)
{
    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr || !xml->hasTagName("TrackPrint")) return false;

    const int rawZ = tonalZoneIndex.load();
    const bool hasZone = (rawZ >= 1 && rawZ <= kNumTonalZones);
    float refMean = 0.0f;
    if (hasZone)
    {
        for (size_t b = 0; b < 8; ++b) refMean += kTonalZones[static_cast<size_t>(rawZ - 1)].db[b];
        refMean /= 8.0f;
    }

    const bool hasMixNorm = xml->hasAttribute("m0");
    for (size_t b = 0; b < 8; ++b)
    {
        const juce::String idxStr(static_cast<int>(b));
        const float off = static_cast<float>(xml->getDoubleAttribute("b" + idxStr, 0.0));
        trackPrintOffsetDb[b] = juce::jlimit(-4.5f, 4.5f, off);
        if (hasMixNorm)
            trackPrintMixNorm[b] = static_cast<float>(xml->getDoubleAttribute("m" + idxStr, 0.0));
        else
            trackPrintMixNorm[b] = (hasZone ? (kTonalZones[static_cast<size_t>(rawZ - 1)].db[b] - refMean) : 0.0f) - trackPrintOffsetDb[b];
    }
    liveSmoothOffsetDb = trackPrintOffsetDb;
    trackPrintValid.store(true);
    scanActiveEnabled.store(true);
    applyTrackPrintToEq();
    return true;
}

static thread_local bool gInOfflineExportThread = false;

void CaliberV2AudioProcessor::processBlockCore(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    if (isExportingOffline.load() && !gInOfflineExportThread)
    {
        buffer.clear();
        return;
    }

    juce::ScopedNoDenormals noDenormals;
    const int numChannels = buffer.getNumChannels();
    const int totalSamples = buffer.getNumSamples();
    if (numChannels < 2 || totalSamples <= 0)
    {
        if (numChannels == 1 && totalSamples > 0)
        {
            auto* ch0 = buffer.getWritePointer(0);
            for (int i = 0; i < totalSamples; ++i)
                if (!std::isfinite(ch0[i])) ch0[i] = 0.0f;
        }
        return;
    }
    if (!dspPrepared.load(std::memory_order_acquire)
        || chunkWorkBuffer.getNumChannels() < 2 || chunkWorkBuffer.getNumSamples() < 1)
    {
        prepareToPlay(currentSampleRate.load() > 1000.0 ? currentSampleRate.load() : 48000.0,
                      std::max(512, totalSamples));
    }
    if (getTotalNumInputChannels() == 1 && numChannels >= 2)
        buffer.copyFrom(1, 0, buffer, 0, 0, totalSamples);
    for (int ch = 2; ch < numChannels; ++ch)
        buffer.clear(ch, 0, totalSamples);

    if (resetMetersFlag.exchange(false))
    {
        lufsBlocks.fill(0.0);
        gatedBlockEnergies.clear();
        lufsBlockCursor = 0;
        lufsBlocksFilled = 0;
        lufsHopAccum = 0.0;
        lufsHopSamples = 0;
        runningTruePeakMax = -96.0f;
        runningClipCount = 0;
        smoothPeakL = -96.0f;
        smoothPeakR = -96.0f;
    }

    const bool playRef = !isExportingOffline.load() && auditionPlaying.load();
    const bool liveIn  = liveInputEnabled.load();
    if (wrapperType == wrapperType_Standalone && !playRef && !liveIn && !isExportingOffline.load())
        buffer.clear();

    {
        auto* inL = buffer.getWritePointer(0);
        auto* inR = buffer.getWritePointer(1);
        for (int i = 0; i < totalSamples; ++i)
        {
            if (!std::isfinite(inL[i])) inL[i] = 0.0f;
            if (!std::isfinite(inR[i])) inR[i] = 0.0f;
        }
    }

    if (playRef)
    {
        const juce::SpinLock::ScopedTryLockType sl(refBufferLock);
        if (sl.isLocked() && referenceBuffer.getNumSamples() > 1)
        {
            const int refLen = referenceBuffer.getNumSamples();
            const double hostSr = currentSampleRate.load() > 1000.0 ? currentSampleRate.load() : 48000.0;
            const double stepRatio = referenceSampleRate / hostSr;
            const auto* refL = referenceBuffer.getReadPointer(0);
            const auto* refR = referenceBuffer.getReadPointer(1);
            auto* dstL = buffer.getWritePointer(0);
            auto* dstR = buffer.getWritePointer(1);
            const double pi = juce::MathConstants<double>::pi;

            for (int i = 0; i < totalSamples; ++i)
            {
                const int center = static_cast<int>(std::floor(referenceReadPos));
                const double frac = referenceReadPos - static_cast<double>(center);
                if (std::abs(frac) < 1e-7)
                {
                    const int idx = ((center % refLen) + refLen) % refLen;
                    dstL[i] = refL[idx];
                    dstR[i] = refR[idx];
                }
                else
                {
                    double accL = 0.0, accR = 0.0, wSum = 0.0;
                    for (int tap = -3; tap <= 4; ++tap)
                    {
                        const double x = frac - static_cast<double>(tap);
                        const double pix = pi * x;
                        const double w = (std::abs(pix) < 1e-9) ? 1.0 : ((std::sin(pix) / pix) * (std::sin(pix * 0.25) / (pix * 0.25)));
                        const int sIdx = (((center + tap) % refLen) + refLen) % refLen;
                        accL += w * static_cast<double>(refL[sIdx]);
                        accR += w * static_cast<double>(refR[sIdx]);
                        wSum += w;
                    }
                    const double invW = std::abs(wSum) > 1e-9 ? (1.0 / wSum) : 1.0;
                    dstL[i] = static_cast<float>(accL * invW);
                    dstR[i] = static_cast<float>(accR * invW);
                }
                referenceReadPos += stepRatio;
                if (referenceReadPos >= static_cast<double>(refLen))
                    referenceReadPos = std::fmod(referenceReadPos, static_cast<double>(refLen));
            }
            atomicRefReadPos.store(referenceReadPos, std::memory_order_relaxed);
        }
    }

    const double sr = currentSampleRate.load() > 1000.0 ? currentSampleRate.load() : 48000.0;
    const bool refBypass = playRef && referenceListen.load();
    const bool bypassed  = refBypass || (apvts.getRawParameterValue("globalBypass")->load() > 0.5f);
    const bool autoGain  = apvts.getRawParameterValue("autoGainMatch")->load() > 0.5f;
    const bool deltaSolo = apvts.getRawParameterValue("deltaSolo")->load() > 0.5f;
    const bool laEnabled = apvts.getRawParameterValue("limLookahead")->load() > 0.5f;

    const bool satOnLat = !bypassed && (apvts.getRawParameterValue("satEnabled")->load() > 0.5f);
    const bool limOnLat = !bypassed && (apvts.getRawParameterValue("limEnabled")->load() > 0.5f);
    const int satLatSamples = satOnLat ? static_cast<int>(std::round(satOversampling.getLatencyInSamples())) : 0;
    const int limLatSamples = limOnLat ? (static_cast<int>(std::round(limOversampling.getLatencyInSamples())) + (laEnabled ? (limDelaySamples / 4) : 0)) : 0;
    const int desiredLatency = satLatSamples + limLatSamples;
    if (getLatencySamples() != desiredLatency)
        setLatencySamples(desiredLatency);

    float compGrBlockMin = 0.0f;
    float limGrBlockMin  = 0.0f;
    float peakL = 0.0f, peakR = 0.0f;
    float tpL = 0.0f, tpR = 0.0f;
    double sumSqL = 0.0, sumSqR = 0.0, dotLR = 0.0;
    int wPos = scopeWritePos.load(std::memory_order_relaxed);

    const int maxChunk = std::max(1, std::min({ maxPreparedBlockSize,
                                                chunkWorkBuffer.getNumSamples(),
                                                dryScratchBuffer.getNumSamples(),
                                                preBypassBuffer.getNumSamples() }));

    for (int baseOffset = 0; baseOffset < totalSamples; baseOffset += maxChunk)
    {
        const int numSamples = std::min(maxChunk, totalSamples - baseOffset);
        updateFilters();

        chunkWorkBuffer.copyFrom(0, 0, buffer, 0, baseOffset, numSamples);
        chunkWorkBuffer.copyFrom(1, 0, buffer, 1, baseOffset, numSamples);

        const float inGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("inGain")->load());
        const float polarity = apvts.getRawParameterValue("phaseInvert")->load() > 0.5f ? -1.0f : 1.0f;
        const bool monoCheck = apvts.getRawParameterValue("monoCheck")->load() > 0.5f;
        const bool swapLR = apvts.getRawParameterValue("swapLR")->load() > 0.5f;

        {
            auto* l = chunkWorkBuffer.getWritePointer(0);
            auto* r = chunkWorkBuffer.getWritePointer(1);
            const float g = inGain * polarity;
            for (int i = 0; i < numSamples; ++i)
            {
                float sl = l[i] * g;
                float srSample = r[i] * g;
                if (monoCheck) { const float m = 0.5f * (sl + srSample); sl = m; srSample = m; }
                else if (swapLR) { std::swap(sl, srSample); }
                l[i] = sl; r[i] = srSample;
            }
        }

        preBypassBuffer.copyFrom(0, 0, chunkWorkBuffer, 0, 0, numSamples);
        preBypassBuffer.copyFrom(1, 0, chunkWorkBuffer, 1, 0, numSamples);
        {
            const float* prePtrs[2] = { preBypassBuffer.getReadPointer(0), preBypassBuffer.getReadPointer(1) };
            juce::AudioBuffer<float> preView(const_cast<float**>(prePtrs), 2, numSamples);
            scanWorker.pushAudioSamples(preView);
        }



        if (!bypassed)
        {
            float* chunkChs[2] = { chunkWorkBuffer.getWritePointer(0), chunkWorkBuffer.getWritePointer(1) };
            juce::dsp::AudioBlock<float> block(chunkChs, 2, static_cast<size_t>(numSamples));

            // 01. 64-Bit 7-Band Parametric EQ + Sub HPF (Zero-Alloc RBJ)
            const int soloBand = static_cast<int>(apvts.getRawParameterValue("eqSoloBand")->load());
            if (soloBand >= 1 && soloBand <= 8 && apvts.getRawParameterValue("eqEnabled")->load() > 0.5f)
            {
                const float nyq = static_cast<float>(sr * 0.47);
                float sFreq = 1000.0f, sQ = 2.0f;
                int sMs = 0;
                if (soloBand == 1) { sFreq = juce::jlimit(20.0f, nyq, apvts.getRawParameterValue("hpFreq")->load()); sQ = 0.70710678f; }
                else
                {
                    const int bIdx = soloBand - 2;
                    sFreq = juce::jlimit(20.0f, nyq, apvts.getRawParameterValue(eqParamId(bIdx, "Freq"))->load());
                    sQ    = std::max(0.7f, apvts.getRawParameterValue(eqParamId(bIdx, "Q"))->load());
                    sMs   = static_cast<int>(apvts.getRawParameterValue(eqParamId(bIdx, "Ms"))->load());
                }
                if (soloBand != lastSoloBand || std::abs(sFreq - lastSoloFreq) > 0.05f || std::abs(sQ - lastSoloQ) > 0.005f)
                {
                    if (soloBand == 1) eqSoloFilter64.setHighPass64(sr, static_cast<double>(sFreq), static_cast<double>(sQ));
                    else               eqSoloFilter64.setBandPass64(sr, static_cast<double>(sFreq), static_cast<double>(sQ));
                    lastSoloBand = soloBand; lastSoloFreq = sFreq; lastSoloQ = sQ;
                }
                auto* l = chunkWorkBuffer.getWritePointer(0);
                auto* r = chunkWorkBuffer.getWritePointer(1);
                for (int i = 0; i < numSamples; ++i)
                {
                    if (sMs == 0) eqSoloFilter64.processStereo(l[i], r[i]);
                    else
                    {
                        float mid = 0.5f * (l[i] + r[i]), side = 0.5f * (l[i] - r[i]);
                        if (sMs == 1) { mid = eqSoloFilter64.processMono(mid); side = 0.0f; }
                        else          { side = eqSoloFilter64.processMono(side); mid = 0.0f; }
                        l[i] = mid + side; r[i] = mid - side;
                    }
                }
            }
            else if (apvts.getRawParameterValue("eqEnabled")->load() > 0.5f)
            {
                auto* l = chunkWorkBuffer.getWritePointer(0);
                auto* r = chunkWorkBuffer.getWritePointer(1);
                if (apvts.getRawParameterValue("hpEnabled")->load() > 0.5f)
                    for (int i = 0; i < numSamples; ++i) eqHp64.processStereo(l[i], r[i]);

                const float dynAtt = std::exp(-1.0f / static_cast<float>(sr * 0.015));
                const float dynRel = std::exp(-1.0f / static_cast<float>(sr * 0.140));
                for (int b = 0; b < kNumEqBands; ++b)
                {
                    const auto idx = static_cast<size_t>(b);
                    if (apvts.getRawParameterValue(eqParamId(b, "On"))->load() <= 0.5f) continue;
                    const float dynAmt = apvts.getRawParameterValue(eqParamId(b, "Dyn"))->load();
                    if (std::abs(dynAmt) > 0.05f)
                    {
                        for (int i = 0; i < numSamples; ++i)
                        {
                            const float det = std::abs(eqDynDet64[idx].processMono(0.5f * (l[i] + r[i])));
                            const float dDb = juce::Decibels::gainToDecibels(det, -96.0f);
                            eqDynEnvDb[idx] = (dDb > eqDynEnvDb[idx]) ? (dynAtt * eqDynEnvDb[idx] + (1.0f - dynAtt) * dDb)
                                                                    : (dynRel * eqDynEnvDb[idx] + (1.0f - dynRel) * dDb);
                        }
                    }
                    const int msMode = static_cast<int>(apvts.getRawParameterValue(eqParamId(b, "Ms"))->load());
                    if (msMode == 0)
                        for (int i = 0; i < numSamples; ++i) eqBands64[idx].processStereo(l[i], r[i]);
                    else
                    {
                        for (int i = 0; i < numSamples; ++i)
                        {
                            float mid = 0.5f * (l[i] + r[i]), side = 0.5f * (l[i] - r[i]);
                            if (msMode == 1) mid  = eqMidBands64[idx].processMono(mid);
                            else             side = eqSideBands64[idx].processMono(side);
                            l[i] = mid + side; r[i] = mid - side;
                        }
                    }
                }
            }

            // 02. Stereo-Linked Soft-Knee VCA Bus Compressor
            if (apvts.getRawParameterValue("compEnabled")->load() > 0.5f)
            {
                const float threshDb = apvts.getRawParameterValue("compThresh")->load();
                const float ratio    = std::max(1.0f, apvts.getRawParameterValue("compRatio")->load());
                const float attMs    = std::max(0.5f, apvts.getRawParameterValue("compAttack")->load());
                const float relMs    = std::max(20.0f, apvts.getRawParameterValue("compRelease")->load());
                const bool  autoRel  = apvts.getRawParameterValue("compAutoRel")->load() > 0.5f;
                const float linkAmt  = juce::jlimit(0.0f, 1.0f, apvts.getRawParameterValue("compLink")->load() * 0.01f);
                const float kneeDb   = std::max(0.0f, apvts.getRawParameterValue("compKnee")->load());
                const float makeup   = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("compMakeup")->load());
                const float wet      = apvts.getRawParameterValue("compMix")->load() * 0.01f;
                const float dry      = 1.0f - wet;

                const float attCoeff     = std::exp(-1.0f / static_cast<float>(sr * (attMs * 0.001)));
                const float slowRelCoeff = std::exp(-1.0f / static_cast<float>(sr * (relMs * 0.001)));
                const float fastRelCoeff = std::exp(-1.0f / static_cast<float>(sr * 0.045));
                const float halfKnee     = kneeDb * 0.5f;

                auto* l = chunkWorkBuffer.getWritePointer(0);
                auto* r = chunkWorkBuffer.getWritePointer(1);
                auto calcGrDb = [threshDb, ratio, kneeDb, halfKnee](float envDb) -> float
                {
                    const float overDb = envDb - threshDb;
                    if (kneeDb > 0.01f && overDb > -halfKnee && overDb < halfKnee)
                    { const float x = overDb + halfKnee; return -((1.0f - 1.0f / ratio) * (x * x)) / (2.0f * kneeDb); }
                    if (overDb >= halfKnee) return -(overDb * (1.0f - 1.0f / ratio));
                    return 0.0f;
                };
                auto stepEnv = [attCoeff, slowRelCoeff, fastRelCoeff, autoRel, threshDb](float inDb, float& env, float& fastEnv)
                {
                    if (inDb > env) { env = attCoeff * env + (1.0f - attCoeff) * inDb; fastEnv = attCoeff * fastEnv + (1.0f - attCoeff) * inDb; }
                    else
                    {
                        fastEnv = fastRelCoeff * fastEnv + (1.0f - fastRelCoeff) * inDb;
                        env     = slowRelCoeff * env     + (1.0f - slowRelCoeff) * inDb;
                        if (autoRel)
                        {
                            const float crestOver = juce::jlimit(0.0f, 1.0f, (fastEnv - threshDb) / 12.0f);
                            env = (1.0f - (0.25f + 0.35f * crestOver)) * env + (0.25f + 0.35f * crestOver) * fastEnv;
                        }
                    }
                };
                for (int i = 0; i < numSamples; ++i)
                {
                    float scL = l[i], scR = r[i];
                    compScHp64.processStereo(scL, scR);
                    const float absL = std::abs(scL), absR = std::abs(scR), maxLR = std::max(absL, absR);
                    stepEnv(juce::Decibels::gainToDecibels(absL + (maxLR - absL) * linkAmt, -96.0f), compEnvDb,  compFastEnvDb);
                    stepEnv(juce::Decibels::gainToDecibels(absR + (maxLR - absR) * linkAmt, -96.0f), compEnvDbR, compFastEnvDbR);
                    const float grDbL = calcGrDb(compEnvDb), grDbR = calcGrDb(compEnvDbR);
                    compGrBlockMin = std::min(compGrBlockMin, std::min(grDbL, grDbR));
                    l[i] = l[i] * dry + (l[i] * juce::Decibels::decibelsToGain(grDbL) * makeup) * wet;
                    r[i] = r[i] * dry + (r[i] * juce::Decibels::decibelsToGain(grDbR) * makeup) * wet;
                }
            }

            // 03. 4x Oversampled Harmonic Exciter + Zero-Alloc 64-Bit Tone Filter
            if (apvts.getRawParameterValue("satEnabled")->load() > 0.5f)
            {
                const int mode = static_cast<int>(apvts.getRawParameterValue("satMode")->load());
                const float driveNorm = apvts.getRawParameterValue("satDrive")->load() * 0.01f;
                const float wet = apvts.getRawParameterValue("satMix")->load() * 0.01f;
                const float dry = 1.0f - wet;

                dryScratchBuffer.copyFrom(0, 0, chunkWorkBuffer, 0, 0, numSamples);
                dryScratchBuffer.copyFrom(1, 0, chunkWorkBuffer, 1, 0, numSamples);

                auto osBlock = satOversampling.processSamplesUp(block);
                const size_t osSamples = osBlock.getNumSamples();
                for (size_t ch = 0; ch < osBlock.getNumChannels(); ++ch)
                {
                    auto* ptr = osBlock.getChannelPointer(ch);
                    for (size_t i = 0; i < osSamples; ++i)
                        ptr[i] = applySaturationSample(ptr[i], mode, driveNorm);
                }
                satOversampling.processSamplesDown(block);

                auto* dstL = chunkWorkBuffer.getWritePointer(0);
                auto* dstR = chunkWorkBuffer.getWritePointer(1);
                const auto* srcDryL = dryScratchBuffer.getReadPointer(0);
                const auto* srcDryR = dryScratchBuffer.getReadPointer(1);
                const float satAutoGain = 1.0f / (1.0f + driveNorm * 0.45f);
                const int satOsDelay = juce::jlimit(0, kMaxSatLatSamples - 1, static_cast<int>(std::round(satOversampling.getLatencyInSamples())));
                for (int i = 0; i < numSamples; ++i)
                {
                    satTone64.processStereo(dstL[i], dstR[i]);
                    float alignedDryL = srcDryL[i];
                    float alignedDryR = srcDryR[i];
                    if (satOsDelay > 0)
                    {
                        const int rPos = (satDryDelayPos - satOsDelay + kMaxSatLatSamples) % kMaxSatLatSamples;
                        alignedDryL = satDryDelayL[static_cast<size_t>(rPos)];
                        alignedDryR = satDryDelayR[static_cast<size_t>(rPos)];
                        satDryDelayL[static_cast<size_t>(satDryDelayPos)] = srcDryL[i];
                        satDryDelayR[static_cast<size_t>(satDryDelayPos)] = srcDryR[i];
                        satDryDelayPos = (satDryDelayPos + 1) % kMaxSatLatSamples;
                    }
                    dstL[i] = alignedDryL * dry + (dstL[i] * satAutoGain) * wet;
                    dstR[i] = alignedDryR * dry + (dstR[i] * satAutoGain) * wet;
                }
            }

            // 04. M/S Stereo Imager + Mono Maker (Persistent Crossover & Correlation State)
            if (apvts.getRawParameterValue("imgEnabled")->load() > 0.5f)
            {
                const float width = apvts.getRawParameterValue("imgWidth")->load() * 0.01f;
                const bool mmOn   = apvts.getRawParameterValue("monoMakerOn")->load() > 0.5f;
                auto* l = chunkWorkBuffer.getWritePointer(0);
                auto* r = chunkWorkBuffer.getWritePointer(1);

                const float splitCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * std::min(2200.0f, static_cast<float>(sr * 0.42)) / static_cast<float>(sr));
                const float envFastC   = std::exp(-1.0f / (static_cast<float>(sr) * 0.004f));
                const float envSlowC   = std::exp(-1.0f / (static_cast<float>(sr) * 0.045f));
                const float corrCoeff  = std::exp(-1.0f / (static_cast<float>(sr) * 0.010f));

                for (int i = 0; i < numSamples; ++i)
                {
                    const float mid = 0.5f * (l[i] + r[i]);
                    float side = 0.5f * (l[i] - r[i]);
                    if (mmOn) side = sideMonoMaker64.processMono(side);
                    side = sideAirTilt64.processMono(side);

                    const float absMid = std::abs(mid);
                    imgMidFast = envFastC * imgMidFast + (1.0f - envFastC) * absMid;
                    imgMidSlow = envSlowC * imgMidSlow + (1.0f - envSlowC) * absMid;
                    const float transient = juce::jlimit(0.0f, 1.0f, (imgMidFast - imgMidSlow) * 5.0f);
                    const float dynWidth  = (width > 1.0f) ? (1.0f + (width - 1.0f) * (1.0f - transient * 0.20f)) : width;

                    imgSideLowState = splitCoeff * imgSideLowState + (1.0f - splitCoeff) * side;
                    const float sideHigh = side - imgSideLowState;
                    const float highBoost = (dynWidth > 1.0f) ? (dynWidth + (dynWidth - 1.0f) * 0.65f) : dynWidth;
                    const float sideAirDrive = (dynWidth > 1.0f) ? std::tanh(sideHigh * (1.0f + (dynWidth - 1.0f) * 0.8f)) : sideHigh;
                    const float shapedSide = imgSideLowState * dynWidth + sideAirDrive * highBoost;

                    float outL = mid + shapedSide, outR = mid - shapedSide;
                    imgCorrLR = corrCoeff * imgCorrLR + (1.0f - corrCoeff) * (outL * outR);
                    imgCorrLL = corrCoeff * imgCorrLL + (1.0f - corrCoeff) * (outL * outL);
                    imgCorrRR = corrCoeff * imgCorrRR + (1.0f - corrCoeff) * (outR * outR);
                    const float corr = imgCorrLR / std::sqrt(std::max(1e-12f, imgCorrLL * imgCorrRR));
                    if (corr < 0.15f && width > 1.0f)
                    {
                        const float guard = juce::jlimit(0.65f, 1.0f, 1.0f - (0.15f - corr) * 0.4f);
                        outL = mid + shapedSide * guard; outR = mid - shapedSide * guard;
                    }
                    l[i] = outL; r[i] = outR;
                }
            }

            // 05. 4x Oversampled 3.0 ms Lookahead True-Peak Brickwall Maximizer (O(1) Deque)
            if (apvts.getRawParameterValue("limEnabled")->load() > 0.5f)
            {
                const float driveGain  = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("limDrive")->load());
                const float ceilingDb  = apvts.getRawParameterValue("limCeiling")->load();
                const float ceilingLin = juce::Decibels::decibelsToGain(ceilingDb);
                const float threshLin  = juce::Decibels::decibelsToGain(std::max(-24.0f, ceilingDb - 0.15f));
                const float relMs      = std::max(10.0f, apvts.getRawParameterValue("limRelease")->load());
                const double osSr      = sr * 4.0;
                const float relCoeff   = std::exp(-1.0f / static_cast<float>(osSr * (relMs * 0.001)));
                const float attCoeff   = laEnabled ? std::exp(-1.0f / std::max(1.0f, static_cast<float>(limDelaySamples) * 0.25f)) : 0.0f;

                auto osBlock = limOversampling.processSamplesUp(block);
                const size_t osSamples = osBlock.getNumSamples();
                auto* osL = osBlock.getChannelPointer(0);
                auto* osR = osBlock.getChannelPointer(1);

                for (size_t i = 0; i < osSamples; ++i)
                {
                    auto softClip = [threshLin, ceilingLin](float x) -> float
                    {
                        const float ax = std::abs(x);
                        if (ax <= threshLin) return x;
                        const float span = std::max(1e-5f, ceilingLin - threshLin);
                        const float over = (ax - threshLin) / std::max(threshLin, 1e-4f);
                        const float shaped = threshLin + span * std::tanh(over);
                        return (x >= 0.0f) ? shaped : -shaped;
                    };
                    const float inL = softClip(osL[i] * driveGain);
                    const float inR = softClip(osR[i] * driveGain);

                    float procL = inL, procR = inR;
                    const float curPeak = std::max(std::abs(inL), std::abs(inR));
                    float peak = curPeak;

                    if (laEnabled && limDelaySamples > 1)
                    {
                        const size_t dIdx = static_cast<size_t>(limDelayPos);
                        procL = limDelayL[dIdx]; procR = limDelayR[dIdx];
                        limDelayL[dIdx] = inL; limDelayR[dIdx] = inR;
                        limDelayPos = (limDelayPos + 1) % limDelaySamples;

                        const uint64_t tick = ++limSampleTick;
                        const uint64_t windowSpan = static_cast<uint64_t>(limDelaySamples);
                        while (limDequeHead != limDequeTail && (tick - limPeakDequeIdx[static_cast<size_t>(limDequeHead)] >= windowSpan))
                            limDequeHead = (limDequeHead + 1) & kLookaheadDequeMask;
                        while (limDequeHead != limDequeTail)
                        {
                            const int backPos = (limDequeTail - 1) & kLookaheadDequeMask;
                            if (limPeakDequeVal[static_cast<size_t>(backPos)] <= curPeak) limDequeTail = backPos;
                            else break;
                        }
                        limPeakDequeIdx[static_cast<size_t>(limDequeTail)] = tick;
                        limPeakDequeVal[static_cast<size_t>(limDequeTail)] = curPeak;
                        limDequeTail = (limDequeTail + 1) & kLookaheadDequeMask;
                        peak = std::max(curPeak, limPeakDequeVal[static_cast<size_t>(limDequeHead)]);
                    }

                    const float desiredGain = (peak > threshLin) ? (threshLin / std::max(peak, 1e-6f)) : 1.0f;
                    const float delayedPeak = std::max(std::abs(procL), std::abs(procR));
                    const float delayedReqGain = (delayedPeak > threshLin) ? (threshLin / std::max(delayedPeak, 1e-6f)) : 1.0f;

                    if (desiredGain < limEnvGain)
                        limEnvGain = laEnabled ? std::min(attCoeff * limEnvGain + (1.0f - attCoeff) * desiredGain, delayedReqGain) : desiredGain;
                    else
                        limEnvGain = std::min(delayedReqGain, relCoeff * limEnvGain + (1.0f - relCoeff) * desiredGain);

                    const float grDb = juce::Decibels::gainToDecibels(limEnvGain, -48.0f);
                    if (grDb < limGrBlockMin) limGrBlockMin = grDb;

                    osL[i] = applyBrickwallSample(procL * limEnvGain, ceilingLin);
                    osR[i] = applyBrickwallSample(procR * limEnvGain, ceilingLin);
                }
                limOversampling.processSamplesDown(block);

                for (int ch = 0; ch < 2; ++ch)
                {
                    auto* data = block.getChannelPointer(static_cast<size_t>(ch));
                    for (int s = 0; s < numSamples; ++s)
                        data[s] = applyBrickwallSample(data[s], ceilingLin);
                }
            }
        }

        double blockPreSq = 0.0, blockPostSq = 0.0;
        {
            const auto* preL = preBypassBuffer.getReadPointer(0);
            const auto* preR = preBypassBuffer.getReadPointer(1);
            const auto* outL = chunkWorkBuffer.getReadPointer(0);
            const auto* outR = chunkWorkBuffer.getReadPointer(1);
            for (int i = 0; i < numSamples; ++i)
            {
                blockPreSq  += 0.5 * (static_cast<double>(preL[i]) * preL[i] + static_cast<double>(preR[i]) * preR[i]);
                blockPostSq += 0.5 * (static_cast<double>(outL[i]) * outL[i] + static_cast<double>(outR[i]) * outR[i]);
            }
        }
        const double agAlpha = std::exp(-static_cast<double>(numSamples) / (sr * 0.4));
        preEnergySmooth  = agAlpha * preEnergySmooth  + (1.0 - agAlpha) * (blockPreSq / numSamples);
        postEnergySmooth = agAlpha * postEnergySmooth + (1.0 - agAlpha) * (blockPostSq / numSamples);

        float targetAutoGainDb = 0.0f;
        if (preEnergySmooth > 1e-7 && postEnergySmooth > 1e-7 && !bypassed)
            targetAutoGainDb = juce::jlimit(-18.0f, 12.0f, static_cast<float>(10.0 * std::log10(std::max(1e-12, preEnergySmooth) / std::max(1e-12, postEnergySmooth))));
        const float agDbCoeff = std::exp(-static_cast<float>(numSamples) / static_cast<float>(sr * 0.12));
        autoGainSmoothDb = agDbCoeff * autoGainSmoothDb + (1.0f - agDbCoeff) * targetAutoGainDb;
        meterAutoGainDb.store(autoGainSmoothDb);

        const float dimOffset = apvts.getRawParameterValue("dimEnabled")->load() > 0.5f ? -12.0f : 0.0f;
        const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("outGain")->load() + dimOffset + (autoGain ? autoGainSmoothDb : 0.0f));
        chunkWorkBuffer.applyGain(outGain);

        if (deltaSolo && !bypassed)
        {
            const auto* preL = preBypassBuffer.getReadPointer(0);
            const auto* preR = preBypassBuffer.getReadPointer(1);
            auto* outL = chunkWorkBuffer.getWritePointer(0);
            auto* outR = chunkWorkBuffer.getWritePointer(1);
            for (int i = 0; i < numSamples; ++i) { outL[i] -= preL[i]; outR[i] -= preR[i]; }
        }

        {
            const double dcCoeff = std::exp(-juce::MathConstants<double>::twoPi * 25.0 / sr);
            auto* outL = chunkWorkBuffer.getWritePointer(0);
            auto* outR = chunkWorkBuffer.getWritePointer(1);
            for (int i = 0; i < numSamples; ++i)
            {
                const double xL = static_cast<double>(outL[i]); dcR_yL = xL - dcR_xL + dcCoeff * dcR_yL; dcR_xL = xL; outL[i] = static_cast<float>(dcR_yL);
                const double xR = static_cast<double>(outR[i]); dcR_yR = xR - dcR_xR + dcCoeff * dcR_yR; dcR_xR = xR; outR[i] = static_cast<float>(dcR_yR);
            }
        }

        if (trackPrintScanning.load())
        {
            const int scanMode = trackPrintScanMode.load();
            const double scanSec = (scanMode == 1) ? 12.0 : 6.0;
            const int targetSamples = (scanMode == 2) ? std::numeric_limits<int>::max() : static_cast<int>(sr * scanSec);
            const auto* scanL = preBypassBuffer.getReadPointer(0);
            const auto* scanR = preBypassBuffer.getReadPointer(1);
            for (int i = 0; i < numSamples; ++i)
            {
                const float mono = 0.5f * (scanL[i] + scanR[i]);
                if (std::abs(mono) > 0.0012f)
                {
                    for (size_t b = 0; b < 8; ++b) tpBandSum[b] += static_cast<double>(std::abs(tpBandPass[b].processSample(mono)));
                    tpSumSqL += static_cast<double>(scanL[i] * scanL[i]); tpSumSqR += static_cast<double>(scanR[i] * scanR[i]);
                    tpSumLR  += static_cast<double>(scanL[i] * scanR[i]);
                    tpMidSq  += static_cast<double>(mono * mono); tpSideSq += static_cast<double>((0.5f * (scanL[i] - scanR[i])) * (0.5f * (scanL[i] - scanR[i])));
                    tpPeakLin = std::max(tpPeakLin, std::max(std::abs(scanL[i]), std::abs(scanR[i])));
                    ++tpSamplesAccum;
                }
            }
            trackPrintProgress.store(scanMode == 2 ? (static_cast<float>(tpSamplesAccum) / static_cast<float>(sr))
                                                   : juce::jlimit(0.0f, 1.0f, static_cast<float>(tpSamplesAccum) / static_cast<float>(std::max(1, targetSamples))));
            if (scanMode != 2 && tpSamplesAccum >= targetSamples)
            {
                std::array<float, 8> avgDb {{ 0.0f }}; float meanDb = 0.0f;
                for (size_t b = 0; b < 8; ++b) { avgDb[b] = static_cast<float>(20.0 * std::log10(std::max(1e-6, tpBandSum[b] / static_cast<double>(std::max(1, tpSamplesAccum))))); meanDb += avgDb[b]; }
                meanDb /= 8.0f;
                const int rawZ = tonalZoneIndex.load();
                const bool hasZone = (rawZ >= 1 && rawZ <= kNumTonalZones);
                float refMean = 0.0f;
                if (hasZone) { for (size_t b = 0; b < 8; ++b) refMean += kTonalZones[static_cast<size_t>(rawZ - 1)].db[b]; refMean /= 8.0f; }
                for (size_t b = 0; b < 8; ++b)
                {
                    const float refNorm = hasZone ? (kTonalZones[static_cast<size_t>(rawZ - 1)].db[b] - refMean) : 0.0f;
                    trackPrintMixNorm[b] = avgDb[b] - meanDb;
                    trackPrintOffsetDb[b] = juce::jlimit(-4.5f, 4.5f, refNorm - trackPrintMixNorm[b]);
                }
                liveSmoothOffsetDb = trackPrintOffsetDb;
                trackPrintValid.store(true);
                trackPrintScanning.store(false);
                scanActiveEnabled.store(true);
                if (gInOfflineExportThread) applyTrackPrintToEq();
                else pendingTrackPrintApply.store(true);
            }
        }

        if (liveAutoEnabled.load() && !trackPrintScanning.load())
        {
            if (std::abs(sr - lastLiveSr) > 1.0)
            {
                lastLiveSr = sr;
                const float nyqSafe = static_cast<float>(sr * 0.45);
                for (size_t b = 0; b < 8; ++b)
                {
                    liveBandPass[b].coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, juce::jlimit(20.0f, nyqSafe, kTonalZoneFreqs[b]), 1.8f);
                    liveBandPass[b].reset(); liveBandSum[b] = 0.0;
                }
                liveSamplesAccum = 0; liveSumSqL = liveSumSqR = liveSumLR = liveMidSq = liveSideSq = 0.0; livePeakLin = 0.0f;
            }
            const int updateSamples = static_cast<int>(sr * 0.25);
            const auto* lPtr = preBypassBuffer.getReadPointer(0);
            const auto* rPtr = preBypassBuffer.getReadPointer(1);
            for (int i = 0; i < numSamples; ++i)
            {
                const float mono = 0.5f * (lPtr[i] + rPtr[i]);
                if (std::abs(mono) > 0.0012f)
                {
                    for (size_t b = 0; b < 8; ++b) liveBandSum[b] += static_cast<double>(std::abs(liveBandPass[b].processSample(mono)));
                    liveSumSqL += static_cast<double>(lPtr[i] * lPtr[i]); liveSumSqR += static_cast<double>(rPtr[i] * rPtr[i]);
                    liveSumLR  += static_cast<double>(lPtr[i] * rPtr[i]);
                    liveMidSq  += static_cast<double>(mono * mono); liveSideSq += static_cast<double>((0.5f * (lPtr[i] - rPtr[i])) * (0.5f * (lPtr[i] - rPtr[i])));
                    livePeakLin = std::max(livePeakLin, std::max(std::abs(lPtr[i]), std::abs(rPtr[i])));
                    ++liveSamplesAccum;
                }
            }
            if (liveSamplesAccum >= updateSamples)
            {
                const double invN = 1.0 / static_cast<double>(liveSamplesAccum);
                const float amt = juce::jlimit(0.0f, 1.0f, trackPrintMatchAmt.load()), slew = 0.25f;
                std::array<float, 8> avgDb {{ 0.0f }}; float meanDb = 0.0f;
                for (size_t b = 0; b < 8; ++b) { avgDb[b] = static_cast<float>(20.0 * std::log10(std::max(1e-6, liveBandSum[b] * invN))); meanDb += avgDb[b]; }
                meanDb /= 8.0f;
                const int rawZ = tonalZoneIndex.load();
                const bool hasZone = (rawZ >= 1 && rawZ <= kNumTonalZones);
                float refMean = 0.0f;
                if (hasZone) { for (size_t b = 0; b < 8; ++b) refMean += kTonalZones[static_cast<size_t>(rawZ - 1)].db[b]; refMean /= 8.0f; }
                for (size_t b = 0; b < 8; ++b)
                {
                    const float refNorm = hasZone ? (kTonalZones[static_cast<size_t>(rawZ - 1)].db[b] - refMean) : 0.0f;
                    const float inputNorm = trackPrintValid.load() ? (0.70f * (avgDb[b] - meanDb) + 0.30f * trackPrintMixNorm[b]) : (avgDb[b] - meanDb);
                    liveSmoothOffsetDb[b] += (juce::jlimit(-4.5f, 4.5f, refNorm - inputNorm) - liveSmoothOffsetDb[b]) * slew;
                }
                if (gInOfflineExportThread) applyTrackPrintToEq();
                else pendingTrackPrintApply.store(true);

                const double rmsLin = std::sqrt(std::max(1e-12, 0.5 * (liveSumSqL + liveSumSqR) * invN));
                const float  rmsDb  = static_cast<float>(20.0 * std::log10(rmsLin));
                const float  peakDb = static_cast<float>(20.0 * std::log10(std::max(1e-6f, livePeakLin)));
                const float  crest  = juce::jlimit(3.0f, 24.0f, peakDb - rmsDb);
                const double midRms  = std::sqrt(std::max(1e-12, liveMidSq * invN));
                const double sideRms = std::sqrt(std::max(1e-12, liveSideSq * invN));
                const float  widthRatio = static_cast<float>(sideRms / midRms);
                const double corrDenom  = std::sqrt(std::max(1e-12, liveSumSqL * liveSumSqR));
                const float  corr       = juce::jlimit(-1.0f, 1.0f, static_cast<float>(liveSumLR / corrDenom));

                const float tCompThresh = juce::jlimit(-24.0f, -6.0f, rmsDb + 6.0f - (crest - 10.0f) * 0.40f * amt);
                const float tCompRatio  = juce::jlimit(1.5f, 3.5f, 2.0f + (crest - 11.0f) * 0.10f * amt);
                const float tCompMix    = juce::jlimit(25.0f, 100.0f, 65.0f + (crest - 10.0f) * 2.0f * amt);
                const float airDeficit  = 0.5f * (liveSmoothOffsetDb[6] + liveSmoothOffsetDb[7]);
                const float tSatDrive   = juce::jlimit(0.0f, 30.0f, (10.0f + std::max(0.0f, airDeficit) * 4.5f) * amt);
                const float tSatMix     = juce::jlimit(10.0f, 45.0f, (20.0f + std::max(0.0f, airDeficit) * 5.0f) * amt);
                float tWidth = 100.0f;
                if (corr > 0.35f && widthRatio < 0.45f)
                    tWidth = 100.0f + juce::jlimit(0.0f, 15.0f, (0.45f - widthRatio) * 60.0f * amt);
                else if (corr < 0.25f || widthRatio > 0.70f)
                    tWidth = 100.0f - juce::jlimit(0.0f, 15.0f, (widthRatio - 0.55f) * 40.0f * amt);
                const float tMonoHz   = (corr < 0.30f) ? 140.0f : 95.0f;
                const float tSideTilt = juce::jlimit(-1.5f, 2.0f, airDeficit * 0.35f * amt);
                const float headroom  = -peakDb;
                const float tLimDrive = juce::jlimit(0.0f, 7.5f, (std::max(0.0f, -9.5f - rmsDb) * 0.45f + std::max(0.0f, headroom) * 0.30f) * amt);

                liveSmoothCompThresh += (tCompThresh - liveSmoothCompThresh) * slew;
                liveSmoothCompRatio  += (tCompRatio  - liveSmoothCompRatio)  * slew;
                liveSmoothCompMix    += (tCompMix    - liveSmoothCompMix)    * slew;
                liveSmoothSatDrive   += (tSatDrive   - liveSmoothSatDrive)   * slew;
                liveSmoothSatMix     += (tSatMix     - liveSmoothSatMix)     * slew;
                liveSmoothImgWidth   += (tWidth      - liveSmoothImgWidth)   * slew;
                liveSmoothMonoHz     += (tMonoHz     - liveSmoothMonoHz)     * slew;
                liveSmoothSideTilt   += (tSideTilt   - liveSmoothSideTilt)   * slew;
                liveSmoothLimDrive   += (tLimDrive   - liveSmoothLimDrive)   * slew;

                // Decoupled per commit 0970e81: Modules 02-05 stay under user/preset control (no 250ms callAsync knob takeover)

                liveSamplesAccum = 0; liveSumSqL = liveSumSqR = liveSumLR = liveMidSq = liveSideSq = 0.0; livePeakLin = 0.0f;
                for (size_t b = 0; b < 8; ++b) liveBandSum[b] = 0.0;
            }
        }

        const int ditherMode = static_cast<int>(apvts.getRawParameterValue("ditherMode")->load());
        if (ditherMode > 0)
        {
            const float scale = (ditherMode == 1) ? 8388608.0f : 32768.0f, invScale = 1.0f / scale;
            const float c1 = (ditherMode == 2) ? 1.5f : 0.0f, c2 = (ditherMode == 2) ? -0.5f : 0.0f, errLimit = 2.0f * invScale;
            auto* outL = chunkWorkBuffer.getWritePointer(0); auto* outR = chunkWorkBuffer.getWritePointer(1);
            for (int i = 0; i < numSamples; ++i)
            {
                const float tpdfL = (ditherRng.nextFloat() - ditherRng.nextFloat()) * invScale, inL = outL[i] - (c1 * ditherErrL + c2 * ditherErr2L), qL = std::round((inL + tpdfL) * scale) * invScale;
                ditherErr2L = ditherErrL; ditherErrL = juce::jlimit(-errLimit, errLimit, qL - inL); outL[i] = qL;
                const float tpdfR = (ditherRng.nextFloat() - ditherRng.nextFloat()) * invScale, inR = outR[i] - (c1 * ditherErrR + c2 * ditherErr2R), qR = std::round((inR + tpdfR) * scale) * invScale;
                ditherErr2R = ditherErrR; ditherErrR = juce::jlimit(-errLimit, errLimit, qR - inR); outR[i] = qR;
            }
        }

        const bool enforceFinalCeil = (!bypassed && !deltaSolo && apvts.getRawParameterValue("limEnabled")->load() > 0.5f);
        const float finalCeilingLin = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("limCeiling")->load());
        for (int ch = 0; ch < 2; ++ch)
        {
            auto* data = chunkWorkBuffer.getWritePointer(ch);
            for (int i = 0; i < numSamples; ++i)
            {
                float s = std::isfinite(data[i]) ? data[i] : 0.0f;
                if (enforceFinalCeil) s = applyBrickwallSample(s, finalCeilingLin);
                data[i] = s;
            }
        }

        buffer.copyFrom(0, baseOffset, chunkWorkBuffer, 0, 0, numSamples);
        buffer.copyFrom(1, baseOffset, chunkWorkBuffer, 1, 0, numSamples);

        const auto* preL = preBypassBuffer.getReadPointer(0); const auto* preR = preBypassBuffer.getReadPointer(1);
        const auto* outL = chunkWorkBuffer.getReadPointer(0); const auto* outR = chunkWorkBuffer.getReadPointer(1);
        for (int i = 0; i < numSamples; ++i)
        {
            const float sl = outL[i], srSample = outR[i], al = std::abs(sl), ar = std::abs(srSample);
            peakL = std::max(peakL, al); peakR = std::max(peakR, ar);
            sumSqL += static_cast<double>(sl) * sl; sumSqR += static_cast<double>(srSample) * srSample; dotLR += static_cast<double>(sl) * srSample;
            const float midL = std::abs(-0.0625f * prevL[0] + 0.5625f * prevL[1] + 0.5625f * prevL[2] - 0.0625f * sl);
            const float midR = std::abs(-0.0625f * prevR[0] + 0.5625f * prevR[1] + 0.5625f * prevR[2] - 0.0625f * srSample);
            tpL = std::max(tpL, std::max(al, midL)); tpR = std::max(tpR, std::max(ar, midR));
            prevL[0] = prevL[1]; prevL[1] = prevL[2]; prevL[2] = sl; prevR[0] = prevR[1]; prevR[1] = prevR[2]; prevR[2] = srSample;

            float kl = sl, kr = srSample; kShelf64.processStereo(kl, kr); kHp64.processStereo(kl, kr);
            lufsHopAccum += static_cast<double>(kl) * kl + static_cast<double>(kr) * kr;
            if (++lufsHopSamples >= lufsHopTargetSamples)
            {
                const double hopMeanSq = lufsHopAccum / static_cast<double>(lufsHopSamples);
                lufsHopAccum = 0.0; lufsHopSamples = 0;
                lufsBlocks[static_cast<size_t>(lufsBlockCursor)] = hopMeanSq;
                lufsBlockCursor = (lufsBlockCursor + 1) % kLufsWindowBlocks;
                if (lufsBlocksFilled < kLufsWindowBlocks) ++lufsBlocksFilled;
                const int mCount = std::min(4, lufsBlocksFilled);
                double mSum = 0.0; for (int k = 0; k < mCount; ++k) mSum += lufsBlocks[static_cast<size_t>((lufsBlockCursor - 1 - k + kLufsWindowBlocks) % kLufsWindowBlocks)];
                const double mAvg = mCount > 0 ? mSum / mCount : 0.0;
                meterMomentaryLufs.store(mAvg > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(mAvg)) : -70.0f);
                double sSum = 0.0; for (int k = 0; k < lufsBlocksFilled; ++k) sSum += lufsBlocks[static_cast<size_t>(k)];
                meterShortTermLufs.store(lufsBlocksFilled > 0 && (sSum / lufsBlocksFilled) > 1e-8 ? static_cast<float>(-0.691 + 10.0 * std::log10(sSum / lufsBlocksFilled)) : -70.0f);
                if (mCount == 4 && mAvg > 1e-8 && (-0.691 + 10.0 * std::log10(mAvg)) > -70.0)
                {
                    if (static_cast<int>(gatedBlockEnergies.size()) >= kMaxGatedBlocks) gatedBlockEnergies.erase(gatedBlockEnergies.begin());
                    gatedBlockEnergies.push_back(mAvg);
                    double ug = 0.0; for (double e : gatedBlockEnergies) ug += e;
                    const double relLin = std::pow(10.0, (((-0.691 + 10.0 * std::log10(std::max(1e-12, ug / static_cast<double>(gatedBlockEnergies.size())))) - 10.0) + 0.691) / 10.0);
                    double gSum = 0.0; int gCnt = 0; lraSortScratch.clear();
                    for (double e : gatedBlockEnergies) if (e >= relLin) { gSum += e; ++gCnt; lraSortScratch.push_back(-0.691 + 10.0 * std::log10(e)); }
                    if (gCnt > 0) meterIntegratedLufs.store(static_cast<float>(-0.691 + 10.0 * std::log10(gSum / gCnt)));
                    if (lraSortScratch.size() >= 4) { std::sort(lraSortScratch.begin(), lraSortScratch.end()); meterLraLu.store(static_cast<float>(std::max(0.0, lraSortScratch[static_cast<size_t>(lraSortScratch.size() * 0.95)] - lraSortScratch[static_cast<size_t>(lraSortScratch.size() * 0.10)]))); }
                }
            }
            const size_t idx = static_cast<size_t>(wPos);
            ringPreMono[idx] = 0.5f * (preL[i] + preR[i]); ringPostMono[idx] = 0.5f * (sl + srSample);
            ringPostL[idx] = sl; ringPostR[idx] = srSample; ringRefMono[idx] = playRef ? ringPreMono[idx] : 0.0f;
            wPos = (wPos + 1) % kScopeRingSize;
        }
    }
    scopeWritePos.store(wPos, std::memory_order_release);

    const float peakLDb = juce::Decibels::gainToDecibels(peakL, -96.0f), peakRDb = juce::Decibels::gainToDecibels(peakR, -96.0f);
    const float rmsLDb  = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSqL / totalSamples)), -96.0f);
    const float rmsRDb  = juce::Decibels::gainToDecibels(static_cast<float>(std::sqrt(sumSqR / totalSamples)), -96.0f);
    const float decayStep = static_cast<float>(totalSamples) / static_cast<float>(sr) * 28.0f;
    smoothPeakL = peakLDb > smoothPeakL ? peakLDb : std::max(-96.0f, smoothPeakL - decayStep);
    smoothPeakR = peakRDb > smoothPeakR ? peakRDb : std::max(-96.0f, smoothPeakR - decayStep);
    const float frameTpMax = juce::Decibels::gainToDecibels(std::max(tpL, tpR), -96.0f);
    if (frameTpMax > runningTruePeakMax) runningTruePeakMax = frameTpMax;
    if (frameTpMax >= -0.05f) ++runningClipCount;
    const double denom = std::sqrt(sumSqL * sumSqR);
    const float iLufsNow = meterIntegratedLufs.load();
    meterPeakL.store(smoothPeakL); meterPeakR.store(smoothPeakR); meterRmsL.store(rmsLDb); meterRmsR.store(rmsRDb);
    meterTruePeakMax.store(runningTruePeakMax);
    meterDynamicRange.store((runningTruePeakMax > -60.0f && iLufsNow > -60.0f) ? std::max(0.0f, runningTruePeakMax - iLufsNow) : std::max(0.0f, frameTpMax - 0.5f * (rmsLDb + rmsRDb)));
    meterCompGr.store(compGrBlockMin); meterLimGr.store(limGrBlockMin);
    meterPhaseCorr.store(denom > 1e-8 ? juce::jlimit(-1.0f, 1.0f, static_cast<float>(dotLR / denom)) : 1.0f);
    meterClipCount.store(runningClipCount);

    {
        std::array<float, calibre::v2::kNumDynBands> v2BandInputDb {};
        v2BandDetectors.measureBlockDb(buffer, v2BandInputDb);
        const int v2BlockSamples = buffer.getNumSamples();

        const auto& v2Snap = scanWorker.getLatestSnapshot();
        std::array<calibre::v2::BandControlOutput, calibre::v2::kNumDynBands> v2DynOut {};
        dynamicEqHelper.computeBlock(apvts, v2Snap, v2BandInputDb, v2BlockSamples, v2DynOut);
        for (size_t b = 0; b < calibre::v2::kNumDynBands; ++b)
            v2DynGainDb[b].store(v2DynOut[b].dynamicGainDb, std::memory_order_relaxed);
    }
    scanWorker.pushAudioSamples(buffer);

    // Studio menu Mid/Side audition (0=Stereo, 1=Mid, 2=Side)
    {
        const int monMode = uiMonitorMode.load();
        if (monMode != 0 && buffer.getNumChannels() >= 2)
        {
            auto* l = buffer.getWritePointer(0);
            auto* r = buffer.getWritePointer(1);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                const float mid  = 0.5f * (l[i] + r[i]);
                const float side = 0.5f * (l[i] - r[i]);
                if (monMode == 1) { l[i] = mid;  r[i] = mid; }
                else              { l[i] = side; r[i] = -side; }
            }
        }
    }
}
juce::AudioProcessorEditor* CaliberV2AudioProcessor::createEditor()
{
    return new CaliberV2AudioProcessorEditor(*this);
}

void CaliberV2AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty("activeTargetIndex",  activeTargetIndex.load(), nullptr);
    state.setProperty("activePresetIndex",  activePresetIndex.load(), nullptr);
    state.setProperty("tonalZoneIndex",     tonalZoneIndex.load(), nullptr);
    state.setProperty("activeSlot",         activeSlot, nullptr);

    state.setProperty("uiActiveView",       uiActiveView.load(), nullptr);
    state.setProperty("uiSelectedEqBand",   uiSelectedEqBand.load(), nullptr);
    state.setProperty("uiEditorWidth",      uiEditorWidth.load(), nullptr);
    state.setProperty("uiEditorHeight",     uiEditorHeight.load(), nullptr);
    state.setProperty("uiBgMode",           uiBgMode.load(), nullptr);
    state.setProperty("uiBgImagePath",      uiBgImagePath, nullptr);
    state.setProperty("uiShowPreSpectrum",  uiShowPreSpectrum.load(), nullptr);
    state.setProperty("uiEqPresetId",       uiEqPresetId.load(), nullptr);
    state.setProperty("uiCompPresetId",     uiCompPresetId.load(), nullptr);
    state.setProperty("uiSatPresetId",      uiSatPresetId.load(), nullptr);
    state.setProperty("uiImgPresetId",      uiImgPresetId.load(), nullptr);
    state.setProperty("uiLimPresetId",      uiLimPresetId.load(), nullptr);

    state.setProperty("trackPrintValid",    trackPrintValid.load(), nullptr);
    state.setProperty("scanActiveEnabled",  scanActiveEnabled.load(), nullptr);
    state.setProperty("liveAutoEnabled",    liveAutoEnabled.load(), nullptr);
    state.setProperty("trackPrintMatchAmt", trackPrintMatchAmt.load(), nullptr);
    state.setProperty("trackPrintScanMode", trackPrintScanMode.load(), nullptr);
    state.setProperty("trackPrintZoneIdx",  trackPrintZoneIdx.load(), nullptr);

    for (int i = 0; i < 7; ++i)
        state.setProperty("baseEq" + juce::String(i), basePresetEqGainDb[static_cast<size_t>(i)], nullptr);
    for (int b = 0; b < 8; ++b)
    {
        state.setProperty("tpOff" + juce::String(b),  trackPrintOffsetDb[static_cast<size_t>(b)], nullptr);
        state.setProperty("tpMix" + juce::String(b),  trackPrintMixNorm[static_cast<size_t>(b)], nullptr);
        state.setProperty("liveOff" + juce::String(b), liveSmoothOffsetDb[static_cast<size_t>(b)], nullptr);
    }

    if (slotStateA.isValid())
    {
        juce::ValueTree slotAWrap("SlotA");
        slotAWrap.appendChild(slotStateA.createCopy(), nullptr);
        state.appendChild(slotAWrap, nullptr);
    }
    if (slotStateB.isValid())
    {
        juce::ValueTree slotBWrap("SlotB");
        slotBWrap.appendChild(slotStateB.createCopy(), nullptr);
        state.appendChild(slotBWrap, nullptr);
    }

    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void CaliberV2AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
    {
        auto tree = juce::ValueTree::fromXml(*xmlState);
        if (tree.hasProperty("activeTargetIndex"))
            activeTargetIndex.store(static_cast<int>(tree.getProperty("activeTargetIndex")));
        if (tree.hasProperty("activePresetIndex"))
            activePresetIndex.store(static_cast<int>(tree.getProperty("activePresetIndex")));
        if (tree.hasProperty("tonalZoneIndex"))
            tonalZoneIndex.store(static_cast<int>(tree.getProperty("tonalZoneIndex")));

        if (tree.hasProperty("uiActiveView"))
            uiActiveView.store(juce::jlimit(0, 2, static_cast<int>(tree.getProperty("uiActiveView"))));
        if (tree.hasProperty("uiSelectedEqBand"))
            uiSelectedEqBand.store(juce::jlimit(0, 7, static_cast<int>(tree.getProperty("uiSelectedEqBand"))));
        if (tree.hasProperty("uiEditorWidth"))
            uiEditorWidth.store(juce::jlimit(1024, 1920, static_cast<int>(tree.getProperty("uiEditorWidth"))));
        if (tree.hasProperty("uiEditorHeight"))
            uiEditorHeight.store(juce::jlimit(640, 1200, static_cast<int>(tree.getProperty("uiEditorHeight"))));
        if (tree.hasProperty("uiBgMode"))
            uiBgMode.store(juce::jlimit(0, 7, static_cast<int>(tree.getProperty("uiBgMode"))));
        if (tree.hasProperty("uiBgImagePath"))
            uiBgImagePath = tree.getProperty("uiBgImagePath").toString();
        if (tree.hasProperty("uiShowPreSpectrum"))
            uiShowPreSpectrum.store(static_cast<bool>(tree.getProperty("uiShowPreSpectrum")));
        if (tree.hasProperty("uiEqPresetId"))
            uiEqPresetId.store(static_cast<int>(tree.getProperty("uiEqPresetId")));
        if (tree.hasProperty("uiCompPresetId"))
            uiCompPresetId.store(static_cast<int>(tree.getProperty("uiCompPresetId")));
        if (tree.hasProperty("uiSatPresetId"))
            uiSatPresetId.store(static_cast<int>(tree.getProperty("uiSatPresetId")));
        if (tree.hasProperty("uiImgPresetId"))
            uiImgPresetId.store(static_cast<int>(tree.getProperty("uiImgPresetId")));
        if (tree.hasProperty("uiLimPresetId"))
            uiLimPresetId.store(static_cast<int>(tree.getProperty("uiLimPresetId")));

        if (tree.hasProperty("trackPrintValid"))
            trackPrintValid.store(static_cast<bool>(tree.getProperty("trackPrintValid")));
        if (tree.hasProperty("scanActiveEnabled"))
            scanActiveEnabled.store(static_cast<bool>(tree.getProperty("scanActiveEnabled")));
        if (tree.hasProperty("liveAutoEnabled"))
            liveAutoEnabled.store(static_cast<bool>(tree.getProperty("liveAutoEnabled")));
        if (tree.hasProperty("trackPrintMatchAmt"))
            trackPrintMatchAmt.store(juce::jlimit(0.0f, 1.0f, static_cast<float>(tree.getProperty("trackPrintMatchAmt"))));
        if (tree.hasProperty("trackPrintScanMode"))
            trackPrintScanMode.store(juce::jlimit(0, 2, static_cast<int>(tree.getProperty("trackPrintScanMode"))));
        if (tree.hasProperty("trackPrintZoneIdx"))
            trackPrintZoneIdx.store(static_cast<int>(tree.getProperty("trackPrintZoneIdx")));

        bool hasSavedBaseEq = false;
        for (int i = 0; i < 7; ++i)
        {
            const juce::Identifier key("baseEq" + juce::String(i));
            if (tree.hasProperty(key))
            {
                basePresetEqGainDb[static_cast<size_t>(i)] = static_cast<float>(tree.getProperty(key));
                hasSavedBaseEq = true;
            }
        }
        for (int b = 0; b < 8; ++b)
        {
            const juce::Identifier kOff("tpOff" + juce::String(b));
            const juce::Identifier kMix("tpMix" + juce::String(b));
            const juce::Identifier kLive("liveOff" + juce::String(b));
            if (tree.hasProperty(kOff))  trackPrintOffsetDb[static_cast<size_t>(b)] = static_cast<float>(tree.getProperty(kOff));
            if (tree.hasProperty(kMix))  trackPrintMixNorm[static_cast<size_t>(b)]  = static_cast<float>(tree.getProperty(kMix));
            if (tree.hasProperty(kLive)) liveSmoothOffsetDb[static_cast<size_t>(b)] = static_cast<float>(tree.getProperty(kLive));
        }

        auto slotAWrap = tree.getChildWithName("SlotA");
        auto slotBWrap = tree.getChildWithName("SlotB");
        auto restoredApvts = tree.createCopy();
        if (auto oldA = restoredApvts.getChildWithName("SlotA"); oldA.isValid()) restoredApvts.removeChild(oldA, nullptr);
        if (auto oldB = restoredApvts.getChildWithName("SlotB"); oldB.isValid()) restoredApvts.removeChild(oldB, nullptr);

        applyValueTreeToParamsSafe(restoredApvts);
        slotStateA = (slotAWrap.isValid() && slotAWrap.getNumChildren() > 0) ? slotAWrap.getChild(0).createCopy() : apvts.copyState();
        slotStateB = (slotBWrap.isValid() && slotBWrap.getNumChildren() > 0) ? slotBWrap.getChild(0).createCopy() : apvts.copyState();
        if (tree.hasProperty("activeSlot"))
            activeSlot = juce::jlimit(0, 1, static_cast<int>(tree.getProperty("activeSlot")));

        if (!hasSavedBaseEq)
            captureBaseEqGains();

        lastLiveSr = 0.0;
        liveSamplesAccum = 0;
        liveSumSqL = liveSumSqR = liveSumLR = 0.0;
        liveMidSq = liveSideSq = 0.0;
        livePeakLin = 0.0f;
        liveBandSum.fill(0.0);

        tpSamplesAccum = 0;
        tpSumSqL = tpSumSqR = tpSumLR = 0.0;
        tpMidSq = tpSideSq = 0.0;
        tpPeakLin = 0.0f;
        tpBandSum.fill(0.0);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CaliberV2AudioProcessor();
}

bool CaliberV2AudioProcessor::savePresetToFile(const juce::File& file)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    if (xml == nullptr)
        return false;
    return xml->writeTo(file);
}

bool CaliberV2AudioProcessor::loadPresetFromFile(const juce::File& file)
{
    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr)
        return false;
    if (!xml->hasTagName(apvts.state.getType()))
        return false;
    applyValueTreeToParamsSafe(juce::ValueTree::fromXml(*xml));
    captureBaseEqGains();
    return true;
}

bool CaliberV2AudioProcessor::exportProcessedWav(const juce::File& outFile, juce::String& errorOut)
{
    const int numSamples = referenceBuffer.getNumSamples();
    const int numChannels = juce::jlimit(1, 2, referenceBuffer.getNumChannels());
    if (numSamples <= 0)
    {
        errorOut = "No audio file is loaded in the audition player. Load a WAV/AIFF/MP3 first.";
        return false;
    }

    const double sr = (referenceSampleRate > 1000.0) ? referenceSampleRate : currentSampleRate.load();
    const bool wasPlaying = auditionPlaying.load();
    auditionPlaying.store(false);

    juce::WavAudioFormat wavFormat;
    if (outFile.existsAsFile())
        outFile.deleteFile();

    std::unique_ptr<juce::FileOutputStream> outStream(outFile.createOutputStream());
    if (outStream == nullptr || !outStream->openedOk())
    {
        errorOut = "Could not open output file for writing.";
        auditionPlaying.store(wasPlaying);
        return false;
    }

    std::unique_ptr<juce::AudioFormatWriter> writer(
        wavFormat.createWriterFor(outStream.get(), sr, static_cast<unsigned int>(numChannels), 24, {}, 0));
    if (writer == nullptr)
    {
        errorOut = "Failed to initialize 24-bit WAV writer.";
        auditionPlaying.store(wasPlaying);
        return false;
    }
    outStream.release();

    constexpr int exportBlockSize = 512;
    const double prevDeviceSr = currentSampleRate.load();
    const int prevBlockSize = juce::jmax(64, getBlockSize());

    struct ExportGuard {
        CaliberV2AudioProcessor& proc;
        std::atomic<bool>& flag;
        bool& tlFlag;
        double restoreSr;
        int restoreBs;
        ExportGuard(CaliberV2AudioProcessor& p, std::atomic<bool>& f, bool& tl, double sr_, int bs_)
            : proc(p), flag(f), tlFlag(tl), restoreSr(sr_), restoreBs(bs_)
        {
            tlFlag = true;
            flag.store(true);
            juce::Thread::sleep(25);
        }
        ~ExportGuard()
        {
            if (restoreSr > 1000.0)
                proc.prepareToPlay(restoreSr, restoreBs);
            tlFlag = false;
            flag.store(false);
        }
    } exportGuard(*this, isExportingOffline, gInOfflineExportThread, prevDeviceSr, prevBlockSize);

    prepareToPlay(sr, exportBlockSize);

    juce::AudioBuffer<float> block(2, exportBlockSize);
    juce::MidiBuffer midi;
    for (int pos = 0; pos < numSamples; pos += exportBlockSize)
    {
        const int todo = std::min(exportBlockSize, numSamples - pos);
        block.clear();
        for (int ch = 0; ch < 2; ++ch)
        {
            const int srcCh = (ch < numChannels) ? ch : 0;
            block.copyFrom(ch, 0, referenceBuffer, srcCh, pos, todo);
        }

        processBlock(block, midi);

        for (int ch = 0; ch < block.getNumChannels(); ++ch)
        {
            auto* data = block.getWritePointer(ch);
            for (int i = 0; i < todo; ++i)
                data[i] = std::isfinite(data[i]) ? juce::jlimit(-1.0f, 1.0f, data[i]) : 0.0f;
        }

        writer->writeFromAudioSampleBuffer(block, 0, todo);
    }

    writer->flush();
    auditionPlaying.store(wasPlaying);
    return true;
}

void CaliberV2AudioProcessor::processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    const int totalSamples = buffer.getNumSamples();
    const int numChannels  = buffer.getNumChannels();
    if (totalSamples <= 0 || numChannels <= 0)
        return;

    // Fallback safety prepare if host invokes 64-bit processBlock before prepareToPlay
    if (doubleConvScratch.getNumChannels() < std::min(2, numChannels)
        || doubleConvScratch.getNumSamples() < 512)
    {
        const double fallbackSr = getSampleRate() > 1000.0 ? getSampleRate() : 48000.0;
        prepareToPlay(fallbackSr, std::max(2048, totalSamples));
    }

    const bool internalGenActive = auditionPlaying.load(std::memory_order_relaxed) || isExportingOffline.load(std::memory_order_relaxed);
    const int activeCh = std::min(numChannels, std::max(2, doubleConvScratch.getNumChannels()));
    for (int ch = activeCh; ch < numChannels; ++ch)
        buffer.clear(ch, 0, totalSamples);

    // Measure 64-bit peak & flush sub-audible 64-bit quantization dust (< 1e-12) so Studio Pro Silence Policy sleeps idle buses!
    double maxInAbs = 0.0;
    for (int ch = 0; ch < std::min(2, numChannels); ++ch)
    {
        const double* rd = buffer.getReadPointer(ch);
        for (int i = 0; i < totalSamples; ++i)
        {
            const double v = rd[i];
            const double av = std::isfinite(v) ? std::abs(v) : 0.0;
            if (av > maxInAbs) maxInAbs = av;
        }
    }

    if (!internalGenActive && midiMessages.isEmpty())
    {
        if (maxInAbs < 2.0e-5) // < -94 dBFS silent track / stopped transport
        {
            suiteIdleSilentSamples += totalSamples;
            const double sr = getSampleRate() > 1000.0 ? getSampleRate() : 48000.0;
            if (suiteIdleSilentSamples > static_cast<int>(sr * 1.25))
            {
                buffer.clear();
                return;
            }
        }
        else
        {
            suiteIdleSilentSamples = 0;
        }
    }
    else
    {
        suiteIdleSilentSamples = 0;
    }

    const int maxChunk = std::max(1, doubleConvScratch.getNumSamples());
    float* scratchPtrs[16] {};
    const int procCh = std::min(16, std::min(numChannels, doubleConvScratch.getNumChannels()));
    for (int ch = 0; ch < procCh; ++ch)
        scratchPtrs[ch] = doubleConvScratch.getWritePointer(ch);

    for (int offset = 0; offset < totalSamples; offset += maxChunk)
    {
        const int chunkLen = std::min(maxChunk, totalSamples - offset);

        for (int ch = 0; ch < procCh; ++ch)
        {
            const double* src = buffer.getReadPointer(ch) + offset;
            float* dst = scratchPtrs[ch];
            if (maxInAbs < 1.0e-12 && !internalGenActive)
            {
                std::memset(dst, 0, static_cast<size_t>(chunkLen) * sizeof(float));
            }
            else
            {
                for (int i = 0; i < chunkLen; ++i)
                {
                    const double s = src[i];
                    dst[i] = (std::isfinite(s) && std::abs(s) >= 1.0e-12) ? static_cast<float>(s) : 0.0f;
                }
            }
        }

        juce::AudioBuffer<float> chunkView(scratchPtrs, procCh, chunkLen);
        processBlock(chunkView, midiMessages);

        for (int ch = 0; ch < procCh; ++ch)
        {
            const float* src = scratchPtrs[ch];
            double* dst = buffer.getWritePointer(ch) + offset;
            for (int i = 0; i < chunkLen; ++i)
            {
                const float y = src[i];
                dst[i] = (std::isfinite(y) && std::abs(y) >= 1.0e-12f) ? static_cast<double>(y) : 0.0;
            }
        }
    }
}

// =============================================================================
// P. Rigney SuiteHub v2.0 Integration (Caliber V2: 2-Bus Mastering Console Strip)
// =============================================================================
void CaliberV2AudioProcessor::ensureSuiteHubRegistered() noexcept
{
    if (suiteHubSlot < 0 && !gInOfflineExportThread)
        suiteHubSlot = PRigneyAudio::SuiteHub::SuiteSharedBus::instance().registerNode(
            PRigneyAudio::SuiteHub::ProductId::CaliberV2, "Caliber V2 Master", 0, false);
}

void CaliberV2AudioProcessor::updateTrackProperties(const TrackProperties& properties)
{
    ensureSuiteHubRegistered();
    const juce::String nm = PRigneyAudio::SuiteHub::unwrapTrackNameField(properties.name);
    if (nm.isNotEmpty())
    {
        dawTrackName = nm;
        if (suiteHubSlot >= 0)
            PRigneyAudio::SuiteHub::SuiteSharedBus::instance().setSlotLabel(suiteHubSlot, dawTrackName.toRawUTF8());
    }
    const uint32_t argb = PRigneyAudio::SuiteHub::unwrapTrackColourField(properties.colour);
    if (argb != 0u && suiteHubSlot >= 0)
        PRigneyAudio::SuiteHub::SuiteSharedBus::instance().setSlotTrackColor(suiteHubSlot, argb);
}

void CaliberV2AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    processBlockCore(buffer, midiMessages);
    if (!gInOfflineExportThread && !isExportingOffline.load(std::memory_order_relaxed))
        runSuiteHubPostBlock(buffer);
}

void CaliberV2AudioProcessor::runSuiteHubPostBlock(juce::AudioBuffer<float>& buffer) noexcept
{
    ensureSuiteHubRegistered();
    if (suiteHubSlot < 0) return;

    auto& sBus = PRigneyAudio::SuiteHub::SuiteSharedBus::instance();
    if (wrapperType != wrapperType_Standalone)
        sBus.publishHostPlayHead(getPlayHead());

    const auto cmd = sBus.pollSlotCommands(suiteHubSlot);
    if (cmd.hasAny())
    {
        if (cmd.newDither >= 0)  setParameterValue("ditherMode",    static_cast<float>(juce::jlimit(0, 2, cmd.newDither)));
        if (cmd.newBypass >= 0)  setParameterValue("globalBypass",  cmd.newBypass != 0 ? 1.0f : 0.0f);
        if (cmd.newAgc >= 0)     setParameterValue("autoGainMatch", cmd.newAgc != 0 ? 1.0f : 0.0f);
        if (cmd.newInGain > -500.0f)  setParameterValue("inGain",   juce::jlimit(-18.0f, 18.0f, cmd.newInGain));
        if (cmd.newOutTrim > -500.0f) setParameterValue("outGain",  juce::jlimit(-24.0f, 12.0f, cmd.newOutTrim));
        if (cmd.newMacro > -500.0f)
        {
            const float pct = juce::jlimit(0.0f, 100.0f, cmd.newMacro);
            trackPrintMatchAmt.store(pct * 0.01f, std::memory_order_relaxed);
            if (apvts.getParameter("v2MatchBlend") != nullptr)
                setParameterValue("v2MatchBlend", pct);
            else if (apvts.getParameter("v2_match_blend") != nullptr)
                setParameterValue("v2_match_blend", pct);
        }

        if (cmd.newAb >= 0 || cmd.stepPreset != 0)
        {
            const int wantAb = cmd.newAb;
            const int stepPr = cmd.stepPreset;
            auto alive = aliveFlag;
            juce::MessageManager::callAsync([this, alive, wantAb, stepPr]() {
                if (!alive || !alive->load(std::memory_order_acquire)) return;
                if (wantAb >= 0) selectSlot(wantAb);
                if (stepPr != 0)
                {
                    const int total = static_cast<int>(getFactoryPresets().size());
                    applyFactoryPreset((activePresetIndex.load() + total + stepPr) % total);
                }
            });
        }
    }

    const int n = buffer.getNumSamples();
    if (sBus.isSlotMutedBySuite(suiteHubSlot) && n > 0)
        buffer.clear();

    if ((++suiteLabelTick & 63) == 0 && !suiteLabelAsyncPending.exchange(true, std::memory_order_acq_rel))
    {
        auto alive = aliveFlag;
        juce::MessageManager::callAsync([this, alive]() {
            suiteLabelAsyncPending.store(false, std::memory_order_release);
            if (!alive || !alive->load(std::memory_order_acquire) || suiteHubSlot < 0) return;
            const juce::String trk = dawTrackName.isNotEmpty() ? dawTrackName : juce::String("Caliber V2 Master");
            const juce::String prs = getProgramName(activePresetIndex.load());
            PRigneyAudio::SuiteHub::SuiteSharedBus::instance().setSlotLabels(suiteHubSlot, trk.toRawUTF8(), prs.toRawUTF8());
        });
    }

    const float curInG = apvts.getRawParameterValue("inGain")->load();
    float curMac = trackPrintMatchAmt.load(std::memory_order_relaxed) * 100.0f;
    if (auto* mb = apvts.getRawParameterValue("v2MatchBlend")) curMac = mb->load();
    else if (auto* mb2 = apvts.getRawParameterValue("v2_match_blend")) curMac = mb2->load();

    const float curOut = apvts.getRawParameterValue("outGain")->load();
    const int   curDth = static_cast<int>(apvts.getRawParameterValue("ditherMode")->load());
    const bool  byp    = apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const bool  agOn   = apvts.getRawParameterValue("autoGainMatch")->load() > 0.5f;
    const float outDb  = (n > 0) ? std::max(meterPeakL.load(std::memory_order_relaxed), meterPeakR.load(std::memory_order_relaxed)) : -96.0f;
    const float outLin = outDb > -95.0f ? juce::Decibels::decibelsToGain(outDb) : 0.0f;
    const float totGr  = (n > 0) ? (std::abs(meterCompGr.load(std::memory_order_relaxed)) + std::abs(meterLimGr.load(std::memory_order_relaxed))) : 0.0f;

    sBus.publishNodeTelemetry(
        suiteHubSlot, 0, false, 0, activeSlot, curDth,
        byp, agOn, curInG, curMac, curOut,
        outDb, outDb, totGr, 0.0f, outLin, 1000.0f);
}

