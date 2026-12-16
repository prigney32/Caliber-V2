# Calibre Master — Full-Parity Native VST3 / AU Plugin & Windows Installer

This source package builds the full native **VST3** (Windows & macOS), **AU** (macOS), and **Windows `.exe` Installer** (`CalibreMaster-Setup.exe`) of **Calibre Master** using **JUCE 8**, **CMake**, and **Inno Setup 6**, with 100% DSP and UI parity with the web mastering suite, embedded beach background artwork (`Assets/background.jpg`), and your current rack parameters baked in as the default startup preset.

## Full-Parity DSP Engine & UI Features
- **Interactive 20 Hz – 20 kHz Spectrum Analyzer & Draggable 7-Band EQ** — Real-time Pre/Post FFT overlay, Peak-Hold trace, exact IIR transfer curve, draggable HPF + 7 multi-band nodes, scroll-wheel Q adjustment on Bell bands, double-click flatten, and hover frequency/dB crosshair HUD.
- **01. Multi-Band Mastering EQ (7 Bands + HPF)** — Dedicated module preset picker (10 presets: Mastering + Vocals, Guitar, Piano, Drums, Bass), HPF (28 Hz), and 7 independent bands (Sub, Bass, Low-Mid, Mid, Upper-Mid, Presence, Air) each with Band Active toggle, selectable Low Shelf / Bell / High Shelf filter type, Frequency, Gain, and Q Width.
- **Input & Output Trim** — Input Gain, Output Trim, Polarity Invert (180°), L/R Channel Swap, Mono Sum Check, and Monitor Dim (-12 dB).
- **02. Glue Bus Compressor** — Dedicated module preset picker (11 presets: Mastering + Vocals, Guitar, Piano, Drums, Bass), stereo-linked soft-knee VCA bus compressor with Threshold, Ratio, Attack, Release, Knee, Makeup Gain, Parallel Mix, and Gain Reduction metering.
- **03. Harmonic Exciter** — Dedicated module preset picker (11 presets: Mastering + Vocals, Guitar, Piano, Drums, Bass), 4x oversampled polyphase IIR saturation (with DAW PDC latency reporting) in Clean, Tweed, Tape 15 IPS, and Transformer modes + Tone & Mix.
- **04. M/S Stereo Imager** — Dedicated module preset picker (11 presets: Mastering + Vocals, Guitar, Piano, Drums, Bass), Mid/Side Width (0–200%), Side High-Pass Mono Maker, and Side Air Tilt.
- **05. True-Peak Brickwall Maximizer** — Dedicated module preset picker (11 presets: Mastering + Vocals, Guitar, Piano, Drums, Bass), Maximizer Push (0–18 dB), True-Peak Ceiling (-1.0 dBTP), Release, and quick ceiling presets (-1.0 / -0.5 / -0.3 dBTP).
- **Broadcast Metering & Loudness Scope View** — Vertical L/R Peak + RMS + CMP/LIM GR bars, ITU-R BS.1770 K-weighted Momentary / Short-Term / Integrated LUFS, cubic inter-sample True Peak Max, Dynamic PLR, phosphor Stereo Vectorscope + Phase Correlation meter, 6-band Spectral Energy readout, 5-platform Delivery Compliance Matrix, A/B slot compare, and 21 categorized global chain presets (6 Mastering + 15 Instrument presets across Vocals, Guitar, Piano, Drums, and Bass).

---

## Option 1: Build `CalibreMaster-Setup.exe` in the Cloud (No Visual Studio Needed)

1. Create a free repository on [github.com](https://github.com/new).
2. Upload all files inside `CaliberMaster` (including `.github/workflows/build-windows-installer.yml` and `Assets/background.jpg`).
3. Open the **Actions** tab — GitHub's Windows runner builds the VST3 and compiles **`CalibreMaster-Setup.exe`** automatically (~4 minutes).
4. Download the **`CaliberMaster-Windows-Installer`** artifact and run **`CalibreMaster-Setup.exe`** to install `Calibre Master.vst3` into `C:\Program Files\Common Files\VST3\`.

## Option 2: Build Locally on Windows
Right-click `build-windows.bat` and select **Run as administrator** (requires Visual Studio 2022 C++ Desktop + CMake; builds `dist\CalibreMaster-Setup.exe` automatically if Inno Setup 6 is installed).

## Option 3: Build Locally on macOS (VST3 + AU)
```bash
cd CaliberMaster
chmod +x build-macos.sh
./build-macos.sh
```

## Loading in Fender Studio Pro
1. Open **Fender Studio Pro → Settings → Locations → VST Plug-Ins → Update Plug-ins**.
2. Drag **Caliber Master** (under *Caliber Audio*) onto your **Main Out** or **Project Page Master Section**.
