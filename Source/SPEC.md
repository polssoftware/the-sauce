# THE SAUCE — VST3 Plugin Development

## 1. Project Overview

- **Plugin Name:** The Sauce
- **Developer:** polS Software
- **Version:** v1.0.0
- **Plugin Type:** Placebo Audio Processor / Satirical Audio Effect
- **Format:** VST3
- **Programming Language:** C++17 or newer
- **Framework:** JUCE
- **Build System:** CMake
- **Platform:** Windows 10/11 64-bit
- **Supported DAWs:** FL Studio, REAPER, Cakewalk Sonar, Cakewalk Next, Ableton Live, and other compatible VST3 hosts.

## 2. Main Objective

Create a fake premium audio processing plugin that looks like it costs $299 but does absolutely nothing to the incoming audio.

The plugin is a satire of expensive audio plugins, underground rap recording sessions, unreasonable mixing requests, audiophile terminology, and placebo effects in music production.

The entire development focus should be on the graphical interface, animations, visualizers, controls, and comedic features rather than audio processing.

The plugin must:

- Never modify incoming audio.
- Never generate audio.
- Never adjust volume.
- Never apply equalization.
- Never apply compression.
- Never apply pitch correction.
- Never introduce distortion.
- Never introduce latency.
- Never change stereo information.
- Never add noise.
- Never affect the exported audio.

Every audio sample entering the plugin must leave the plugin completely unchanged, regardless of any parameter, preset, or setting.

## 3. GUI Design

Create an extremely luxurious, modern, professional audio plugin interface.

Take visual inspiration from:

- The God Particle
- FabFilter Pro-Q
- iZotope Ozone
- Slate Digital
- UAD mastering plugins
- Expensive analog mastering equipment
- Futuristic scientific instruments

Do not directly copy any existing plugin's interface, branding, or graphical assets.

### Visual Style

- Premium matte-black and charcoal background.
- Brushed metallic knobs.
- Subtle gold and platinum accents.
- High-quality glass-like panels.
- Soft ambient lighting.
- Smooth gradients.
- Animated reflections.
- Thin, elegant typography.
- Subtle shadows and depth.
- High-resolution vector graphics.
- Smooth 60 FPS animations where performance allows.
- Resizable interface.
- Optional light mode.
- Customizable accent colors.

The interface should look unnecessarily expensive and overengineered for what it actually does.

## 4. Main Interface Layout

### Top Header

Include:

- Large THE SAUCE branding.
- Preset dropdown menu.
- Previous and next preset buttons.
- Favorite preset button.
- Undo and redo buttons.
- A/B comparison button.
- Randomize button represented by a dice icon.
- Settings button.
- Power/bypass button.

Add a small subtitle beneath the branding:

**Psychoacoustic Perception Enhancement System**

### Central Display

The main centerpiece should be a large, animated, three-dimensional-looking orb called the Sauce Core.

Surround the orb with professional-looking spectrum analyzers, frequency graphs, floating particles, and scientific measurements.

### Bottom Controls

Place six large premium knobs horizontally beneath the central display:

1. MASTER
2. SMOOTH
3. SHINE
4. PUNCH
5. TUNE
6. SAUCE

Place a smaller IN knob on the far left and a smaller OUT knob on the far right.

Include stereo input and output level meters.

## 5. Main Knobs

All knobs must be interactive, automatable, and visually responsive. However, none of them should affect the audio.

| Knob | Fake Function | Visual Function |
|---|---|---|
| Master | Overall sonic enhancement | Controls the intensity of the entire interface |
| Smooth | Removes unwanted harshness | Smooths the animated particles and graphs |
| Shine | Adds premium high-end clarity | Increases brightness and glowing effects |
| Punch | Enhances transient impact | Increases the strength of visual pulses |
| Tune | Improves harmonic and vocal accuracy | Changes the rotation and shape of the Sauce Core |
| Sauce | Adds industry-standard sauce | Controls overall visual complexity and particle density |
| In | Input gain | Changes displayed knob value only |
| Out | Output gain | Changes displayed knob value only |

### Knob Behavior

- Main knobs range from 0% to 100%.
- IN and OUT display values from -24 dB to +24 dB.
- Double-click resets a knob to its default value.
- Right-click allows manual numerical entry.
- Shift-drag allows fine adjustment.
- All knobs support DAW automation.
- Knobs feature smooth animated value transitions.
- Knob rings glow according to their current value.
- Each knob displays a professional-sounding tooltip.

Example tooltips:

- Master: Optimizes the global psychoacoustic response.
- Smooth: Reduces perceived spectral friction.
- Shine: Enhances upper harmonic luminosity.
- Punch: Maximizes transient confidence.
- Tune: Aligns perceived harmonic intention.
- Sauce: Introduces proprietary multidimensional sauce.
- In: Calibrates perceived input energy.
- Out: Optimizes final sonic presentation.

These descriptions are intentionally fictional.

## 6. Sauce Core Animation

Create a large animated orb in the center of the plugin.

The Sauce Core should resemble a combination of a futuristic energy reactor, a liquid metallic sphere, and a scientific audio visualization.

Include:

- Rotating concentric rings.
- Liquid metallic surfaces.
- Floating particles.
- Glowing energy waves.
- Animated wireframes.
- Reactive lighting.
- Orbital particles.
- Frequency-reactive deformation.
- Bass-reactive pulses.
- High-frequency sparkles.
- Smooth idle animations when no audio is playing.
- Dynamic color transitions.

The orb should react to incoming audio using read-only audio analysis.

Increasing the Sauce knob should make the orb increasingly dramatic without changing the audio.

At 100% Sauce:

- Increase particle density.
- Increase visual glow.
- Add additional orbital rings.
- Increase animation complexity.
- Display a subtle notification reading **Maximum Sauce Achieved**.

## 7. Visualizers

Include multiple professional-looking visualizers that can be switched through a small display menu.

### Real Audio Analysis

These visualizers should accurately analyze incoming audio without modifying it:

- Real-time spectrum analyzer.
- Oscilloscope.
- Stereo vectorscope.
- Stereo correlation meter.
- Spectrogram.
- Peak meter.
- RMS meter.
- VU meter.
- Stereo input/output dB meters.

Input and output meters must always measure the same unmodified signal.

### Fictional Visualizers

Include additional decorative visualizers that look scientifically advanced but represent fictional measurements.

- Harmonic Sauce Distribution.
- Perceived Clarity Curve.
- Industry Standard Analyzer.
- Spectral Confidence Graph.
- Psychoacoustic Alignment Matrix.
- Vocal Aura Analyzer.
- Musical Potential Heatmap.
- Platinum Frequency Distribution.
- Emotional Frequency Response.
- Transient Confidence Analyzer.

Fake visualizers should respond to knob adjustments, presets, and incoming audio activity.

They must remain entirely separate from actual audio processing.

## 8. Fictional Performance Metrics

Display several animated numerical measurements around the Sauce Core.

Examples:

- Sauce Density: 87.4%
- Industry Standard: 98.2%
- Vocal Aura: 94.6%
- Platinum Potential: 76.3%
- Mix Confidence: 99.1%
- Harmonic Alignment: 96.8%
- Perceived Expensiveness: 92.4%
- Underground Authenticity: 84.7%
- Billboard Readiness: 68.2%
- Label Interest: 12.6%
- Engineer Patience: 3.1%

These values should change smoothly based on knob positions, preset selection, and decorative animation logic.

They must not represent actual assessments of audio quality or commercial potential.

## 9. Additional Gimmick Features

Add an expandable Advanced menu containing unnecessary but professional-looking features.

### Processing Quality

Allow users to select:

- Standard
- High Quality
- Ultra HD
- Analog
- Platinum
- Industry Standard
- Unnecessarily Expensive

These options only change visual presentation.

### Oversampling

Include selectable oversampling settings:

- Off
- 2x
- 4x
- 8x
- 16x
- 32x
- 64x
- 128x
- 1024x
- Trust Me Bro

No actual audio oversampling should occur.

### Fictional Processing Toggles

Include toggle buttons for:

- Analog Warmth
- Digital Clarity
- AI Enhancement
- Neural Processing
- Harmonic Intelligence
- Quantum Audio
- Industry Standard Mode
- Secret Sauce
- Grammy Mode
- Platinum Mode
- Analog Glue
- Emotional Processing
- Phase Confidence
- Label Ready
- Underground Mode
- Main Character Mode

Each toggle should have its own subtle visual response.

### Analog Modeling

Include a menu of fictional hardware models:

- Vintage 1972
- British Console
- German Mastering
- Japanese Precision
- Unreleased Prototype
- Engineer's Secret
- $10,000 Signal Chain
- Laptop Speakers
- Studio That Charges $150 an Hour

Changing models should alter the GUI's accent colors and decorative visualizers only.

## 10. Special Buttons

### AI Master

Add an AI Master button.

When pressed:

1. Display an animated scanning sequence.
2. Analyze incoming audio for visual purposes.
3. Display fictional processing messages.
4. Randomize the six main knobs.
5. Display **Your track has been professionally enhanced.**

The audio must remain completely unchanged.

Example scanning messages:

- Analyzing harmonic intention...
- Detecting industry-standard frequencies...
- Calculating vocal aura...
- Removing perceived amateurism...
- Locating missing sauce...
- Aligning emotional transients...
- Consulting imaginary audio engineers...
- Finalizing platinum potential...

### Auto Gain

Add an Auto Gain toggle that lights up when enabled.

It must not perform gain compensation.

### Analog Calibration

Add a Calibrate button that displays an animated progress bar and randomly selects a fictional calibration result.

### A/B Comparison

Allow users to compare two independent sets of knob positions.

Both settings must produce identical audio.

### Blind Test

Add a blind listening test mode that asks users which version sounds better.

Both versions must be identical.

After completing the test, display:

**Congratulations. You have successfully compared the same audio.**

### Engineer Mode

Add a button that temporarily makes the interface look significantly more complicated by displaying additional graphs, technical terminology, and fictional measurements.

### Trust Me Bro Mode

When enabled:

- Hide selected numerical measurements.
- Increase visual glow.
- Display a gold TRUST ME BRO indicator.
- Add the message: **It's more of a feeling than something you can measure.**

### Null Test

Include a real null-test feature that compares the incoming and outgoing audio.

Display:

**100% Signal Integrity — 0 Samples Modified**

This confirms that the plugin is functioning exactly as intended.

## 11. Preset System

Include a professional preset browser with:

- Factory presets.
- User presets.
- Favorites.
- Recently used presets.
- Search functionality.
- Previous and next buttons.
- Save preset.
- Rename preset.
- Delete user preset.
- Random preset selection.

Every factory preset must contain a different combination of knob values, visualizer settings, accent colors, animation styles, and fictional processing settings.

Factory preset values should be randomly generated during development and saved as fixed, recallable settings.

Loading the same preset should restore the same values every time.

No preset may change the audio.

### Default Preset

- Init — No Sauce

### Factory Presets

Include all of the following preset names exactly as written:

1. Make it sound purple
2. Make it sound blue
3. Make it sound red
4. Make it sound green
5. Make me sound like a girl
6. Make it sound less happy
7. Make it sound darker
8. Make it sound on beat
9. Make it sound like my bandlab preset
10. Make the 808s louder
11. Remove the producer tag
12. Juice up the hi hats
13. Put reverb on the kick and bass
14. Fix my apple earbuds recording
15. Can u plug in my at2020 in instead?
16. Can u put soundgoodizer on?
17. Make me sound like carti
18. Make me sound like osamason
19. Make me sound like drake
20. Make me sound like travis
21. Make the autotune stronger
22. Boost my 8khz by 7db
23. Add that ghost reverb thing
24. Add that underwater effect
25. Add that reverse effect
26. Vocal my chops right there
27. Layer 3 808s there
28. Make it go left and right
29. Make it sound less like a video game
30. Remake the beat i dont have a license
31. Let me punch in
32. When this blows up im gonna pay u

### Additional Factory Presets

Add a separate category called Engineer's Nightmare.

- Make it sound expensive
- Make it sound more underground
- Make it sound more mainstream
- Make it sound like the snippet
- Make it sound like the leak
- Make it sound unreleased
- Make it sound like 2016
- Make it sound like a million dollars
- Make it sound louder but not louder
- Turn me up without turning me up
- Make it distorted but clean
- Make it raw but professional
- Make it sound like a real studio
- Make it sound like im signed
- Make my voice deeper but keep it the same
- Take the room out of my room recording
- Make the beat less copyrighted
- Can you unmix the beat?
- Make it sound good on TikTok
- Make it hit harder on my phone
- My other engineer did it better
- My friend said the mix is muddy
- The YouTube tutorial said to do this
- Can you mix this real quick?
- I only have the MP3
- I recorded everything on one track
- I recorded with the beat playing out loud
- I already mastered it in BandLab
- Put the preset on the master
- Make it sound like the reference but different
- Dont change anything but make it better
- Bro this is gonna go crazy
- Exposure is payment
- Final Mix
- Final Mix 2
- Final Mix FINAL
- Final Mix FINAL Actually Final

## 12. Preset-Specific Visual Behavior

Give certain presets unique visual gimmicks.

- **Make it sound purple:** Purple lighting and particles.
- **Make it sound blue:** Blue lighting and flowing energy.
- **Make it sound red:** Aggressive red lighting and intense pulses.
- **Make it sound green:** Emerald lighting and analog-style meters.
- **Make me sound like a girl:** Pink and lavender lighting.
- **Make it sound darker:** Dim lighting and dark particles.
- **Make it sound less happy:** Desaturated interface and slower animations.
- **Make it sound on beat:** BPM-synchronized visual pulses.
- **Make the 808s louder:** Dramatic bass-reactive orb movement.
- **Remove the producer tag:** Display a fictional tag detection scanner.
- **Fix my apple earbuds recording:** Display a fictional microphone restoration sequence.
- **Make the autotune stronger:** Display a decorative pitch correction graph.
- **Boost my 8khz by 7db:** Display a fake EQ curve with a +7 dB boost at 8 kHz.
- **Add that ghost reverb thing:** Add transparent trailing particles.
- **Add that underwater effect:** Add underwater-style distortion to the visualizer.
- **Add that reverse effect:** Reverse the direction of decorative animations.
- **Make it go left and right:** Animate particles across the stereo field.
- **Let me punch in:** Display a flashing recording indicator without starting recording.
- **When this blows up im gonna pay u:** Display a fictional invoice marked Payment Pending.

All changes are visual only.

## 13. Randomization

Include a dice button that randomizes:

- All six main knobs.
- Fictional processing toggles.
- Visualizer mode.
- Sauce Core appearance.
- Accent colors.
- Fictional performance metrics.

Include three randomization modes:

- Subtle Sauce
- Extra Sauce
- Absolutely Lost in the Sauce

Include an Undo Randomize function.

## 14. Hidden Easter Eggs

Add several optional hidden interactions.

### Sauce Overload

When all six main knobs reach 100%, display:

**You are officially lost in the sauce.**

Activate a special gold and rainbow animation.

### Zero Sauce

When all six knobs reach 0%, display:

**Still sounds exactly the same.**

### Secret Developer Mode

Clicking THE SAUCE logo five times reveals:

- Actual DSP Processing: 0%
- Audio Samples Modified: 0
- Real Latency: 0 Samples
- Actual Sauce Added: 0%
- Placebo Processing: 100%
- Marketing Budget: 100%

### Premium License

Add a decorative license panel displaying:

- Product Value: $299.99
- Your Price: $0.00
- License: Unlimited Sauce
- Subscription: Emotionally Expensive

No actual payment, activation, account, or subscription system is required.

### Engineer Patience Meter

Every time a preset is changed, slightly reduce the fictional Engineer Patience meter.

When it reaches 0%, display:

**The engineer has left the session.**

Resetting the plugin restores the meter.

### Invoice Generator

Add a fictional invoice popup that calculates imaginary studio charges based on the number of knob adjustments.

Example:

- Turning up the Sauce: $50
- Adding more Shine: $75
- Emergency AI Mastering: $150
- Industry Standard Processing: $299
- Emotional Damage: $500
- Total Amount Due: $1,074

Clearly mark the invoice as fictional.

## 15. Settings

Include:

- Dark/light theme.
- Accent color selection.
- Animation quality.
- Animation frame rate.
- Reduced motion mode.
- Visualizer sensitivity.
- Visualizer refresh rate.
- GUI scaling from 75% to 200%.
- Enable/disable Easter eggs.
- Enable/disable fictional notifications.
- Reset all settings.
- About page.
- GitHub link.
- Version number.

Persist user preferences when the plugin is closed and reopened.

## 16. Technical Requirements

The plugin must implement a transparent audio pass-through architecture.

- Do not apply gain multiplication.
- Do not apply filters.
- Do not apply dynamics processing.
- Do not apply pitch shifting.
- Do not perform actual oversampling.
- Do not apply stereo processing.
- Do not introduce delay or buffering into the audio path.
- Report zero samples of latency.
- Support mono and stereo configurations.
- Support sample rates from 44.1 kHz to 192 kHz.
- Support variable DAW buffer sizes.
- Support multiple plugin instances.
- Support DAW parameter automation.
- Support saving and restoring plugin states.
- Support offline rendering.
- Preserve incoming floating-point audio samples exactly.

Real audio analysis must be performed using read-only access to the incoming signal.

Keep visualization processing separate from the audio thread using appropriate lock-free communication.

Avoid memory allocations, mutex locks, GUI rendering, and expensive calculations on the audio thread.

Reduce or suspend visualizer processing when the plugin interface is closed.

## 17. Audio Verification

Test the plugin using:

- Vocals.
- Complete songs.
- Instrumentals.
- White noise.
- Pink noise.
- Sine waves.
- Frequency sweeps.
- Silence.
- Mono and stereo audio.

Perform sample-by-sample comparisons and null tests at different sample rates and buffer sizes.

Test all presets, knob values, automation, processing toggles, quality modes, and bypass states.

Every test must confirm that the input and output audio are identical.

The plugin must never produce sound when the input is silent.

## 18. Branding and Marketing

Use intentionally exaggerated fictional marketing terminology.

### Main Tagline

**All the sauce. None of the processing.**

### Alternative Taglines

- Your mix, but psychologically better.
- Hear the difference. Or don't.
- The industry standard for doing absolutely nothing.
- Zero latency. Zero processing. Maximum confidence.
- Analog warmth without the analog or the warmth.
- Mastering the art of not mastering.
- Powered by proprietary placebo technology.
- 100% transparent. Suspiciously transparent.
- Finally, a plugin that respects your original signal.
- Your favorite engineer's favorite imaginary plugin.
- Designed to be seen, not heard.

### About Page Disclaimer

The Sauce is a satirical audio plugin. All processing controls, enhancement features, fictional measurements, and artist-inspired presets are for entertainment purposes only.

The Sauce does not modify, enhance, generate, or process audio beyond read-only visualization and analysis.

It is not affiliated with any referenced artists, audio companies, or hardware manufacturers.

## 19. Deliverables

Provide:

- Complete C++ JUCE source code.
- CMake build configuration.
- Compiled Windows 64-bit VST3 plugin.
- GitHub-ready source folder.
- Release ZIP containing the compiled VST3.
- Build instructions.
- Installation instructions.
- README explaining the plugin's purpose.
- Audio transparency and null-test verification results.

The finished plugin should look and feel like a legitimate, expensive, professional audio plugin while being completely useless as an audio processor.

Prioritize visual quality, smooth animations, professional presentation, comedic details, and perfect audio transparency.

The only thing The Sauce should change is the user's confidence in their mix.
