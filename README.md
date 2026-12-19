# dvd.space 0.6

Stereo reverb for macOS Universal and Windows x64 · VST3

[Download the macOS VST3](https://github.com/therubyc/dvd.space/raw/refs/heads/main/downloads/dvd.space-0.6-macOS-Universal.zip) · [Mac builds](https://github.com/therubyc/dvd.space/actions/workflows/macos.yml) · [Download the Windows VST3](https://github.com/therubyc/dvd.space/raw/refs/heads/main/downloads/dvd.space-0.6-Windows.zip) · [Windows builds](https://github.com/therubyc/dvd.space/actions/workflows/windows.yml) · [Rendering prompts](docs/Rendering.md)

![dvd.space showing Velvet](docs/dvd.space-06.png)

**macOS 11 or later · Apple Silicon and Intel**

Quit your DAW and unzip the Mac download in Finder. Press Shift-Command-G, enter `~/Library/Audio/Plug-Ins/VST3/` and copy the entire `dvd.space.vst3` bundle there. Create the VST3 folder if needed. In Live, enable VST3 system folders and rescan. Look for DVD → dvd.space on a stereo track. The bundle is ad-hoc signed and has no Apple notarization. If macOS blocks it, review the warning in System Settings → Privacy & Security. Only approve this specific plug-in if you trust the download.

**Windows x64**

Extract the archive. Close your DAW and copy the complete `dvd.space.vst3` folder into `C:\Program Files\Common Files\VST3`. Replace the previous bundle in place. In Live, enable the VST3 system folder, rescan if necessary and add the effect to a stereo track.

## Spring

![Spring tank](docs/dvd.space-06-spring.png)

Select **Spring** and click a coil, or drag and release for a harder hit. **Crash** strikes all three. Send MIDI notes 36–38 for single coils and 39 for Crash. Velocity controls the strike. Click **Main** for tone and modulation, **Tank** for mechanics. Spring takes precedence over Memory and Engine.

The model uses three coupled dispersive waveguides with separate travel times and losses. It approximates a spring tank without claiming to match any specific hardware. Tension adjusts propagation, Drip shapes dispersion, Damper absorbs energy, Coupling transfers energy between springs and Drive pushes the input stage.

Try S01 Short, S02 Surf, S03 Studio, S04 Kingston and S05 Abandoned.

## Playing the field

![Four landscape profiles](docs/dvd.space-06-fields.png)

Drag a drawing or its label. Double-click to reset. Pick **Silver** for a plate, **Velvet** for an allpass ring, **Orbit** for a 16-line feedback network or **Memory** for an eight-line Hadamard network with quantised delay positions, reduced feedback precision and limited bandwidth. Increase Age to exaggerate the grain.

**Freeze** loops the most recent 560 ms of wet audio with overlapping windows. Press it while a tail is audible. **Thaw** returns to the live reverb. The dry path continues and the reverb keeps processing underneath. The audio buffer is volatile. Record the result to preserve it across reloads. The field illustrates settings and stops moving when frozen, when modulation is off or when Wander is zero.

**Advanced** swaps the bottom strip for four more controls. Use **Main** to return.

![Memory with Slow Regrowth](docs/dvd.space-06-advanced.png)

| Control | Effect |
| --- | --- |
| Early | Adds six reflections per side after predelay |
| Spacing | Spreads the taps across 10–160 ms |
| Colour | Darkens and soft-clips the feedback path, while Age colours the output |
| Bloom | Spreads the onset of the late tail over up to 480 ms |
| Duck | Attenuates wet audio under input peaks |
| Drift / Wave | Selects random targets or phase-offset sine waves |

## Presets

Click the preset name to open the grouped bank or step through all 69 with the arrows. Lock preserves Mix. 100% Wet also switches Lock on. Freeze stays latched across preset changes. An asterisk marks changed settings.

The 24 presets from 0.4 are followed by these 40 additions.

| Group | Sounds |
| --- | --- |
| Drums & rooms | Dust Boot, Tiled Stair, Tin Relay, Wire Brush, Velour Kit, Glass Break, Concrete Slap, Garage Tiles |
| Keys & voice | Night Bus, Felt Piano, Cloud Organ, Soft Mallets, Spoken Instructions, AM Receiver, Breath Print, Window Rain |
| Dub sends | Tape Well, Black Canal, Signal Return, Rust Chamber, Blue Buoy, Short Throw |
| Long tails | Slow Regrowth, Last Transmission, Spore Cloud, Solar Ice, Still Water, Long Exposure, Velvet Fog, Bloom Choir |
| Memory | Lost Sector, Broken Clock, Bit Garden, Ghost Printer, Oxide Trail, Blue Screen, Bent Antenna, Error Bloom, Dead Pixel, After Image |

The original 16 parameter IDs and class IDs remain unchanged. For host automation, **Engine** still selects the original three spaces. Turn **Memory** on to override it, or off to return to the automated Engine choice. [Build locally](BUILD.md) or use Run workflow for an independent build.

macOS ZIP SHA-256 `7668c3e359538b42076f363dc5080a0a813be3e82a10ad1c546453971b89b05c`

Windows ZIP SHA-256 `b646e231903984a133fc799cb8a24648307d9c251afd9528bc29c53d16ecbab2`

[Previous Windows version 0.5](downloads/dvd.space-0.5-Windows.zip)
