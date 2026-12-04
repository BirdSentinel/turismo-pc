# Final hardware test (Windows)

Physical checks that automated tests cannot cover. Run them on the release
layout: `turismo.exe`, `SDL3.dll` and the extracted `data/` folder side by side.

## 1. Clean Windows launch

Use a machine or VM that never had a development toolchain installed
(Windows Sandbox works: enable it under *Turn Windows features on or off*).

- [ ] Copy only `turismo.exe`, `SDL3.dll` and `data/` into a new folder whose
      path contains spaces and accented characters (e.g. `C:\Játék teszt\`).
- [ ] Double-click `turismo.exe`. Expected: no "VCRUNTIME140.dll / MSVCP140.dll
      missing" dialog (the CRT is linked statically), boot splash, opening movie,
      title menu.
- [ ] Rename `data/` and launch again. Expected: an error dialog reading
      "Missing data directory" (not a console window that flashes and closes).
      Rename it back.
- [ ] Delete `SDL3.dll` and launch. Expected: Windows "SDL3.dll was not found"
      dialog. Restore it.
- [ ] Save in Simulation mode, quit, relaunch, load. Saves live in
      `%APPDATA%\Turismo\Turismo\us-game.sav`.

## 2. Audio

- [ ] Title menu: cursor and confirm sound effects play.
- [ ] Music plays in menus and during a race; no crackle or stutter.
- [ ] Options: lowering music and effect volume is audible; 0 is silent.
- [ ] Race: engine pitch follows RPM, gear shifts audible, opponents audible
      nearby.
- [ ] While the game runs, switch the Windows default output (speakers to
      headphones). Expected: sound moves to the new device within a second.
- [ ] Disable every playback device in Sound settings and launch. Expected: the
      game starts and runs silently instead of failing.

## 3. Physical controller

Test with each pad you have (Xbox/XInput, DualShock 4 / DualSense, generic USB).

- [ ] Plug in before launch: menus respond to D-pad and face buttons
      (PS layout: South = Cross, East = Circle, West = Square, North = Triangle).
- [ ] Plug in after launch (hotplug): pad works without restarting.
- [ ] Analog steering: left stick steers proportionally, centre is stable.
- [ ] Triggers map to L2/R2 (default throttle/brake layout per Options).
- [ ] Vibration on (Options): rumble on kerbs/collisions; stops when paused,
      when the window loses focus, and at the finish.
- [ ] Unplug mid-race: no stuck throttle or steering; replug and continue.
- [ ] Two pads connected, unplug the first: the remaining pad keeps control
      of player 1 in single-player menus.
- [ ] Two-player battle: each pad drives its own car; hotplug during the
      race does not swap players.
- [ ] neGcon adapter (optional): `turismo.exe --list-controllers`, then fill
      `controllers.cfg` from `pc/controllers.example.cfg`. With the adapter
      unplugged, a normal pad must still work.

## Reporting a problem

Note the controller model, the Windows audio device, what you did and what
happened. Launch from a terminal (`cmd`, then `turismo.exe`) to capture any
console output.
