# dvd.space 0.3

Stereo reverb for Windows x64 · VST3

[Download the Windows VST3](https://github.com/therubyc/dvd.space/raw/refs/heads/main/downloads/dvd.space-0.3-Windows.zip) · [Builds](https://github.com/therubyc/dvd.space/actions/workflows/windows.yml) · [Rendering prompts](docs/Rendering.md)

![dvd.space showing Velvet](docs/dvd.space-03.png)

Extract the archive. Close your DAW and copy the complete `dvd.space.vst3` folder into `C:\Program Files\Common Files\VST3`. Replace the previous bundle in place. In Live, enable the VST3 system folder, rescan if necessary and add the effect to a stereo track.

Try **Late Session**, then switch between **Silver** (figure-eight plate), **Velvet** (allpass ring) and **Orbit** (16-line feedback delay network). Each engine has a different animated surface. The black strip shows the combined output history. Drag any parameter drawing up or down. Double-click to reset. For a return track select **100% WET** before loading a preset. This preserves the fully wet mix across preset changes.

Version 0.3 keeps the DSP, six presets, plugin class IDs and parameter IDs from 0.2. The new editor uses a fixed 1280 × 820 window. The displays replace the previous numeric text entry fields.

[Build locally](BUILD.md) or use **Run workflow** to compile and test a fresh VST3. The ZIP above is the locally built version. Actions artifacts are built separately.

Windows ZIP SHA-256 `56cede8721540364b1f0131f1a86c14762271fd8d6db267901dfa8b788af7510`

[Previous Windows version 0.2](downloads/dvd.space-0.2-Windows.zip)
