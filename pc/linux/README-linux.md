# Turismo for Linux / SteamOS

Native Linux build of the Turismo PC port (SDL3 + Vulkan). It runs on SteamOS
(Steam Deck) and on desktop Linux distributions.

No game files are included. You need your own copy of the original disc.

## Layout

```
turismo-linux/
  turismo              the game (32-bit x86, like the Windows build)
  lib/libSDL3.so.0     bundled SDL3
  data/                put the disc files here
  turismo.png          icon
  turismo.desktop      desktop launcher
  controllers.example.cfg
```

## Setup

1. Copy the files from the root of your disc (or from an existing Windows
   install's `data` folder) into `data/`: `SYSTEM.DAT`, `CAR.DAT`, `COURSE.DAT`,
   `MENU_IMG.ARC`, `SOUND.DAT`, `MUSIC.XA`, `STREAM.XA` and the rest.
   File name case does not matter (`car.dat` and `CAR.DAT` both work).
2. Run `./turismo`.

The game looks for the disc files in this order:

1. `--data DIR` on the command line
2. `data/` beside the executable
3. `$TURISMO_DATA`
4. `~/.local/share/turismo/data`

## Steam Deck

1. Switch to Desktop Mode and copy the `turismo-linux` folder somewhere in your
   home directory, for example `~/Games/turismo-linux`, with the disc files in
   `data/`.
2. In Steam: **Games > Add a Non-Steam Game to My Library > Browse**, and pick
   `turismo`. You do not need a compatibility tool (Proton). Leave
   "Force the use of a specific Steam Play compatibility tool" off.
3. Return to Gaming Mode and start it from your library.

On the first run on a Deck, the game uses settings that suit the 1280x800
screen: borderless fullscreen, widescreen races (Hor+) and races rendered at the
panel's native 800 lines. Change them in Options > Configuration 3.

The Deck's built-in controls work as a gamepad, including analog L2/R2 for
throttle and brake. Steam Input's default "Gamepad" layout is the right one.

## Where files are written

| File | Location |
| --- | --- |
| Game save, `options.dat`, replays | `~/.local/share/Turismo/Turismo/` |
| `graphics.cfg`, `controllers.cfg` | `~/.config/turismo/` |

If a `graphics.cfg` exists beside the executable, the game uses that directory
for `graphics.cfg` and `controllers.cfg` instead (portable install).

## Requirements

- x86-64 Linux with glibc 2.35 or newer (every SteamOS 3.5+ release qualifies).
- 32-bit system libraries: glibc, the Vulkan loader (`libvulkan.so.1`) and a
  32-bit Vulkan driver. SteamOS ships them for Steam. On other distributions
  install the 32-bit Mesa Vulkan drivers, for example `lib32-vulkan-radeon` and
  `lib32-vulkan-icd-loader` on Arch, or `mesa-vulkan-drivers:i386` and
  `libvulkan1:i386` on Debian/Ubuntu.
- Without a working Vulkan driver the game falls back to the software renderer.

## Building

From the repository root, with the disc's executables in `data/`:

```
pc/tools/build_linux.sh --docker   # recommended: Ubuntu 22.04 container, portable result
pc/tools/build_linux.sh            # host toolchain (GCC 12+, multilib, i386 dev packages)
pc/tools/build_linux.sh --test     # also run the test suite (needs the full disc data)
```

The package is written to `pc/dist/turismo-linux`.
