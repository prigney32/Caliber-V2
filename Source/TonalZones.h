#pragma once
#include <array>

struct TonalZonePreset
{
    const char* category;
    const char* name;
    std::array<float, 8> db;
};

static constexpr std::array<float, 8> kTonalZoneFreqs {
    30.0f, 60.0f, 150.0f, 400.0f, 1000.0f, 3000.0f, 8000.0f, 16000.0f
};

static constexpr int kNumTonalZones = 60;

static constexpr std::array<TonalZonePreset, kNumTonalZones> kTonalZones {{
    // --- Mastering (10) ---
    { "Mastering", "Commercial Master",     { -24.0f, -22.0f, -24.0f, -28.0f, -31.0f, -34.0f, -39.0f, -47.0f } },
    { "Mastering", "Warm Analog Glue",      { -22.0f, -20.0f, -23.0f, -27.0f, -30.0f, -35.0f, -41.0f, -50.0f } },
    { "Mastering", "Open & Airy Highs",     { -26.0f, -23.0f, -24.0f, -28.0f, -30.0f, -32.0f, -36.0f, -44.0f } },
    { "Mastering", "Club Punch & Sub",      { -18.0f, -18.0f, -23.0f, -29.0f, -31.0f, -34.0f, -39.0f, -48.0f } },
    { "Mastering", "Broadcast Safe Peak",   { -28.0f, -24.0f, -24.0f, -27.0f, -29.0f, -32.0f, -38.0f, -47.0f } },
    { "Mastering", "Gentle Mid Scoop",      { -24.0f, -21.0f, -25.0f, -31.0f, -32.0f, -34.0f, -38.0f, -46.0f } },
    { "Mastering", "Aggressive V-Curve",    { -20.0f, -19.0f, -25.0f, -30.0f, -31.0f, -33.0f, -37.0f, -45.0f } },
    { "Mastering", "Vinyl Emulation Roll",  { -26.0f, -22.0f, -23.0f, -27.0f, -29.0f, -34.0f, -42.0f, -52.0f } },
    { "Mastering", "Modern Pop Sheen",      { -23.0f, -21.0f, -24.0f, -28.0f, -30.0f, -32.0f, -36.0f, -44.0f } },
    { "Mastering", "Linear Phase Neutral",  { -25.0f, -22.0f, -24.0f, -28.0f, -31.0f, -34.0f, -39.0f, -47.0f } },

    // --- Vocals (10) ---
    { "Vocals", "Pop Lead Vocal Bright",    { -60.0f, -52.0f, -32.0f, -24.0f, -23.0f, -26.0f, -31.0f, -40.0f } },
    { "Vocals", "Warm Intimate Ballad",     { -56.0f, -46.0f, -26.0f, -24.0f, -26.0f, -31.0f, -38.0f, -48.0f } },
    { "Vocals", "Modern Rap Forward",       { -58.0f, -48.0f, -30.0f, -23.0f, -22.0f, -25.0f, -32.0f, -42.0f } },
    { "Vocals", "Rock Vocal Grit Cut",      { -62.0f, -54.0f, -34.0f, -24.0f, -22.0f, -24.0f, -32.0f, -43.0f } },
    { "Vocals", "R&B Silky Top Air",        { -58.0f, -48.0f, -28.0f, -25.0f, -26.0f, -29.0f, -32.0f, -39.0f } },
    { "Vocals", "Country Twang Presence",   { -60.0f, -52.0f, -32.0f, -24.0f, -23.0f, -25.0f, -31.0f, -42.0f } },
    { "Vocals", "Broadcast / Podcast Voice",{ -54.0f, -42.0f, -24.0f, -24.0f, -25.0f, -28.0f, -35.0f, -46.0f } },
    { "Vocals", "Backing Vocal Tuck",       { -64.0f, -56.0f, -36.0f, -28.0f, -27.0f, -28.0f, -33.0f, -42.0f } },
    { "Vocals", "Vintage Radio / Mid Focus",{ -68.0f, -62.0f, -44.0f, -26.0f, -22.0f, -27.0f, -42.0f, -56.0f } },
    { "Vocals", "Choir / Harmony Air",      { -60.0f, -50.0f, -30.0f, -26.0f, -26.0f, -28.0f, -32.0f, -40.0f } },

    // --- Guitar (10) ---
    { "Guitar", "Electric Rhythm Tight",    { -45.0f, -36.0f, -25.0f, -25.0f, -28.0f, -32.0f, -39.0f, -49.0f } },
    { "Guitar", "Lead Guitar Cut",          { -50.0f, -42.0f, -28.0f, -23.0f, -24.0f, -27.0f, -34.0f, -45.0f } },
    { "Guitar", "Acoustic Strum Body",      { -35.0f, -28.0f, -23.0f, -26.0f, -29.0f, -33.0f, -40.0f, -50.0f } },
    { "Guitar", "Acoustic Fingerstyle Air", { -42.0f, -34.0f, -25.0f, -25.0f, -27.0f, -30.0f, -36.0f, -46.0f } },
    { "Guitar", "Heavy Rhythm Chunk",       { -30.0f, -24.0f, -24.0f, -27.0f, -29.0f, -31.0f, -37.0f, -46.0f } },
    { "Guitar", "Clean Fender Sparkle",     { -46.0f, -38.0f, -26.0f, -25.0f, -27.0f, -30.0f, -35.0f, -44.0f } },
    { "Guitar", "Warm Jazz Archtop",        { -34.0f, -27.0f, -23.0f, -26.0f, -31.0f, -37.0f, -45.0f, -55.0f } },
    { "Guitar", "Vintage British Bite",     { -38.0f, -30.0f, -24.0f, -24.0f, -26.0f, -29.0f, -36.0f, -46.0f } },
    { "Guitar", "Modern Metal Scoop",       { -28.0f, -22.0f, -25.0f, -32.0f, -30.0f, -29.0f, -35.0f, -44.0f } },
    { "Guitar", "Slide / Resonator Twang",  { -48.0f, -40.0f, -28.0f, -25.0f, -26.0f, -29.0f, -35.0f, -45.0f } },

    // --- Keys (10) ---
    { "Keys", "Grand Piano Concert",      { -38.0f, -30.0f, -23.0f, -25.0f, -28.0f, -33.0f, -41.0f, -52.0f } },
    { "Keys", "Upright Honky Tonk",       { -42.0f, -33.0f, -24.0f, -24.0f, -27.0f, -34.0f, -44.0f, -55.0f } },
    { "Keys", "Rhodes Suitcase Warmth",   { -36.0f, -29.0f, -22.0f, -24.0f, -28.0f, -36.0f, -46.0f, -56.0f } },
    { "Keys", "Wurlitzer Bark",           { -40.0f, -34.0f, -24.0f, -23.0f, -25.0f, -31.0f, -42.0f, -54.0f } },
    { "Keys", "Clavinet Funk Clack",      { -44.0f, -36.0f, -26.0f, -24.0f, -24.0f, -29.0f, -38.0f, -50.0f } },
    { "Keys", "Hammond B3 Organ Roar",    { -35.0f, -28.0f, -23.0f, -24.0f, -25.0f, -31.0f, -40.0f, -51.0f } },
    { "Keys", "Analog Polysynth Pad",     { -32.0f, -26.0f, -23.0f, -25.0f, -29.0f, -34.0f, -40.0f, -48.0f } },
    { "Keys", "EDM Pluck Synth",          { -38.0f, -33.0f, -26.0f, -25.0f, -26.0f, -29.0f, -36.0f, -45.0f } },
    { "Keys", "Lead Synth Solo Cut",      { -42.0f, -36.0f, -28.0f, -24.0f, -23.0f, -27.0f, -35.0f, -46.0f } },
    { "Keys", "Sub Bass Synthesizer",     { -17.0f, -18.0f, -23.0f, -32.0f, -39.0f, -46.0f, -54.0f, -62.0f } },

    // --- Bass (10) ---
    { "Bass", "Sub Heavy 808",            { -16.0f, -17.0f, -25.0f, -34.0f, -42.0f, -50.0f, -58.0f, -66.0f } },
    { "Bass", "Fingerstyle Electric Low", { -22.0f, -20.0f, -24.0f, -30.0f, -36.0f, -44.0f, -52.0f, -60.0f } },
    { "Bass", "Pick Attack & Clank",      { -28.0f, -24.0f, -23.0f, -26.0f, -30.0f, -38.0f, -46.0f, -55.0f } },
    { "Bass", "Motown P-Bass Warmth",     { -24.0f, -21.0f, -23.0f, -29.0f, -35.0f, -42.0f, -50.0f, -58.0f } },
    { "Bass", "Synth Bass Grunt",         { -18.0f, -18.0f, -22.0f, -28.0f, -34.0f, -41.0f, -49.0f, -58.0f } },
    { "Bass", "Upright Double Bass Round",{ -30.0f, -24.0f, -22.0f, -28.0f, -35.0f, -43.0f, -51.0f, -60.0f } },
    { "Bass", "Modern Metal Djent Bass",  { -26.0f, -22.0f, -23.0f, -27.0f, -30.0f, -36.0f, -44.0f, -52.0f } },
    { "Bass", "Reggae Sub Boom",          { -15.0f, -17.0f, -26.0f, -35.0f, -44.0f, -52.0f, -60.0f, -68.0f } },
    { "Bass", "Funk Slap & Pop Scoop",    { -21.0f, -19.0f, -26.0f, -33.0f, -36.0f, -39.0f, -46.0f, -54.0f } },
    { "Bass", "Distorted Fuzz Bass",      { -25.0f, -21.0f, -22.0f, -26.0f, -29.0f, -35.0f, -43.0f, -52.0f } },

    // --- Drums (10) ---
    { "Drums", "Modern Pop Drum Bus",     { -24.0f, -20.0f, -25.0f, -31.0f, -33.0f, -35.0f, -39.0f, -47.0f } },
    { "Drums", "Hip-Hop Boom Bap Kit",    { -19.0f, -18.0f, -23.0f, -28.0f, -31.0f, -35.0f, -41.0f, -50.0f } },
    { "Drums", "EDM Club Kick & Snare",   { -17.0f, -17.0f, -24.0f, -30.0f, -32.0f, -35.0f, -39.0f, -46.0f } },
    { "Drums", "Rock Kit Punch & Shells", { -22.0f, -21.0f, -24.0f, -29.0f, -31.0f, -34.0f, -39.0f, -48.0f } },
    { "Drums", "Vintage 70s Dry Kit",     { -26.0f, -23.0f, -25.0f, -30.0f, -33.0f, -37.0f, -43.0f, -52.0f } },
    { "Drums", "Metal Double Kick Clarity",{ -20.0f, -19.0f, -24.0f, -31.0f, -30.0f, -32.0f, -37.0f, -45.0f } },
    { "Drums", "Parallel Crush Bus",      { -18.0f, -19.0f, -23.0f, -28.0f, -30.0f, -33.0f, -38.0f, -46.0f } },
    { "Drums", "Airy Overhead Shimmer",   { -32.0f, -28.0f, -28.0f, -32.0f, -33.0f, -32.0f, -34.0f, -42.0f } },
    { "Drums", "Lo-Fi Vinyl Drum Crunch", { -25.0f, -23.0f, -24.0f, -27.0f, -31.0f, -39.0f, -48.0f, -57.0f } },
    { "Drums", "Acoustic Jazz Room",      { -28.0f, -24.0f, -25.0f, -30.0f, -32.0f, -35.0f, -41.0f, -50.0f } }
}};