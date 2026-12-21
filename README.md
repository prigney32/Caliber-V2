# Caliber Master

A modern, mastering-grade **VST3 & Standalone** audio plugin for Windows built with **JUCE** and **C++**.

## Mastering Chain (Modules 01-05)
- **01. 64-Bit Precision EQ & Tonal Zones** - Multi-band EQ with Band Solo, Flatten, Pre-Trace, and **120 Tonal Zone Target Curves**.
- **02. Glue Compressor** - Program-dependent dual-stage release, variable stereo link, sidechain HPF, and parallel mix.
- **03. Harmonic Exciter** - Multi-mode saturation (Clean, Tweed, Tape, Transformer) with drive-linked auto-gain compensation.
- **04. M/S Stereo Imager** - Side Mono-Maker HPF, Side Air Tilt, Dynamic Transient Focus, bold 2.2 kHz Split-Band Air Width with harmonic sheen, and Phase-Correlation Guard.
- **05. 4x Oversampled True-Peak Brickwall Maximizer** - 4x oversampling with 3.0 ms lookahead and a pre-limiter 4x oversampled soft-clipper.

## Track Print (Tonal Reference Matching)
- Analyzes your mix across the 8 **Tonal Zone** frequency bands (30 Hz to 16 kHz) and compares its normalized balance against the target reference curve.
- Displays smoothed **Track Print offset guidance** (±4.5 dB per band) directly over the spectrum analyzer so you can see where your mix is heavy or lacking.
- One-click **apply** translates those offsets into gentle, musical EQ adjustments as a fast starting point for your master.

## Master Output Utilities
- 25 Hz DC Blocker, 2nd-Order 16-Bit Dither, A/B Comparison Slots, Phase Invert, and Swap L/R.

## Preset System (120 Synced Presets)
All Global, Zone (Modules 01-05), and Tonal Zone dropdowns share the same 1-for-1 folder structure and descriptive naming:
- **Mastering** (10 presets)
- **Instruments** (50 presets) - Vocals, Guitar, Bass, Keys, Drums (10 each)
- **Genre Mastering Suites** (60 presets) - Arena Rock, Rock, Alt Rock, Modern Country, Indie Rock, Grunge Rock (10 progressive voicings each from *Open & Dynamic* to *Loud Competitive*)

## Build & Deploy
Run locally on Windows:

```powershell
powershell -ExecutionPolicy Bypass -File "C:\Dev\Caliber-Master\build_and_deploy.ps1"
```

GitHub Actions automatically builds the Windows VST3, Standalone .exe, and Windows Installer (.exe) with Start Menu and Desktop shortcuts on every push to main.
