# Worship Stage 0.1 — VST3 / Standalone starter

This is an early source-code foundation for a four-layer sample instrument. It is not yet a production-ready piano library or a compiled installer.

## Build automatically with GitHub Actions
1. Create a **public** repository on GitHub named `WorshipStage`.
2. Extract this ZIP on your computer.
3. Upload the **contents of the `WorshipStage` folder** to the repository root (so `CMakeLists.txt`, `Source/`, and `.github/` are at the top level).
4. Open the repository's **Actions** tab. If prompted, enable workflows.
5. Select **Build Worship Stage (Windows)** and click **Run workflow**, or push a commit to `main`.
6. When the run finishes, open it and download the artifact named `Worship-Stage-Windows-x64`.

The workflow uses a GitHub-hosted Windows runner, CMake, Visual Studio 2022 build tools, and downloads JUCE 8.0.6 during configuration. Public-repository standard GitHub-hosted runners are generally free; check GitHub's current usage limits and billing settings before relying on repeated builds.

## Manual build
Requires Windows 10/11 x64, Visual Studio 2022 with Desktop development with C++, Git, and CMake 3.22 or newer:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Target setup
- Windows 10/11, x64
- VST3 + Standalone
- JUCE 8.0.6
- C++17
- Target audio workflow: 48 kHz; the host controls the actual sample rate and bit depth
- WAV, AIFF and FLAC sample files supported by JUCE's basic audio formats

## Current prototype features
- Four independent sample layers.
- MIDI note input and stereo audio output.
- Per-layer level, attack and release controls.
- Load one sample file per layer.
- Plugin state stores sample file paths and layer settings.

## Important limitations of 0.1
- The sample loader currently maps one file across the full keyboard from MIDI note 0–127, rooted at middle C (MIDI 60). It is a prototype mapping, not a multisampled piano instrument.
- Attack/release changes reload the layer sample; this is acceptable for a prototype but must be redesigned before live use.
- The editor is a functional first-pass layout, not the final polished Montage-inspired UI.
- No commercial Montage, Nord Stage or Keyscape samples are included. Use original recordings or samples whose license explicitly permits use in a plugin.
- Production work remains: background sample loading, disk streaming, velocity zones, round robins, interpolation/anti-aliasing review, voice stealing, CPU profiling, and robust state restoration.

## Next milestone
Build a proper multisample instrument format with key zones and velocity layers, then implement background loading and disk streaming so large piano libraries do not need to fit entirely in RAM.
