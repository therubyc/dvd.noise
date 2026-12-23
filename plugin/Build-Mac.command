#!/bin/bash
set -eu
cd "$(dirname "$0")"
command -v cmake >/dev/null || { echo "Install CMake 3.22+ first"; exit 1; }
xcode-select -p >/dev/null
if [ ! -d JUCE ]; then
  git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git JUCE
fi
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DJUCE_DIR="$PWD/JUCE"
cmake --build build --config Release -j 4
./build/Check
echo "Build: $PWD/build/Noise_artefacts/Release/VST3/dvd.noise.vst3"
