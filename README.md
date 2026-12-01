# Turismo

A matching decompilation of **Gran Turismo** (Polyphony Digital / Sony Computer Entertainment, 1997–1998, Sony
PlayStation) in C and MIPS assembly. One shared source tree builds all fifteen retail executables across the
game's five-program chain and three regional releases — Japan (`SCPS-10045`), North America (`SCUS-94194`),
and Europe (`SCES-00984`) — alongside decompiled modules of Sony's Runtime Library in `src/lib/`.

![Matching progress](https://github.com/virtualonno/turismo/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/turismo/blob/pages/assets/naming.png?raw=true)

## Builds

Each regional release ships on one MODE2/2352 disc (`GRAN_TURISMO`) carrying the boot executable (`SCPS_100.45`,
`SCUS_941.94`, or `SCES_009.84`) plus `GTOS.EXE`, `GTMENU.EXE`, `GTMAIN.EXE`, and `GTEND.EXE`. Every executable
is stored packed on disc with `PSLZ` and matched in its unpacked PS-X EXE form at `0x80010000`.

| Program | Role | Routines (JP / US / EU)* | Unpacked size (JP / US / EU) |
| --- | --- | ---: | ---: |
| `BOOT` | Hardware init, splashes, initial handoff to `GTOS` | 380 / 390 / 390 | 142 / 162 / 164 KiB |
| `GTOS` | Shell, Arcade/Sim hub, memory card, movies | 1,059 / 1,089 / 1,090 | 510 / 408 / 410 KiB |
| `GTMENU` | Dealerships, garage, tuning, car and course select | 1,225 / 1,250 / 1,250 | 384 / 440 / 440 KiB |
| `GTMAIN` | Race engine, 3D rendering, physics, AI, replays | 1,702 / 1,717 / 1,717 | 622 / 658 / 656 KiB |
| `GTEND` | Ending sequence, credits, return to `GTOS` | 561 / 531 / 531 | 136 / 204 / 204 KiB |

*\*Routine counts include linked Sony Runtime Library modules alongside game code.*

Complete SHA-256 digests for all three retail discs, fifteen packed and unpacked executables, and linked Sony
Runtime Library archives are recorded in [docs/build-identities.md](docs/build-identities.md).

## State

- **All fifteen executables relink byte for byte.** `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across
  Japan, North America, and Europe reproduce their unpacked retail images with zero differing bytes; `BOOT` and `GTEND` across all three
  regions also pass bounded headless PlayStation runtime comparisons against the retail discs
  ([docs/building.md](docs/building.md#headless-playstation-runtime-verification)).
- **Sony's Runtime Library is decompiled in `src/lib/`.** Linked modules across releases `3.7`, `3.7-unix`,
  `4.1`, `4.2`, and `4.2-patches` (including Japan's pre-4.2 `LIBPAD` and the custom 4-entry `LIBGPU:SYS`) are
  reconstructed from source alongside the game's own code and mini-CRT.
- **Non-source inputs and packing.** Embedded splash, credits, and font blobs in executable `.data` are
  extracted from the reader's own authenticated executables ([docs/building.md](docs/building.md#extracted-binary-content)).
  All fifteen retail executables round-trip byte for byte through the `PSLZ` unpacker and packer
  ([docs/formats.md](docs/formats.md#self-extracting-executable-wrapper-pslz)).
- **What matching means here.** A routine or executable matches when the original tools turn this source into
  the retail bytes. That is a claim about the output, not the text: where the compiler does not uniquely decide
  a construct, the source is a reconstruction, and descriptive names are chosen here ([docs/names.md](docs/names.md)).
- **Only the executables are rebuilt.** Disc data containers (`CAR.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`,
  `MUSIC.DAT`, `STREAM.DAT`, and related archives) remain on the retail discs and are described in
  [docs/formats.md](docs/formats.md).

## Architectural Highlights

Full matching decompilation across all three regions reveals how Polyphony Digital engineered Gran Turismo inside 2 MiB of main RAM:

- **Five standalone executables chained through SPU audio RAM:** No resident kernel remains in main RAM across mode switches; each program DMAs its `0xB3C0`-byte checksummed `GtosSpuState` block into SPU RAM at `0x2000` and overwrites `0x80010000` via a 256-byte stack-copied BIOS `Exec` trampoline ([docs/program-map.md](docs/program-map.md)).
- **Four C compilers inside one linked image:** GNU C 2.7.2 compiles the game and mini-CRT, SGI IDO C 7.1 compiles the 100-unit in-house 24-voice SPU sound driver, and Sony's NEWS-OS `cc 2.11`, GNU C 2.6.0, and Cygnus GCC 2.7.2 compile the multi-release Runtime Library mix ([docs/findings.md](docs/findings.md#hybrid-compiler--assembler-mix-across-15-executables)).
- **A 652-page binary HTML browser for Simulation Mode:** Dealerships, tuning shops, garage, and memory-card UIs are authored as HTML pages compiled into a 23-opcode bytecode with `<MAP>`/`<AREA>` hotspots and per-field interlaced cursor compositing ([docs/systems/menus-and-garage.md](docs/systems/menus-and-garage.md)).
- **Pure fixed-point vehicle physics with time-warp rubber-banding:** Every car simulates sequential twin-turbo lag, 6-regime dampers, quadratic anti-roll bars, built-in ABS/TCS, and 75%-drag slipstreams in `Q12`/`Q16` integer math multiplexed across the 1 KiB Scratchpad RAM — and Western Arcade Mode runs its physics clock `1.25×` faster than Japan ([docs/systems/vehicle-dynamics.md](docs/systems/vehicle-dynamics.md), [docs/systems/race-flow-and-replay.md](docs/systems/race-flow-and-replay.md)).
- **Direct COP2 / GTE repurposing:** Inline COP2 assembly drives real-time car reflection mapping through the Light Matrix, 4-plane frustum culling through the Light and Color matrices, 6-sided additive headlight flares via `OFX`/`OFY` hijacking, and `LZCS`/`LZCR` bitstream decoding for `GTEND` video ([docs/systems/mesh-rendering.md](docs/systems/mesh-rendering.md), [docs/systems/ending-and-video.md](docs/systems/ending-and-video.md)).
- **Custom 24-voice SPU engine & drift-free regional timing:** An SGI-built `"SEQG"`/`"INST"` audio stack powers equal-power RPM crossfading and 3D Doppler shift, while NTSC builds tick the race clock in `1/3 ms` (`3000 Hz`) units to eliminate 60 Hz rounding drift compared to PAL's exact `1 ms` (`1000 Hz`) clock ([docs/systems/engine-sound.md](docs/systems/engine-sound.md), [docs/history.md](docs/history.md)).

## The build

No original game files, Sony SDK archives, or third-party compilers are in this repository. The fifteen
executables use a hybrid Unix/MIPS toolchain — GNU C 2.7.2 and GNU `as` 2.8.1 for game code and the mini-CRT,
SGI IDO C 7.1 for the sound driver, Sony NEWS-OS 2.11 and GNU C for Runtime Library modules, `ASMPSX` 2.42 for
data/assembly units, and a 4-byte-aligned MIPS ECOFF GNU `ld` layout — documented with per-unit recipes and
SHA-256 digests in [docs/building.md](docs/building.md) and [docs/build-identities.md](docs/build-identities.md).

Because this four-compiler hybrid mixes big-endian MIPS IRIX IDO 7.1 binaries, Sony NEWS-OS 2.11 tools, and
PsyQ `ASMPSX` objects with GNU `ld`, the repository does not ship a standalone POSIX `build.sh` script.
Instead, `.github/workflows/verify.yml` runs on push to `main` to publish the three committed regional `objdiff`
match reports under `config/gt/reports/` (one per release, covering all five executables each) exported from
verified local builds (and runs nothing on forks).

## Layout

| Path | Holds |
| --- | --- |
| `src/start.c` | Shared entry point at `0x80010000` (register save, section bounds, `.bss` clear, `main`). |
| `src/<PROGRAM>/` | Each program's own C and assembly units (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND`), with program-local headers beside them. |
| `src/crt/` | Polyphony's custom mini-CRT (`exit`, constructors/destructors, CRT heap buffer). |
| `src/lib/<library>/` | Decompiled Sony Runtime Library modules with each library's `<LIB>.LST` archive order. |
| `include/` | Shared game headers and internal Runtime Library / hardware headers. |
| `config/gt/` | Build tables, linker command files (`*.LNK`), extracted content recipes, runtime scenarios, and committed `objdiff` reports under `reports/`. |
| `.github/workflows/verify.yml` | Publishes the three committed regional `objdiff` match reports (covering all fifteen executables) from verified local builds on push to `main`. |
| `docs/` | The documents below. |
| `assets/` | Reduced regional box-art thumbnails; progress and naming images live on the `pages` branch. |

Where the three releases differ, the source uses `#ifdef VERSION_US` (North America) and `#ifdef VERSION_EU`
(Europe); Japan is the unconditioned baseline.

## Documents

- [docs/building.md](docs/building.md): toolchain, per-unit recipes, Runtime Library mix, extracted assets, and
  headless runtime verification.
- [docs/build-identities.md](docs/build-identities.md): complete SHA-256 registry for all discs, packed and
  unpacked executables, and library archives.
- [docs/program-map.md](docs/program-map.md): the five-program chain, per-build memory maps, regional guards,
  and the index of all subsystem guides.
- [docs/formats.md](docs/formats.md): `PSLZ` wrapper, disc containers, compression formats, and `GtosSpuState`.
- [docs/names.md](docs/names.md): naming authority, library provenance, and descriptive naming conventions.
- [docs/history.md](docs/history.md): release differences across Japan, North America, and Europe.
- [docs/kept-constructs.md](docs/kept-constructs.md): the constructs the source keeps in an unusual form
  because the original's bytes need it, by file.
- [docs/findings.md](docs/findings.md): measured binary and toolchain findings anchored to evidence.
- [docs/systems/](docs/systems/): thirteen subsystem documents covering runtime, race engine, shell, and ending
  code, indexed in [docs/program-map.md](docs/program-map.md#systems).

## Licence

Original game: **Gran Turismo** © 1997 Sony Computer Entertainment, developed by Polys Entertainment (Polyphony
Digital). No original game files or Sony SDK files are distributed in this repository; the covers in `assets/`
are reduced box-art thumbnails.

The material authored here — reconstructed source text, names, comments, documentation and build
configuration — is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source
Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original game
and Sony's PlayStation SDK remain their respective owners'.
