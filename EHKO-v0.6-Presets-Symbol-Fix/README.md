# EHKO — Stereo Tape Delay / v0.6

An original JUCE VST3 delay effect made for wide echoes, tape-style pitch sweeps, slapback, dub self-oscillation and gritty textures. Original inverted black-and-cream pencil editor with Baby Doll lettering and yellow-to-red active controls, based on the visual direction supplied for DIP.

## GitHub build (Windows x64)
1. Create a new GitHub repository, e.g. EHKO-VST3. Make it private if you don't want the source public.
2. Extract the source ZIP and upload the **contents**, not the containing EHKO directory. The repository root must contain CMakeLists.txt, Source, Tests, and .github/workflows/build-vst3.yml. Ensure the hidden .github folder is included.
3. Open Actions → Build EHKO VST3 → Run workflow (or push to trigger a build).
4. After the successful run, download the EHKO-Windows-x64 artifact. Extract the downloaded artifact ZIP, then the inner EHKO-Windows-x64.zip. Copy the entire EHKO.vst3 folder to C:\Program Files\Common Files\VST3.
5. Restart/rescan your DAW and load EHKO as an audio effect. It is not a MIDI instrument. To uninstall, remove this bundle.

The workflow downloads JUCE 8.0.6, runs DSP tests, compiles a 64-bit Windows VST3, then packages the bundle. The workflow does not publish anything publicly or use repository secrets. Consult the JUCE licensing terms before distributing the plugin commercially. The included user-supplied Baby Doll typeface is marked free for personal use only; keep this project private, and obtain the font designer’s permission before public or commercial distribution. The brand is Amuze Audio, with the supplied white logo embedded in the editor; existing plugin IDs were retained to preserve host session identity.

## Controls
- TIME: 1–3500 ms, smoothed ~55 ms for tape-style pitch changes. MS is manual, HOST follows the host's BPM, BPM uses the manual BPM. Division supports dotted and triplet values. Tap twice or more for manual tempo.
- FEEDBACK: 0–200%. The loop has a unity low-level region and bounded soft knee to sustain dub feedback. **Start with low output gain when exploring >100% feedback**; self-oscillation can be loud and is intentionally persistent.
- MIX: 0–100%, linear dry/wet blend. At analog OFF, 0% is transparent when trims are 0 dB.
- HP/LP: Independent first-order filters in the feedback path, 20 Hz–20 kHz, switchable bypass. LINK moves their cutoff ratio together while dragging; single-filter automation is linked in DSP as well (automation-derived effective values are not written back into the other parameter).
- PING-PONG: mono-summed input feeds left, then crosses to the right and back. Dry remains stereo. For audible alternating repeats use a stereo track.
- MODULATION: rate .1–6000 Hz, depth 0–100%. Maximum delay excursion is the lesser of 20 ms or 48% of the delay. SYNC follows manual or host tempo, with a separate division. STEREO adds 90° of phase offset.
- LO-FI: ~11 kHz sample/hold and 9-bit-equivalent quantization plus low-pass coloration in the loop.
- Ø LEFT / Ø RIGHT: invert wet-output polarity independently, without modifying the loop.
- ANALOG: OFF / I soft / II amber / III air / IV worn. Original saturation, harmonic asymmetry, frequency tilt and very low-level noise applied to the mixed signal, including dry.
- INPUT/OUTPUT: ±18 dB. Output is not a brickwall limiter.
- MUTE INPUT: exposed to the DAW as **Mute delay input**. Mutes only fresh audio entering the delay, preserving the dry path (according to MIX) and existing feedback/tails. Both on/off transitions use a ~5 ms ramp to avoid a hard discontinuity. Automation is read once per audio block and smoothed per sample. Default: off. Automate brief off windows to throw single vocal words or notes into the delay.
- CIRCULAR WAVEFORM: the centerpiece of the revised editor (496 px diameter versus 222 px in v0.4, approximately 5× the visible area). Live rolling ~256 ms history, white outer trace = feed entering the delay after mute and input trim; amber inner trace = wet echo before mix/analog/output trim. The stereo channel with greater absolute magnitude supplies each signed peak bucket (~1 ms), avoiding stereo cancellation. Time advances clockwise; the display compresses amplitude visually for legibility. A narrow seam marks the newest/oldest boundary. IN/OUT meters reflect actual block peaks. The preview picture illustrates an example muted state rather than a DAW screenshot. The mute switch is directly beneath the scope; timing/feedback controls are on the left, filters and levels on the right.

## Local build
Install CMake 3.22+, Git, Visual Studio 2022 with the Desktop C++ workload, then:
```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target EHKO_VST3
```
For DSP-only builds, use -DEHKO_BUILD_PLUGIN=OFF with CMake, or compile Tests/dsp_tests.cpp directly (C++17).

## Status
v0.6 factory preset release (same scope-centered interface with a factory preset menu in the header). Standalone C++ tests verified local delay timing, repeat levels, ping-pong, bounded sustained feedback, dry transparency, sync, extreme modulation, mute automation (including preserved dry audio/tail, muted new repeats and unmute) and scope history ordering. The VST3 and graphical editor still need the first GitHub Actions compile and DAW smoke test. The project does not claim to emulate any proprietary algorithm or reproduce another plugin's interface.

## Factory presets (v0.6)
The exact twelve JSON recipes live in `presets/h-delay-inspired/`, indexed by
`manifest.json` and validated against the bundled draft-07 `schema.json`.
The checked-in `Source/FactoryPresets.h` bank is generated from those JSON files
using `python Tools/generate_factory_presets.py`. The VST3 embeds the data at
compile time; users do not need to install loose JSON files. Select INSERT or
SEND (100% wet) variations using the FACTORY PRESETS dropdown in the header.
Each preset changes the ordinary automatable parameters and the added
feedback limiter, feedback drive, ceiling, lo-fi rate and L/R time offsets.
Editing a parameter changes the display to CUSTOM / EDITED. Preset identity and
parameter state are saved with the DAW session. Host program count remains
unchanged; use the internal factory browser.
The 20 Hz HP and 20 kHz LP endpoints map to filter bypass, disabled modulation
maps to zero depth, and signed stereo offsets are relative to the nominal delay.
The lo-fi sample/hold rate is approximate (integer sample buckets).
The preset limiter bounds the delay writes, not the final output, and the
original bounded feedback path remains active when the preset limiter is off.
Kingston Dub Feedback intentionally sustains above 100% feedback: lower your
monitor level first. These are original recipes inspired by common delay
archetypes, not copied proprietary presets.

### GitHub update
Upload the extracted folder as `EHKO-v0.6-Presets` (or replace your existing
source folder) and replace the top-level `.github/workflows/build-vst3.yml` with
the workflow included here. It selects the new factory-preset source, not older
folders. GitHub must compile and the DAW must be smoke-tested before distribution.

### Symbol rendering hotfix
The phase-reverse sign and bullet separators use explicit Unicode code points or ASCII UTF-8 escapes, plus the system sans-serif font for those glyphs. Baby Doll remains the main font. MSVC uses /utf-8. The v0.6 workflow and plugin identity remain unchanged.
