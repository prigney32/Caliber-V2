# Calibre Master — Native VST3 / AU Plugin & Windows Installer for Fender Studio Pro

This package builds a native **VST3** (Windows & macOS), **AU** (macOS), and **Windows `.exe` Installer** (`CalibreMaster-Setup.exe`) for **Calibre Master** using **JUCE 8**, **CMake**, and **Inno Setup 6**. Your current mastering rack parameters have been baked in as the plugin's default startup preset.

> **Note on `.dll` vs `.vst3`:** On Windows, modern VST3 plugins are native 64-bit Windows DLL binaries stored with the `.vst3` extension inside `C:\Program Files\Common Files\VST3\Calibre Master.vst3\`. Fender Studio Pro scans that folder automatically.

## Included DSP Signal Chain
1. **Input Trim, Polarity & Mono Check**
2. **Parametric Mastering EQ** — High-Pass (28 Hz), Low Shelf, Low-Mid Bell, Presence Bell, Air Shelf
3. **Glue Bus Compressor** — Threshold, Ratio, Attack, Release, Makeup Gain, and Parallel Mix
4. **Harmonic Exciter** — Clean, Tweed, Tape 15 IPS, and Transformer saturation modes with Tone & Mix
5. **M/S Stereo Imager** — Mid/Side Width (0–200%), Side High-Pass Mono Maker, and Side Air Tilt
6. **True-Peak Brickwall Maximizer** — Input Push, Ceiling Clamp (-1.0 dBTP), and Release

---

## Option 1: Get `CalibreMaster-Setup.exe` Without Installing Visual Studio (GitHub Actions — Free)

1. Create a free repository on [github.com](https://github.com/new).
2. Upload all files inside the `CalibreMaster` folder (including the `.github` folder) to your new repository.
3. Click the **Actions** tab in GitHub — the **Build Windows VST3 & Installer (.exe)** workflow will run automatically on a Windows cloud server (takes ~4 minutes).
4. Open the completed run and download the **`CalibreMaster-Windows-Installer`** artifact.
5. Run **`CalibreMaster-Setup.exe`** — it installs `Calibre Master.vst3` directly into `C:\Program Files\Common Files\VST3\` (or any custom VST3 folder you pick).

---

## Option 2: Build Locally on Windows (Creates VST3 + Optional `.exe` Installer)
**Prerequisites:** Visual Studio 2022 Community (check *Desktop development with C++*), CMake, and optionally Inno Setup 6 (to output `dist\CalibreMaster-Setup.exe`).

1. Right-click `build-windows.bat` and select **Run as administrator**.
2. It compiles `Calibre Master.vst3`, copies it directly into `C:\Program Files\Common Files\VST3\`, and builds `dist\CalibreMaster-Setup.exe` if Inno Setup 6 is installed.

---

## Option 3: Build Locally on macOS (VST3 + AU)
**Prerequisites:** Xcode Command Line Tools (`xcode-select --install`) and CMake (`brew install cmake`).

```bash
cd CalibreMaster
chmod +x build-macos.sh
./build-macos.sh
```

---

## Loading in Fender Studio Pro
1. Open **Fender Studio Pro**.
2. Go to **Settings → Locations → VST Plug-Ins** and click **Update Plug-ins** (or restart Fender Studio Pro).
3. In the Browser under **Effects → Calibre Audio**, drag **Calibre Master** onto your **Main Out** channel (Song Page) or **Master Section** (Project Page).
