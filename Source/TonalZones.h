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

static constexpr int kNumTonalZones = 120;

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
    { "Drums", "Acoustic Jazz Room",      { -28.0f, -24.0f, -25.0f, -30.0f, -32.0f, -35.0f, -41.0f, -50.0f } },
    // --- Arena Rock (10) ---
    { "Arena Rock", "Arena Rock - Open & Dynamic", { -21.9f, -20.0f, -23.2f, -27.9f, -30.6f, -32.8f, -37.4f, -46.1f } },
    { "Arena Rock", "Arena Rock - Warm & Natural", { -22.0f, -20.2f, -23.3f, -27.9f, -30.6f, -32.7f, -37.4f, -46.0f } },
    { "Arena Rock", "Arena Rock - Smooth Vintage Glue", { -22.2f, -20.2f, -23.4f, -28.0f, -30.6f, -32.6f, -37.2f, -45.8f } },
    { "Arena Rock", "Arena Rock - Balanced Radio Ready", { -22.3f, -20.4f, -23.4f, -28.0f, -30.5f, -32.6f, -37.2f, -45.7f } },
    { "Arena Rock", "Arena Rock - Punchy Mid-Forward", { -22.4f, -20.4f, -23.5f, -28.0f, -30.5f, -32.5f, -37.0f, -45.6f } },
    { "Arena Rock", "Arena Rock - Wide & Polished", { -22.6f, -20.6f, -23.5f, -28.0f, -30.5f, -32.5f, -37.0f, -45.4f } },
    { "Arena Rock", "Arena Rock - Bright & Airy Edge", { -22.7f, -20.6f, -23.6f, -28.0f, -30.5f, -32.4f, -36.8f, -45.3f } },
    { "Arena Rock", "Arena Rock - Driven & Energetic", { -22.8f, -20.8f, -23.6f, -28.0f, -30.4f, -32.4f, -36.8f, -45.2f } },
    { "Arena Rock", "Arena Rock - Thick & Aggressive", { -23.0f, -20.8f, -23.7f, -28.1f, -30.4f, -32.3f, -36.6f, -45.0f } },
    { "Arena Rock", "Arena Rock - Loud Competitive", { -23.1f, -21.0f, -23.8f, -28.1f, -30.4f, -32.2f, -36.6f, -44.9f } },

    // --- Rock (10) ---
    { "Rock", "Rock - Open & Dynamic", { -22.9f, -21.0f, -23.2f, -27.4f, -30.1f, -33.3f, -38.4f, -47.1f } },
    { "Rock", "Rock - Warm & Natural", { -23.0f, -21.2f, -23.3f, -27.4f, -30.1f, -33.2f, -38.4f, -47.0f } },
    { "Rock", "Rock - Smooth Vintage Glue", { -23.2f, -21.2f, -23.4f, -27.4f, -30.0f, -33.2f, -38.2f, -46.8f } },
    { "Rock", "Rock - Balanced Radio Ready", { -23.3f, -21.4f, -23.4f, -27.5f, -30.0f, -33.1f, -38.2f, -46.7f } },
    { "Rock", "Rock - Punchy Mid-Forward", { -23.4f, -21.4f, -23.5f, -27.5f, -30.0f, -33.0f, -38.0f, -46.6f } },
    { "Rock", "Rock - Wide & Polished", { -23.6f, -21.6f, -23.5f, -27.5f, -30.0f, -33.0f, -38.0f, -46.4f } },
    { "Rock", "Rock - Bright & Airy Edge", { -23.7f, -21.6f, -23.6f, -27.5f, -30.0f, -32.9f, -37.8f, -46.3f } },
    { "Rock", "Rock - Driven & Energetic", { -23.8f, -21.8f, -23.6f, -27.6f, -30.0f, -32.8f, -37.8f, -46.2f } },
    { "Rock", "Rock - Thick & Aggressive", { -24.0f, -21.8f, -23.7f, -27.6f, -29.9f, -32.8f, -37.6f, -46.0f } },
    { "Rock", "Rock - Loud Competitive", { -24.1f, -22.0f, -23.8f, -27.6f, -29.9f, -32.7f, -37.6f, -45.9f } },

    // --- Alt Rock (10) ---
    { "Alt Rock", "Alt Rock - Open & Dynamic", { -23.4f, -21.0f, -22.7f, -26.9f, -29.6f, -32.3f, -38.0f, -46.6f } },
    { "Alt Rock", "Alt Rock - Warm & Natural", { -23.5f, -21.2f, -22.8f, -26.9f, -29.6f, -32.2f, -37.8f, -46.5f } },
    { "Alt Rock", "Alt Rock - Smooth Vintage Glue", { -23.6f, -21.2f, -22.8f, -27.0f, -29.6f, -32.2f, -37.8f, -46.4f } },
    { "Alt Rock", "Alt Rock - Balanced Radio Ready", { -23.8f, -21.4f, -22.9f, -27.0f, -29.5f, -32.1f, -37.6f, -46.2f } },
    { "Alt Rock", "Alt Rock - Punchy Mid-Forward", { -23.9f, -21.4f, -23.0f, -27.0f, -29.5f, -32.0f, -37.6f, -46.1f } },
    { "Alt Rock", "Alt Rock - Wide & Polished", { -24.1f, -21.6f, -23.0f, -27.0f, -29.5f, -32.0f, -37.4f, -45.9f } },
    { "Alt Rock", "Alt Rock - Bright & Airy Edge", { -24.2f, -21.6f, -23.1f, -27.0f, -29.5f, -31.9f, -37.4f, -45.8f } },
    { "Alt Rock", "Alt Rock - Driven & Energetic", { -24.4f, -21.8f, -23.2f, -27.0f, -29.4f, -31.8f, -37.2f, -45.6f } },
    { "Alt Rock", "Alt Rock - Thick & Aggressive", { -24.5f, -21.8f, -23.2f, -27.1f, -29.4f, -31.8f, -37.2f, -45.5f } },
    { "Alt Rock", "Alt Rock - Loud Competitive", { -24.6f, -22.0f, -23.3f, -27.1f, -29.4f, -31.7f, -37.0f, -45.4f } },

    // --- Modern Country (10) ---
    { "Modern Country", "Modern Country - Open & Dynamic", { -23.9f, -21.6f, -23.7f, -27.9f, -30.1f, -32.3f, -37.0f, -45.1f } },
    { "Modern Country", "Modern Country - Warm & Natural", { -24.0f, -21.6f, -23.8f, -27.9f, -30.1f, -32.2f, -36.8f, -45.0f } },
    { "Modern Country", "Modern Country - Smooth Vintage Glue", { -24.2f, -21.8f, -23.8f, -28.0f, -30.0f, -32.2f, -36.8f, -44.8f } },
    { "Modern Country", "Modern Country - Balanced Radio Ready", { -24.3f, -21.8f, -23.9f, -28.0f, -30.0f, -32.1f, -36.6f, -44.7f } },
    { "Modern Country", "Modern Country - Punchy Mid-Forward", { -24.4f, -22.0f, -24.0f, -28.0f, -30.0f, -32.0f, -36.6f, -44.6f } },
    { "Modern Country", "Modern Country - Wide & Polished", { -24.6f, -22.0f, -24.0f, -28.0f, -30.0f, -32.0f, -36.4f, -44.4f } },
    { "Modern Country", "Modern Country - Bright & Airy Edge", { -24.7f, -22.2f, -24.1f, -28.0f, -30.0f, -31.9f, -36.4f, -44.3f } },
    { "Modern Country", "Modern Country - Driven & Energetic", { -24.8f, -22.2f, -24.2f, -28.0f, -30.0f, -31.8f, -36.2f, -44.2f } },
    { "Modern Country", "Modern Country - Thick & Aggressive", { -25.0f, -22.4f, -24.2f, -28.1f, -29.9f, -31.8f, -36.2f, -44.0f } },
    { "Modern Country", "Modern Country - Loud Competitive", { -25.1f, -22.4f, -24.3f, -28.1f, -29.9f, -31.7f, -36.0f, -43.9f } },

    // --- Indie Rock (10) ---
    { "Indie Rock", "Indie Rock - Open & Dynamic", { -24.4f, -22.0f, -23.2f, -27.4f, -30.1f, -33.3f, -39.0f, -47.6f } },
    { "Indie Rock", "Indie Rock - Warm & Natural", { -24.5f, -22.2f, -23.3f, -27.4f, -30.1f, -33.2f, -38.8f, -47.5f } },
    { "Indie Rock", "Indie Rock - Smooth Vintage Glue", { -24.6f, -22.2f, -23.4f, -27.4f, -30.0f, -33.2f, -38.8f, -47.4f } },
    { "Indie Rock", "Indie Rock - Balanced Radio Ready", { -24.8f, -22.4f, -23.4f, -27.5f, -30.0f, -33.1f, -38.6f, -47.2f } },
    { "Indie Rock", "Indie Rock - Punchy Mid-Forward", { -24.9f, -22.4f, -23.5f, -27.5f, -30.0f, -33.0f, -38.6f, -47.1f } },
    { "Indie Rock", "Indie Rock - Wide & Polished", { -25.1f, -22.6f, -23.5f, -27.5f, -30.0f, -33.0f, -38.4f, -46.9f } },
    { "Indie Rock", "Indie Rock - Bright & Airy Edge", { -25.2f, -22.6f, -23.6f, -27.5f, -30.0f, -32.9f, -38.4f, -46.8f } },
    { "Indie Rock", "Indie Rock - Driven & Energetic", { -25.4f, -22.8f, -23.6f, -27.6f, -30.0f, -32.8f, -38.2f, -46.6f } },
    { "Indie Rock", "Indie Rock - Thick & Aggressive", { -25.5f, -22.8f, -23.7f, -27.6f, -29.9f, -32.8f, -38.2f, -46.5f } },
    { "Indie Rock", "Indie Rock - Loud Competitive", { -25.6f, -23.0f, -23.8f, -27.6f, -29.9f, -32.7f, -38.0f, -46.4f } },

    // --- Grunge Rock (10) ---
    { "Grunge Rock", "Grunge Rock - Open & Dynamic", { -22.4f, -20.0f, -22.2f, -26.4f, -29.1f, -31.8f, -38.0f, -47.1f } },
    { "Grunge Rock", "Grunge Rock - Warm & Natural", { -22.5f, -20.2f, -22.3f, -26.4f, -29.1f, -31.7f, -37.8f, -47.0f } },
    { "Grunge Rock", "Grunge Rock - Smooth Vintage Glue", { -22.6f, -20.2f, -22.4f, -26.4f, -29.0f, -31.6f, -37.8f, -46.8f } },
    { "Grunge Rock", "Grunge Rock - Balanced Radio Ready", { -22.8f, -20.4f, -22.4f, -26.5f, -29.0f, -31.6f, -37.6f, -46.7f } },
    { "Grunge Rock", "Grunge Rock - Punchy Mid-Forward", { -22.9f, -20.4f, -22.5f, -26.5f, -29.0f, -31.5f, -37.6f, -46.6f } },
    { "Grunge Rock", "Grunge Rock - Wide & Polished", { -23.1f, -20.6f, -22.5f, -26.5f, -29.0f, -31.5f, -37.4f, -46.4f } },
    { "Grunge Rock", "Grunge Rock - Bright & Airy Edge", { -23.2f, -20.6f, -22.6f, -26.5f, -29.0f, -31.4f, -37.4f, -46.3f } },
    { "Grunge Rock", "Grunge Rock - Driven & Energetic", { -23.4f, -20.8f, -22.6f, -26.6f, -29.0f, -31.4f, -37.2f, -46.2f } },
    { "Grunge Rock", "Grunge Rock - Thick & Aggressive", { -23.5f, -20.8f, -22.7f, -26.6f, -28.9f, -31.3f, -37.2f, -46.0f } },
    { "Grunge Rock", "Grunge Rock - Loud Competitive", { -23.6f, -21.0f, -22.8f, -26.6f, -28.9f, -31.2f, -37.0f, -45.9f } },

}};