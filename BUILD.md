# Windows x64

Use Visual Studio 2022 with Desktop development with C++, CMake 3.22+ and JUCE 8.0.12. Run in PowerShell from the project root. Choose a build path without an ampersand for JUCE post-build commands.

```powershell
Expand-Archive keys.zip -DestinationPath . -Force
cmake -S space -B out -A x64 -DJUCE_DIR=C:/path/to/JUCE
cmake --build out --config Release --parallel 4
./out/Release/Check.exe
python levels.py
```

Check uses the synthetic stereo keys.f32 fixture at 48 kHz, writes abc.f32 and dvd.space-06{,-advanced,-fields,-spring}.png, and checks state recall, impulse tails, dry bypass parameter changes and MIDI crashes at 44.1/48/96 kHz. The plugin bundle is in out/Space_artefacts/Release/VST3. Check JUCE licensing before distribution.
