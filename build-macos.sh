#!/bin/bash
set -euo pipefail

echo "Configuring Calibre Master (VST3 + AU + Standalone) with CMake..."
cmake -B build -DCMAKE_BUILD_TYPE=Release

echo "Compiling Release binaries..."
cmake --build build --config Release --parallel

echo ""
echo "Build complete!"
echo "JUCE automatically installed the plugins to:"
echo "  VST3: ~/Library/Audio/Plug-Ins/VST3/Calibre Master.vst3"
echo "  AU:   ~/Library/Audio/Plug-Ins/Components/Calibre Master.component"
echo ""
echo "Open Fender Studio Pro -> Settings -> Locations -> VST Plug-Ins -> Update Plug-ins."
