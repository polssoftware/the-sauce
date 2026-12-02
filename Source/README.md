# The Sauce v1.0.0

The Sauce is a visual VST3 effect by polS Software. Its knobs, presets and studio tools control the interface. The input signal passes through unchanged, with zero reported latency.

## Install on Windows 10 or 11 (x64)

1. Extract this ZIP.
2. Copy the entire `The Sauce.vst3` bundle to `C:\Program Files\Common Files\VST3`.
3. Rescan VST3 plug-ins in your DAW, then insert **The Sauce** as an audio effect on a track or the master bus.

The bundle is a directory. Retain its internal structure when copying it. If Windows requests permission to copy into the system VST3 directory, use your normal administrator approval.

## Build from source

Install Visual Studio 2022 with **Desktop development with C++**, a Windows SDK, CMake 3.22 or newer, and Git. Run these commands from the source folder that contains CMakeLists.txt.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target TheSauce_VST3
```

CMake fetches JUCE 8.0.12. To use a local JUCE checkout, pass `-DJUCE_DIR=C:/path/to/JUCE` at configure time. The VST3 bundle is in `build/TheSauce_artefacts/Release/VST3/`. Review JUCE's licensing terms before distributing your own build.

## Audio verification

The optional VST3 host verifier is built with `-DSAUCE_BUILD_VERIFIER=ON`. Build the `SauceVerify` target and run it with the absolute path to the VST3 bundle. It loads the actual binary, opens the editor, and compares input and output sample bytes.

## Notes

- Open the Visualizer menu to switch between signal analysis displays.
- Select Advanced for rendering quality, orb detail, lighting, and materials.
- Find the 71 built-in presets in one list.
- Turn up the six main knobs to intensify the animated metal, reflections, and sparkles. Bypass greys out the interface and pauses visual motion.
- The Sauce is unaffiliated with the artists, audio companies and hardware manufacturers referenced in factory preset jokes.

Selected presets set their own accent color and start an original four-second animation loop. The TikTok preset alternates dance moves between loops. The video game preset uses a pixelated core, and the stereo-motion and ghost-reverb presets move the core horizontally.

