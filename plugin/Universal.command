#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
command -v cmake >/dev/null || { echo "CMake 3.22+ required"; exit 1; }
xcode-select -p >/dev/null
if [ ! -d JUCE ]; then
  git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git JUCE
fi
cmake -S . -B universal -DCMAKE_BUILD_TYPE=Release -DJUCE_DIR="$PWD/JUCE" '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0
cmake --build universal --config Release -j 4
out="$PWD"
cd universal
./Check
cd Noise_artefacts/Release/VST3
lipo dvd.noise.vst3/Contents/MacOS/dvd.noise -verify_arch arm64 x86_64
codesign --force --deep --sign - dvd.noise.vst3
codesign --verify --deep --strict dvd.noise.vst3
ditto -c -k --keepParent dvd.noise.vst3 "$out/dvd.noise-Mac-Universal.zip"
echo "Ready: $out/dvd.noise-Mac-Universal.zip"
