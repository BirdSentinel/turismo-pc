# Building and Verification

Gran Turismo's fifteen executables (five programs across Japan, North America, and Europe) were built with a hybrid Unix/MIPS toolchain combining GNU C 2.7.2, GNU `as` 2.8.1, SGI IDO C 7.1 for the in-house sound driver, Sony's NEWS-OS 2.11 toolchain for Japan's `3.7-unix` ECOFF libraries, and a multi-release mix of Sony's Runtime Library linked with 4-byte input-section alignment. No original game files, Sony SDK archives, or third-party compilers are committed to this repository; every staged input and output image is pinned by SHA-256 ([build-identities.md](build-identities.md)).

All fifteen builds (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan, North America, and Europe) relink byte-for-byte identical (`0` differing bytes), and `BOOT` and `GTEND` across all three regions pass bounded headless PlayStation runtime comparisons (declared under `config/gt/`). Because the build spans four period toolchains — including big-endian MIPS IRIX IDO 7.1 binaries, Sony NEWS-OS 2.11 tools, and PsyQ `ASMPSX` objects linked through GNU `ld` — verification is performed locally against every declared SHA-256 digest rather than through a standalone POSIX script, and `.github/workflows/verify.yml` publishes the fifteen committed `objdiff` match reports under `config/gt/reports/` on push to `master` (skipping on forks).

## Build Pipeline Overview

Every executable is built from the same logical program directory (`src/<PROGRAM>/`), shared startup (`src/start.c`), Polyphony mini-CRT (`src/crt/`), and decompiled Runtime Library sources (`src/lib/`):

1. **Preprocess** each C unit with `CPPPSX` (`cygnus-2.7.2-970404 SN32.3.7.0004`) against Runtime Library 4.1 headers, defining `VERSION_US` for North America, `VERSION_EU` for Europe, or neither for Japan.
2. **Compile game and mini-CRT C units** with GNU C 2.7.2 (`gcc-2.7.2-sn32`, default flags `-O2 -G0 -mmips-as -fsigned-char`), selecting per-unit optimisation recipes where required (below).
3. **Assemble compiled game units** with GNU `as` 2.8.1 (`2.8.1-mipsel-unknown-elf`, unpadded sections), which preserves delay-slot global store folding and checked divides (`break 7` / `break 6`).
4. **Compile in-house sound driver units** with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`), routed by program address span across `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`.
5. **Assemble hand-written data and assembly units** (extracted `@(#)GT-ZIP` splashes, `GTEND` credits data, and unarchived assembly library units) with `ASMPSX` (`2.42`).
6. **Build and blend Runtime Library modules** from `src/lib/`:
   - `4.1` / `4.2` / `4.2-patches` / `3.7` PC modules compile with `gcc-2.7.2-sony-lib-4x` and `unix-mips-as-reorder`.
   - Japan's `3.7-unix` ECOFF libraries (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`) compile with GNU C 2.6.0 (`gcc-2.6.0-sony-news`) and assemble with Sony NEWS-OS `as 2.11` (`as02.11` + `as12.11`), while `3.7-unix` `LIBCARD.A` compiles natively with Sony NEWS-OS `cc 2.11` (`ccom2.11` + `uopt2.11` + `ugen2.11` + `as12.11`).
   - Any library module not yet reproduced whole from source blends from the region's pinned Sony archive until whole.
7. **Link** using the patched GNU `ld` 2.9.1 MIPS ECOFF layout hypothesis (`ecoff-align4`, emulation `mipsidtl`) in the order declared by each executable's `.LNK` command file.
8. **Verify unpacked PS-X EXE** byte for byte against [build-identities.md](build-identities.md), and optionally **repack** with the `PSLZ` packer to verify the packed disc file.
9. **Verify at runtime** on a headless PlayStation machine against the authenticated retail disc and original executable.

## The tools

All digests are SHA-256:

| Role | Tool | Version / Build | SHA-256 |
| --- | --- | --- | --- |
| Preprocessor | `CPPPSX` | `cygnus-2.7.2-970404 SN32.3.7.0004` (PsyQ 4.1 Win32) | `2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d` |
| Compiler (game & mini-CRT) | GNU C `cc1` | `gcc-2.7.2-sn32` | `9b61998d59445e46159863965035b3c958c54cf44746e3d94a38d1df930a217e` |
| Assembler (game & mini-CRT) | GNU `as` | `2.8.1-mipsel-unknown-elf` (unpadded sections) | `5055954c2ac92395573ec1cdcea3735cd1378de5875d8459fab3403628de0b98` |
| Compiler (sound driver) | SGI IDO `cc` | IDO 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) | `b4e1567a86ef8bf909ba5cc46052525255c22756fba187d30a6ac04daa12ec4c` |
| Assembler (hand-written data & asm) | `ASMPSX` | `2.42` (PsyQ 4.1 Win32) | `48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f` |
| Linker (layout hypothesis) | GNU `ld` | `2.9.1` MIPS ECOFF (`ecoff-align4`) | `dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa` |
| Compiler (Sony 4.x library source) | GNU C `cc1` | `gcc-2.7.2-sony-lib-4x` | `7ccf752c54e6c7efb1fdc3a14fdb25ba17058b93810d0fd826ce1537d367b66f` |
| Compiler (Sony `3.7-unix` GCC libs) | GNU C `cc1` | `gcc-2.6.0-sony-news` (`mipsel-sony-ecoff`) | `4e9aab321898f2b1c3776e2b36e6c9b53172370f5b7c3de79e3cb8ee17a93119` |
| Assembler / Compiler (NEWS-OS 4.2.1r) | `as02.11` / `as12.11` / `ccom2.11` / `uopt2.11` / `ugen2.11` | Sony NEWS-OS RISCompiler 2.11 | `cab40778...`, `8ff383f1...`, `0cff298f...`, `8308bdc3...`, `d9c0fc99...` |

## Game C Compiler and Per-Unit Recipes

The game's C code and Polyphony's mini-CRT were compiled by GNU C 2.7.2 at `-G0` (no `$gp`-relative small data; `.sdata` and `.sbss` are empty in all 15 executables), with signed plain `char` (`-fsigned-char`) and `-mmips-as`.

Alongside the baseline `-O2 -G0 -mmips-as -fsigned-char` recipe, distinct unit groups require explicit optimisation and register-pressure recipes:

| Recipe | Flags | Observed Role / Mechanism |
| --- | --- | --- |
| **Default** | `-O2 -G0 -mmips-as -fsigned-char` | Baseline game code, `src/start.c`, and mini-CRT units. |
| **`o1_sched`** | `-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as` | Large share of `BOOT`, `GTEND`, `GTOS`, `GTMENU`, `GTMAIN`, and mini-CRT units. |
| **`o1_sched_no_rerun`** | `-O1 -fschedule-insns -fschedule-ins2 -fsigned-char -G0 -mmips-as` | Units compiled without `-frerun-cse-after-loop`. |
| **`o1_sched_hf`** | `-O1 -fschedule-insns -fschedule-ins2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float` | Matches FSF `mipsel-elf` GCC 2.7.2's `n_non_fixed_regs = 60` (`loop.c` hoisting threshold 61 vs soft-float's 29). |
| **`o1_sched_no_rerun_hf`** | `-O1 -fschedule-insns -fschedule-ins2 -fsigned-char -G0 -mmips-as -mhard-float` | Hard-float register pressure model without `-frerun-cse-after-loop`. |
| **`o2_hf`** | `-O2 -G0 -mmips-as -fsigned-char -mhard-float` | `-O2` units exhibiting FSF hard-float register budget. |
| **`o2_hf_fa`** | `-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr` | `GTOS` units whose address-constant hoisting requires `-fforce-addr`. |
| **`o2_fa_no_rerun`** | `-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop` | Units requiring `-fforce-addr` without a second CSE pass after loop optimization. |

Key byte-deciding compiler and assembler habits:
- **Global stores in return delay slots:** Under `-mmips-as`, GNU `as` 2.8.1 expands `sw $v0, sym` into `lui $at, %hi(sym)` before `jr $ra` and places `sw $v0, %lo(sym)($at)` in the return delay slot when `sym` is defined earlier in the same translation unit.
- **Checked integer divides:** Variable `a / b` expands via the assembler `div`/`divu` macro into `bnez` + `break 7` (divide-by-zero) and signed `0x80000000 / -1` overflow guard (`break 6`).
- **Truncating signed fixed-point shifts:** `include/gt_phys_math.h` captures GCC 2.7.2's signed division-by-power-of-two bias (`if (p < 0) p += 4095; p >> 12`).

## SGI IDO C 7.1 Sound Driver

Every executable except `BOOT` links an in-house 24-voice SPU sound driver immediately before Sony's Runtime Library, compiled from strict ANSI C89 source with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`):

| Program | Japan Span | North America Span | Europe Span |
| --- | --- | --- | --- |
| `GTOS` | `0x8003ACA0`–`0x8003C8F4` | `0x8003BF7C`–`0x8003DC20` | `0x8003C144`–`0x8003DDE8` |
| `GTMENU` | `0x8002DCE8`–`0x8002F968` | `0x8002E7FC`–`0x800304CC` | `0x8002E814`–`0x800304E4` |
| `GTMAIN` | `0x8007CF48`–`0x8007F208` | `0x8007D708`–`0x8007F9C8` | `0x8007D61C`–`0x8007F80C` |
| `GTEND` | `0x8001673C`–`0x8001723C` | `0x80016840`–`0x80017340` | `0x8001683C`–`0x8001733C` |

## Linker Hypothesis: GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`)

The exact 1996–1997 Sony/Cygnus Unix linker binary that linked Gran Turismo is not held. Our build uses a **layout-reproducing hypothesis build**: GNU `ld` 2.9.1 for MIPS ECOFF (GNU `ld` 2.8.1 produces identical loaded images) with one BFD change (`ecoff-align4`), aligning ECOFF input sections to **4 bytes** instead of stock binutils' 16-byte padding while preserving **16-byte alignment for `COMMON` blocks**. With its built-in `mips.sc` (`mipsidtl`) script, this reproduces:

- Library extraction in **first-reference order** (BFD undefined-list walk), not PSYLINK archive order.
- `.rdata` and `.data` directly after `.text`, `_fdata = ceil16(.data_start)`, `_fbss = edata`, and header `gp0 = ceil16(_fbss) + 0x8000`.
- Each `COMMON` symbol in the 16-byte-aligned `COMMON` block of the first declaring object, ordered within each block by BFD's 32-bit `unsigned long` symbol hash (4,051 buckets).

### Link Command Files

Ten link command files live in `config/gt/`:

- `BOOT.LNK` (Japan and North America `BOOT`) and `BOOT_EU.LNK` (Europe `BOOT`)
- `GTOS.LNK` (Japan `GTOS`) and `GTOS_US.LNK` (North America and Europe `GTOS`)
- `GTMENU.LNK` (Japan `GTMENU`) and `GTMENU_US.LNK` (North America and Europe `GTMENU`)
- `GTMAIN.LNK` (Japan `GTMAIN`) and `GTMAIN_US.LNK` (North America and Europe `GTMAIN`)
- `GTEND.LNK` (Japan `GTEND`, 3.7 Unix `LIBGPU`) and `GTEND_US.LNK` (North America and Europe `GTEND`, 4.1-q4 `LIBGPU:SYS` + 4.2 `P00`/`P01`)

## Sony Runtime Library Mix

Complete per-build archive SHA-256 digests live in [build-identities.md](build-identities.md#runtime-library-archives).

- **Japan:** `LIBAPI` `4.1`; `LIBC` and `LIBGTE` `3.7`; `LIBCARD`, `LIBCD`, `LIBETC`, and `LIBPRESS` `3.7-unix` (NEWS-OS ECOFF); `LIBSPU` and `LIBGPU:P00`/`P01` `4.2`; custom 4-entry `LIBGPU:SYS` v1.135 in 4 of 5 EXEs (`GTEND` links 3.7 Unix `SYS` v1.129 with a 64-entry queue); unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/`, seven C modules built without `VERSION_US`/`VERSION_EU`); `LIBSND:VM_VIB` `3.7` in `GTEND`.
- **North America & Europe:** Runtime Library `4.2` across every standard library, `4.2-patches` `LIBPAD.LIB`, custom 4-entry `LIBGPU:SYS` across all 5 EXEs (including `GTEND`), and `LIBSND:VM_VIB` `3.7` in `GTEND`.

## Extracted Binary Content

Forty-five embedded binary art, credits, and font blobs declared under `config/gt/` are extracted directly from the reader's own authenticated retail executables (checked by SHA-256) rather than committed to source:

- **`BOOT` (5 assets):** Shared `@(#)GT-ZIP` main splash (`72,496` B), shared US/EU warning splash (`19,876` B), and three regional secondary splashes (`5,612` B JP, `3,644` B US, `5,860` B EU).
- **`GTEND` & shared font/graphics carriers (11 assets):** Five shared US/EU credits graphics and proportional bitmap font blobs (`100,648` B total) and six Japanese equivalents (`33,724` B total).
- **`GTMAIN` (1 asset):** One 16×16 4bpp TIM icon image (`288` B, included by `src/GTMAIN/license_menu_draw.c`).
- **`GTMENU` (12 assets):** Six US/EU and six Japan bitmap font metric/glyph tables and compressed atlases (`src/GTMENU/gtmenu_fonts.s`).
- **`GTOS` Japan (16 assets):** Twelve MDEC 160×160 title background `.BS` tiles and four MDEC 224×40 title button `.BS` tiles (`src/GTOS/gtos_title_jp.s`).

## Headless PlayStation Runtime Verification

Six side-by-side headless PlayStation scenarios declared under `config/gt/` verify `BOOT` and `GTEND` across all three regions on their authenticated retail discs, comparing display frames, GPU command digests, CD-ROM read streams, SPU writes, and memory-card state between retail and rebuilt executables:

| Scenario | Program | Disc | Mode | Frames | What Is Exercised |
| --- | --- | --- | --- | ---: | --- |
| `boot_jp` | `BOOT` (`SCPS_100.45`) | Japan | NTSC 60 Hz | 240 | Boot, `@(#)GT-ZIP` splashes, `GtosSpuState` write to SPU `0x2000`, BIOS `A(0x43)` `Exec` into retail `GTOS.EXE` |
| `boot_us` | `BOOT_US` (`SCUS_941.94`) | North America | NTSC 60 Hz | 240 | Boot, US splashes, SPU state write, `Exec` into retail `GTOS.EXE` |
| `boot_eu` | `BOOT_EU` (`SCES_009.84`) | Europe | PAL 50 Hz | 200 | Boot, PAL splashes, SPU state write, `Exec` into retail `GTOS.EXE` |
| `gtend_jp` | `GTEND` (`GTEND.EXE`) | Japan | NTSC 60 Hz | 120 | Cold-boot SPU state read (`flag == 0` fast exit), `GTOS.EXE` load, SPU state write, `Exec` into retail `GTOS.EXE` |
| `gtend_us` | `GTEND_US` (`GTEND.EXE`) | North America | NTSC 60 Hz | 120 | Cold-boot SPU state read (`flag == 0` fast exit), `GTOS.EXE` load, SPU state write, `Exec` into retail `GTOS.EXE` |
| `gtend_eu` | `GTEND_EU` (`GTEND.EXE`) | Europe | PAL 50 Hz | 100 | Cold-boot SPU state read (`flag == 0` fast exit), `GTOS.EXE` load, SPU state write, `Exec` into retail `GTOS.EXE` |

*Scope note:* Because `gtend_jp`, `gtend_us`, and `gtend_eu` start from zeroed SPU RAM, `g_gtend_gtos_state[0x6bf4]` reads `0` (`src/GTEND/main.c`) and exercises the immediate return handoff to `GTOS.EXE` rather than `SYSTEM.DAT` / credits playback. Additional scenarios covering rebuilt `GTOS`, `GTMENU`, and `GTMAIN` across all three regions can be added on the same harness.

## The build as facts

The repository holds no original game files, Sony SDK binaries, or third-party compilers. Every staged input and verified output is pinned by SHA-256 under `config/gt/`: the ten linker command files (`BOOT.LNK`, `BOOT_EU.LNK`, `GTOS.LNK`, `GTOS_US.LNK`, `GTMENU.LNK`, `GTMENU_US.LNK`, `GTMAIN.LNK`, `GTMAIN_US.LNK`, `GTEND.LNK`, `GTEND_US.LNK`), per-unit compiler recipes, extracted binary asset recipes, per-build Runtime Library archive hashes, all 15 unpacked executable hashes, and the headless PlayStation verification scenarios.
