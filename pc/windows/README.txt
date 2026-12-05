Gran Turismo - Windows (native PC port, development build)
==========================================================

Files
  turismo.exe        the game (32-bit Windows)
  turismo-setup.exe  copies the game files from your own disc image into data\
  SDL3.dll           SDL 3.4.2 (window, input, audio); keep it beside turismo.exe
  data\              your game files go here (empty in this package)

Setup: your game files
  The game is NOT included. You need an image of your own US disc
  (Gran Turismo, SCUS-94194).

  1. Run turismo-setup.exe.
  2. Pick your disc image: a .cue file (recommended), or a .bin, .iso or .img.
  3. Wait until it reports "Done". It fills the "data" folder next to it
     with the files from the disc (about 1.1 GB).

  Use a raw dump (.bin + .cue, 2352-byte sectors) for music and movie
  sound: setup then also writes MUSIC.XA and STREAM.XA, the audio tracks
  with complete CD sectors. A plain 2048-byte .iso does not contain that
  audio; the game still runs, but without music and movie sound.

  Setup checks that the image is the US release and refuses other
  versions. It asks before replacing files already in data\.

  Copying by hand instead: copy every file from the root of the disc into
  data\, keeping their names, and add MUSIC.XA and STREAM.XA (MUSIC.DAT and
  STREAM.DAT saved with full 2336-byte Mode 2 sectors).

Running
  Double-click turismo.exe. It starts fullscreen; F11 switches to a window.
  Settings, saves, memory cards and replays are created in a "saves"
  folder next to "data". Log output goes to turismo.log beside the exe.

Magyarul
  A jatek nincs benne a csomagban. Inditsd el a turismo-setup.exe-t, valaszd
  ki a sajat amerikai lemezed kepfajljat (.cue ajanlott, vagy .bin/.iso/.img),
  es a "data" mappat feltolti. Zenehez es a videok hangjahoz nyers .bin/.cue
  dump kell (2352 bajtos szektorok). Utana inditsd a turismo.exe-t.
