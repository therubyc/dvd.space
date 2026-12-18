# dvd.space 0.6 rendering

Source: [dvd.design](https://github.com/therubyc/dvd.design), sections 2 and 15 of dvd-design-aesthetic.md plus prompts/dvd.software.md. Both reference prompts are reproduced below.

Panel.h draws each display on a software bitmap with integer Bresenham lines and 4×4 ordered dithering. The editor scales graphics by two and draws labels separately. Inter and JetBrains Mono fall back to Segoe UI and Consolas on Windows. Render Silver as linked lobes, Velvet as soft fabric folds, Orbit as overlapping serrated mountain ranges and Memory as quantised terraces. Keep the camera fixed. Propagate modulation left to right with no turntable motion. Spring replaces the terrain with three individually playable coils between fixed supports. Show the five mechanics controls in the same chassis. Freeze stops motion and facets the surface. Advanced displays the early taps, feedback waveform and bloom envelope in place of the main modulation and tone controls. The field uses stationary ridgelines. Only modulation advances its waves. Low Cut, Bass RT, Damping and Age affect the profile and texture. The field illustrates settings and is not a measured response. The two prompts below are references. The field replaces individual tiles and idle rotation.

## 15. Prompt-Block zum Einfügen

```text
Style: DVD instrument aesthetic (from dvd.layer).
Render: everything graphic on a 640x410 pixel grid, shown x2 nearest neighbour (1280x820). No antialiasing. 1 px Bresenham lines, 4x4 Bayer ordered dither for all areas and greys.
Palette: desk CGA blue #0000AA with #3333CC dots every 4 px; windows #C0C0C0 with 1 px black border, hard black shadow offset 3 px, 10 px red #AA0000 title band with white text and a 5x5 white square; displays white #FFFFFF with black ink; greys #D0D0D0 #B4B4B4 #888888. One accent: red #AA0000, only for active, selected, "what you are changing", playheads and values above 75 %. One small CGA colour per device type, only as a code stripe.
Type: Inter Medium (titles 17, big name 26, band labels 12) and JetBrains Mono (11/10/9/8) drawn crisp at full resolution over the pixel grid. Labels UPPERCASE, help text lowercase plain English sentences.
Controls: fixed-width buttons; grey with 1 px hard shadow in the top bar, light chips #E6E6E6 in windows, red when on; white-outline chips inside red bands. Sliders: 2 px red fill, 3x7 black handle.
Displays: every parameter is a small drawing of the thing it changes (disc, laser, envelope, filter curve, step columns), never a plain bar. Tile = white box, name top left, number top right (red above 75 %), 2 px meter at the bottom (red last quarter). Drag to change, double click = default. No text inside drawings; one hover sentence in a status line at the bottom ("> ...").
Motifs: spinning discs with dithered coatings and a hub, red laser lines with red number tags, 16-sector step wheels, measuring-paper grid with red crosses.
Motion: 60 fps, slow idle rotation, eased lifts, nothing flickers fast.
Layout: top bar / big artwork / settings row / status line.
```

---

*Stand: dvd.layer 0.4.0, 2026-11-30. Verwandte Dokumente: „Instrument displays: design principles“ (dvd.fx), dvd.vox-Fenster-Look (Installer-Palette), dvd.layer README.*


# dvd.software · DVD Diagnostic Dither

Look für Software-Oberflächen (Plugins, Tools, Vorschauen). Referenz: dvd.warp 0.5.
Kurzname zum Nachfragen: **DVD Diagnostic Dither** (pixel-native 1-bit technical illustration).

```text
Style: DVD Diagnostic Dither (pixel-native 1-bit technical illustration).
Draw everything graphic on a low-res pixel grid (e.g. 640x410) shown at x2 nearest neighbour, no antialiasing. 1 px Bresenham lines, 4x4 Bayer ordered dither for every grey and every area. Palette: black ink, white, a few greys, CGA blue desk #0000AA, window grey #C0C0C0, ONE red accent #AA0000 only for what is active or being changed. Mix drawing modes on one screen: dither masses, line art, stacked ridgelines, solid black silhouettes, small red highlights and tags. Objects are real hardware drawn as diagrams (discs, laser sleds, faders, modules with screws, pedals, speakers); some sit in hard-shadow windows with a red title band, some stand free on measuring paper with red crosses. Every value is drawn as the thing it changes, never a plain bar. Crisp modern type (Inter, JetBrains Mono) on top of the pixels, labels in caps, one help sentence in a status line.
```
