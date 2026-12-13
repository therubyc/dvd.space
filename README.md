# dvd.space 0.4

Stereo reverb for Windows x64 · VST3

[Download the Windows VST3](https://github.com/therubyc/dvd.space/raw/refs/heads/main/downloads/dvd.space-0.4-Windows.zip) · [Builds](https://github.com/therubyc/dvd.space/actions/workflows/windows.yml) · [Rendering prompts](docs/Rendering.md)

![dvd.space showing Velvet](docs/dvd.space-04.png)

Extract the archive. Close your DAW and copy the complete `dvd.space.vst3` folder into `C:\Program Files\Common Files\VST3`. Replace the previous bundle in place. In Live, enable the VST3 system folder, rescan if necessary and add the effect to a stereo track.

## Playing the field

Drag the labels or drawings to change a setting. Double-click to reset. Choose **Silver** for a plate, **Velvet** for an allpass ring or **Orbit** for a 16-line feedback delay network. The field illustrates the settings. Low Cut and Damping shape opposite sides, Bass RT changes the lower-frequency contour and Age roughens the surface.

- **Modulation** fades the delay modulation in or out while retaining Spin and Wander. The field stands still when modulation is off or Wander is zero.
- **Drift** chooses independent random targets. **Wave** uses phase-offset sine waves. Spin sets the rate, Wander the depth.
- **Duck** follows the stereo input level to pull back the wet signal during attacks and let the tail return between notes.
- **Lock** keeps Mix fixed when browsing the 24 presets. **100% Wet** sets Mix to full and activates Lock. Use the arrows to step through the bank or click the preset name. An asterisk means the parameters differ from the selected preset.

## Preset bank

| Group | Sounds |
| --- | --- |
| Original six | Late Session, Big Drums (Light), Orbital Bloom, Brushed Steel, Dub Return, Soft Focus |
| Short spaces | Dry Booth, Rim Click, Chrome Snare, Break Room, Short Courtyard |
| Keys | Smoked Keys, Midnight Rhodes, Tape Lobby, Still Glass |
| Returns | Submarine Send, Skank Chamber, Warehouse Return |
| Ambient | Slow Tide, Ice Shelf, Dust Cathedral, Static Sky |
| Pitch movement | Bent Foil, Liquid Grid |

The editor is 1280 × 820. The original 13 parameter IDs and VST3 class IDs are preserved. Modulation, Wave and Duck are appended. [Build locally](BUILD.md) or use **Run workflow** to compile and test a fresh VST3. The ZIP above is built locally.

Windows ZIP SHA-256 `e340a21bd3319dc4aa5c1856bd9bd58520646731e9d79437e911e5ea03e6820a`

[Previous Windows version 0.3](downloads/dvd.space-0.3-Windows.zip)
