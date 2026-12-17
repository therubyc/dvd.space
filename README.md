# dvd.space 0.5

Stereo reverb for Windows x64 · VST3

[Download the Windows VST3](https://github.com/therubyc/dvd.space/raw/refs/heads/main/downloads/dvd.space-0.5-Windows.zip) · [Builds](https://github.com/therubyc/dvd.space/actions/workflows/windows.yml) · [Rendering prompts](docs/Rendering.md)

![dvd.space showing Velvet](docs/dvd.space-05.png)

Extract the archive. Close your DAW and copy the complete `dvd.space.vst3` folder into `C:\Program Files\Common Files\VST3`. Replace the previous bundle in place. In Live, enable the VST3 system folder, rescan if necessary and add the effect to a stereo track.

## Playing the field

Drag a drawing or its label. Double-click to reset. Pick **Silver** for a plate, **Velvet** for an allpass ring, **Orbit** for a 16-line feedback network or **Memory** for an eight-line Hadamard network with quantised delay positions, reduced feedback precision and limited bandwidth. Increase Age to exaggerate the grain.

**Freeze** loops the most recent 560 ms of wet audio with overlapping windows. Press it while a tail is audible. **Thaw** returns to the live reverb. The dry path continues and the reverb keeps processing underneath. The audio buffer is volatile. Record the result to preserve it across reloads. The field illustrates settings and stops moving when frozen, when modulation is off or when Wander is zero.

**Advanced** swaps the bottom strip for four more controls. Use **Main** to return.

![Memory with Slow Regrowth](docs/dvd.space-05-advanced.png)

| Control | Effect |
| --- | --- |
| Early | Adds six reflections per side after predelay |
| Spacing | Spreads the taps across 10–160 ms |
| Colour | Darkens and soft-clips the feedback path, while Age colours the output |
| Bloom | Spreads the onset of the late tail over up to 480 ms |
| Duck | Attenuates wet audio under input peaks |
| Drift / Wave | Selects random targets or phase-offset sine waves |

## Presets

Click the preset name to open the grouped bank or step through all 64 with the arrows. Lock preserves Mix. 100% Wet also switches Lock on. Freeze stays latched across preset changes. An asterisk marks changed settings.

The 24 presets from 0.4 are followed by these 40 additions.

| Group | Sounds |
| --- | --- |
| Drums & rooms | Dust Boot, Tiled Stair, Tin Relay, Wire Brush, Velour Kit, Glass Break, Concrete Slap, Garage Tiles |
| Keys & voice | Night Bus, Felt Piano, Cloud Organ, Soft Mallets, Spoken Instructions, AM Receiver, Breath Print, Window Rain |
| Dub sends | Tape Well, Black Canal, Signal Return, Rust Chamber, Blue Buoy, Short Throw |
| Long tails | Slow Regrowth, Last Transmission, Spore Cloud, Solar Ice, Still Water, Long Exposure, Velvet Fog, Bloom Choir |
| Memory | Lost Sector, Broken Clock, Bit Garden, Ghost Printer, Oxide Trail, Blue Screen, Bent Antenna, Error Bloom, Dead Pixel, After Image |

The original 16 parameter IDs and class IDs remain unchanged. For host automation, **Engine** still selects the original three spaces. Turn **Memory** on to override it, or off to return to the automated Engine choice. [Build locally](BUILD.md) or use Run workflow for an independent build.

Windows ZIP SHA-256 `cc35e68184f24a85a2436095a0a6700b4667aa980e7c00edbf96c9473c4f31c9`

[Previous Windows version 0.4](downloads/dvd.space-0.4-Windows.zip)
