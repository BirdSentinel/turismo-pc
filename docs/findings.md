# Findings

Every finding here is a measured fact about Gran Turismo's fifteen retail executables (`SCPS-10045`, `SCUS-94194`, `SCES-00984`, five programs each) or its three retail discs, anchored directly to binary bytes, ECOFF headers, and matched source in this repository.

## Sony's `3.7-unix` Runtime Library Provenance (NEWS-OS ECOFF)

Four of the libraries linked by the five Japanese executables — `LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, and `LIBPRESS.A` — come from Sony's Unix (NEWS-OS) ECOFF build of Runtime Library 3.7 rather than the PC/PsyQ 3.7 or 4.1 `.LIB` archives.

Direct inspection of the four `3.7-unix` archives (`LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`) establishes their build format and toolchain provenance:
- **Archive & object format:** Standard Unix `ar` archives with a big-endian symbol directory (`__________EBEL_`), containing `ecoff-biglittlemips` objects (big-endian ECOFF file headers with `f_magic = 0x0162` (`MIPSELMAGIC`) wrapping little-endian MIPS I machine code).
- **Version stamp `vstamp = 0x020b` (2.11):** Every member across all four archives (`18` members in `LIBCARD.A`, `26` in `LIBCD.A`, `8` in `LIBETC.A`, `7` in `LIBPRESS.A`) carries optional-header / symbol-header `vstamp = 0x020b`, the signature of Sony NEWS-OS MIPS RISCompiler `as` 2.11.
- **Compiler split between libraries:** `LIBETC`, `LIBCD`, and `LIBPRESS` were compiled by GNU C 2.6.0 (`-O2 -G0 -mmips-as -fsigned-char -mhard-float`) and assembled by Sony NEWS-OS MIPS RISCompiler `as` 2.11 (which performs basic-block `lui` scheduling that differs from both `ASPSX` and GNU `as`). By contrast, `LIBCARD` (`INIT` carries the unreferenced static `__ps_libinfo__`) exhibits Sony NEWS-OS native MIPS `cc` stack-frame conventions rather than GCC's.
- **Library `$Id:` version stamps in Japan vs the West:**
  - `LIBCD:BIOS`: Japan embeds `$Id: bios.c,v 1.80 1996/09/11 07:02:15 ayako Exp $` / `3.7-unix` (`cd_id = 0x0a047350 / 0x1036d31a`), whereas North America and Europe embed 4.2's `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp $` (`0x21047350 / 0x004237ad`).
  - `LIBETC:INTR`: Japan embeds `$Id: intr.c,v 1.74 1996/12/04 07:30:16 makoto Exp $` (without the 1997 copyright banner), whereas North America and Europe embed `$Id: intr.c,v 1.76 1997/02/12 12:45:05 makoto Exp $` with `"Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved."`.

Proof: Sony `3.7-unix` archives `LIBCARD.A` (`346ab99e...`), `LIBCD.A` (`bf610269...`), `LIBETC.A` (`dd7cee27...`), `LIBPRESS.A` (`cf06c00d...`), `src/lib/cd/bios.c`, `src/lib/etc/intr.c`, `src/lib/card/init.c`, `src/lib/etc/intr_vb.c`.

## In-House SGI IDO C 7.1 Sound Driver Linked Below Sony's Library

Every executable except `BOOT` (`GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across all three regions — 12 executables in total) links an in-house 24-voice SPU sound driver immediately before Sony's Runtime Library block (`0x8003ACA0`–`0x8003C8F4` in JP `GTOS`, `0x8002DCE8`–`0x8002F968` in JP `GTMENU`, `0x8007CF48`–`0x8007F208` in JP `GTMAIN`, `0x8001673C`–`0x8001723C` in JP `GTEND`).

- Unlike the rest of the game (compiled by GNU C 2.7.2), the sound driver's machine code uses `or`-based register moves, strict C89 register allocation, and SGI MIPS C instruction scheduling.
- Compiled from strict ANSI C89 source with **SGI IDO C 7.1** at `-non_shared -G 0 -O2 -mips1 -EL`, its routines reproduce byte for byte (`src/GTEND/sound_driver_init.c` through `src/GTEND/800171BC.s` are 100% exact and relinked across JP, US, and EU `GTEND`).
- In `GTMAIN`, the sound module consists of 19 IDO 7.1 objects in Japan and North America and 20 in Europe, each with `.text` sized to a multiple of 16 bytes, yet starting at addresses `8 mod 16` (Japan and North America) and `12 mod 16` (Europe) — proving that the linker placed even ELF32 IDO objects on 4-byte boundaries (Europe's `12 mod 16` rules out both 16-byte and 8-byte alignment caps).

Proof: `src/GTEND/sound_driver_init.c`, `src/GTEND/sound_driver_tick.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`, and `GTMAIN` sound spans in `config/gt/`.

## GNU `ld` 2.9.1 MIPS ECOFF 4-Byte Section Alignment vs Stock 16-Byte Padding

Stock GNU binutils (every release from 2.7 through 2.9.1) sets ECOFF input section alignment to 16 bytes unconditionally in BFD's `_bfd_ecoff_new_section_hook`. Linking Gran Turismo's objects with stock GNU `ld` 2.8.1 or 2.9.1 misaligns every Sony library module from the very first one (`0 of 48` modules at their original addresses in Japanese `BOOT`, shifted by `+4` bytes at the first boundary).

Changing that single alignment rule to **4 bytes** for input sections while preserving **16-byte alignment for `COMMON` blocks** (`ecoff-align4` / `align4-all`) reproduces:
- Every library module address, `.rdata`/`.data`/`.bss` anchor, symbol definition, and linker boundary (`etext`, `_fdata`, `edata`, `_fbss`, `_gp`, `end`) across all 15 executables.
- Exact `end` addresses (for example, `0x8007B0B0` in Japanese `BOOT`, whereas forcing `COMMON` blocks to 4-byte alignment via an MRI `ALIGNMOD 4` script shifts `_que` to `0x8007AF24` and `end` to `0x8007B0A4`).
- Direct linking of raw ELF32 SGI IDO 7.1 sound objects without `objcopy -O ecoff-littlemips` (which corrupts MIPS relocations in IDO 7.1 objects).
- Both 2.8.1 and 2.9.1 produce identical loaded images across all 15 executables when built on a 32-bit host (matching the 32-bit `unsigned long` BFD symbol hash of 1997 i386/MIPS hosts).

Proof: Patched GNU `ld` 2.9.1 `ecoff-align4` (SHA-256 `dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa`), and 15/15 byte-exact relinks across all five programs and three regions.

## Custom 4-Entry `LIBGPU:SYS` Queue and Split `GTEND` Library Version

Fourteen of the fifteen retail executables link a custom build of Sony's Runtime Library 4.1 `LIBGPU:SYS` that ships in no known retail SDK archive:
- Its RCS stamp is `$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $` with library ID `gpu_id = { 0x19077350, 0x114085b3 }`.
- Instead of Sony's standard 64-entry GPU command queue (`_que[64]`, `6,144` bytes in `.bss`/common), Gran Turismo's custom `SYS` is compiled with **`GPU_QUE_SIZE = 4`** (`_que[4]`, `0x180` = `384` bytes), saving `5,760` bytes of RAM per executable (`src/lib/gpu/sys.c`).
- Every one of those fourteen executables pairs this custom 4.1-q4 `SYS` with `LIBGPU` `P00` and `P01` from Runtime Library 4.2 (which 4.1 lacked).
- **One exception:** Japanese `GTEND.EXE` alone links Sony's older **3.7 Unix `LIBGPU`** (`sys.c` v1.129 dated `1996/12/25`, with the full 64-entry `_que` common, reconstructed in `src/lib/gpu/sys_37.c` and `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c`). North American and European `GTEND.EXE` were rebuilt against the same 4.1-q4 `SYS` + 4.2 `P00`/`P01` stack as the other programs.

Proof: `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`.

## Unarchived Pre-4.2 Japanese `LIBPAD` vs `4.2-patches` Western `LIBPAD`

Controller support differs at the library binary level between Japan and the Western releases:
- **Japan (all 5 executables):** Links an unarchived pre-4.2 `LIBPAD` carrying stamp `0x1a0c7350` / `0x1041ac0a` (`9,264` B `.text`, `32` B `.rdata`, `112` B `.data`, `688` B `.bss`, `48` B common). Its 2,316 instructions are byte-for-byte identical (with relocations masked) across all five Japanese executables (`src/lib/libpad/padmain.c`).
- **North America & Europe (all 10 executables):** Upgrade to Sony's `4.2-patches` `LIBPAD.LIB` (SHA-256 `eb41454b3678fdeee1065ff2c892882cdeadd1d04c9d8ad0c7a7c8ba41012fc4`), with all seven modules (`PADPORTD`, `PADENTRY`, `PADMAIN`, `PADSEQD`, `PADCMD`, `WAITRC2`, `PADIF`) linked at the head of the Sony library region.

Proof: `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c`, `src/lib/libpad/waitrc2.c`, Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`).

## Self-Extracting `PSLZ` Executable Packer

All fifteen retail executables on the three discs are compressed by the same in-place backward LZ77 wrapper (`PSLZ`). Every executable carries the exact same 90-word decompression stub (after its 2-word `lui $a0` / `ori $a0` descriptor load at `pc0`), preceded by a 7-word (`0x1C`-byte) descriptor starting with ASCII `"PSLZ"` (`0x5A4C5350`).

Reverse-engineering the compressor across all 15 retail files pinned every single encoder parameter (changing any parameter by ±1 breaks at least one of the 15 executables):
- **Direction & strategy:** Greedy backward parse from the last byte of the unpacked text downward to byte 0.
- **Match bounds:** Lengths `3..258` bytes; sliding window up to `32,768` bytes (`0x8000`).
- **Distance encoding:** 1-byte distance (`0..127`) for offsets `1..128`, or 2-byte big-endian distance with top bit `0x80` set for offsets `129..32,768`. A 3-byte match is emitted **only** within the 1-byte distance (`<= 128` bytes); otherwise it falls back to a literal.
- **Hash-chain search:** Searches earlier positions sharing the next two bytes, nearest first, capping the chain at **128** candidates (reduced to **32** once a match of **8** or more bytes is found), and stopping immediately upon finding a match of **128** or more bytes; ties prefer the nearest match.
- **Padding:** Compressed body starts at `t_addr` (`0x80010000`), zero-padded to a 4-byte word, followed by the `0x1C`-byte descriptor and `0x170`-byte stub (`0x18C` bytes total), then zero-padded to a 2,048-byte CD sector boundary (recorded in the packed header's `d_addr` / `d_size`).

All 15 retail executables unpack to their matched images and repack back to their exact disc SHA-256 checksums byte for byte.

Proof: Packed vs unpacked SHA-256 tables in [build-identities.md](build-identities.md) and verified `PSLZ` header fields in retail disc files.

## Cross-Executable Persistence via SPU RAM (`0x2000`)

Because Gran Turismo's five executables overwrite main RAM starting at `0x80010000` on every mode transition via BIOS `A(0x43)` (`Exec`), persistent game state cannot safely live in main RAM across transitions. Instead, Polyphony stores the `0xB3C0`-byte `GtosSpuState` block (`include/gtos_state.h`) inside the PlayStation's 512 KiB **SPU audio RAM at byte offset `0x2000`**:
- Before any `Exec` handoff (`src/BOOT/store_state.c`, `src/GTEND/gtos_state_save.c`), the outgoing program adds elapsed seconds to the state block, stamps its regional magic (`0x47544F53` `"GTOS"` in Japan; `0x47546F73` `"GTos"` in North America/Europe), computes a 32-bit checksum (16-bit XOR/add rolling sum in the upper half, CRC-16 polynomial `0x1021` seeded at `0x3770` in the lower half, `src/BOOT/state_checksum.c`), silences all 24 SPU voice volume registers (`0x1F801C00`), and DMAs the block into SPU RAM with `SpuWrite`.
- On startup (`src/GTEND/gtos_state_load.c`, `src/GTMENU/gtmenu_spu_state_load.c`), the incoming program DMAs `0xB3C0` bytes back out of SPU RAM at `0x2000` via `SpuRead` and validates both magic and checksum, zero-initializing the block if either fails.

Proof: `include/gtos_state.h`, `src/BOOT/store_state.c`, `src/BOOT/state_checksum.c`, `src/GTEND/gtos_state_load.c`, `src/GTEND/gtos_state_save.c`, `src/GTMENU/gtmenu_spu_state_load.c`, `src/GTMENU/gtmenu_spu_state_save.c`.

## `MEASURE.QA` Padding File and Localization Restructure on Western Discs

Comparing the ISO 9660 manifests of all three retail discs shows how the Western releases reorganized storage:
- North America and Europe add a `27,648,000`-byte (`26.37 MiB`) file named `MEASURE.QA` placed at the very outer edge of the disc (LBA `281,277` in USA, LBA `279,820` in Europe, identical SHA-256 `f4c77051ab98f1ac6105bc3d3f284bbb9369ddaa6a64e8a333ebc1d1e2b9c76c`, timestamp `1998-04-02T11:51:37+09:00`).
- Moving text and title resources out of `GTOS.EXE` into `GAMEFONT.DAT`, `MESSAGES.DAT`, and `TITLE.DAT` reduced unpacked `GTOS.EXE` by over `100 KiB` in the West while allowing Europe's five languages (En, Fr, De, Es, It) to share the same executable architecture.

Proof: Retail disc ISO 9660 manifests for `SCPS-10045`, `SCUS-94194`, and `SCES-00984`.

---

# Reverse-Engineering Findings in Gameplay, Rendering, Audio, and Retail Builds

## Hidden Developer Debug Flags and Telemetry HUD Left Live in `GTMAIN`

Every retail `GTMAIN.EXE` (Japan, North America, and Europe) links a 12-byte static control array `menu_panel_flags[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 }` (`src/GTMAIN/wheel_icon_tim.c`) that no retail code ever writes to, yet five of its bytes are actively checked every frame across the race engine:

| Offset | Symbol | Default | Effect When Modified in RAM | Call Site |
| ---: | --- | ---: | --- | --- |
| `+0` | `g_gtmain_dbg_disable_sky_flag` | `0` | Non-zero disables sky-dome rendering in `draw_sky_mesh()`. | `src/GTMAIN/sky_draw_mesh.c` |
| `+1` | `g_gtmain_dbg_disable_track_pass` | `0` | Non-zero disables trackside course-object rendering (`draw_course_objects()`). | `src/GTMAIN/race_viewport_draw.c` |
| `+3` | `g_gtmain_dbg_race_loop_flag` | `0` | Passed into `run_frame_loop()` (`+0x24`): non-zero skips `DrawSync(0)` and issues `ResetGraph(1)` after VSync, aborting overrun GPU drawing instead of dropping frames. | `src/GTMAIN/race_loop.c`, `src/GTMAIN/run_frame_loop.c` |
| `+4` | `g_gtmain_dbg_course_stats_flag` | `0` | Non-zero draws a live course-culling telemetry overlay in the top-left corner (`"V:%2d C:%2d L:%2d B:%2d M:%08X"` — visible blocks, clipped blocks, LOD blocks, total blocks, and visibility bitmask). | `src/GTMAIN/course_blocks_draw.c` |
| `+8` | `g_gtmain_start_countdown_enable` | `1` | Zero skips the pre-race countdown (`start_countdown_seconds = 0`), launching every race immediately. | `src/GTMAIN/race_state_init.c` |

In addition, all three builds of `GTMAIN.EXE` retain unreferenced `.rdata` overflow-assertion strings in the car and course renderers (`"CAROBJDRAWTMP(%d) >= 1024\n"`, `"CARCLIPSAVETMP(%d) > PFDIVWORK\n"` in `src/GTMAIN/gtmain_car_dbg_rdata.c`, and `"Error: CRSDRAWTMP(%d) >= 1024bytes\n"` in `src/GTMAIN/gtmain_crs_dbg_rdata.c`).

## Uncalled Routines, Dead Code, and Developer Diagnostic Printfs

Full-tree decompilation exposes several unused routines and authentic developer diagnostics still shipped in retail binaries:

- **Uncalled static routines:** `ending_play_sound_entry()` in `src/GTEND/ending_play_sound_entry.c` (plays an entry from a 20-byte sound table) and `mc_set_draw_callback_gtos()` in `src/GTOS/mc_set_draw_callback.c` (sets `MemoryCardState::draw_func`) have zero callers in any executable.
- **Stranded Western `hex_dump` (`src/GTMAIN/hex_dump.c`, `src/GTMAIN/race_params_load.c`):** In Japan, `load_race_params()` logs `"Race Paramater Number = %d %08X\n"` (sic) and dumps 32 bytes with `hex_dump()`. North America and Europe removed that call site, leaving `hex_dump()` and its static helper `hex_dump_line()` linked as dead code in both Western `GTMAIN.EXE` binaries.
- **Dormant 5-language selector in North American `GTOS.EXE` (`src/GTOS/shell_main_loop.c`, `src/GTOS/language_select_us.c`, `src/GTOS/language_select.c`):** North America passes `skip_language = 1` to `language_select()`, bypassing the language picker, yet compiles and links the complete 5-option `language_select_update()` and `language_select_draw_us()` routines alongside Europe's identical screen.
- **Empty US `show_region_screen()` stub (`src/BOOT/region_screen.c`):** North American `BOOT` still calls `show_region_screen()` and keeps `short vram_clear_rect[4] = { 0, 0, 640, 512 };` in `.data`, even though the function body does nothing (reserving only a 16-byte stack frame).
- **Custom `__divdi3` with live return-address trap (`src/GTMENU/divdi3.c`, `src/GTMAIN/camera_queries.c`):** Rather than linking stock `libgcc.a`'s `__divdi3`, Polyphony wraps `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) with a custom `__divdi3` that checks `if (v == 0)`, reads `$31` (`$ra`), calls `printf("Division by Zero, called by %08X\n", ra)`, and returns `0`.
- **Leftover retail TTY `printf`s:** Retail executables still emit debug strings to the PlayStation TTY, including `"drug name %d <%s><%s>\n"` (drag-race 0–400m/0–1000m record entry in `src/GTMAIN/name_entry.c`), `"Race Paramater Number = %d %08X\n"` (JP `src/GTMAIN/race_params_load.c`), `"kanji cache area : %x (size=%x)\n"` (`src/GTOS/menu_setup_ot_buffers.c`), and startup heap bounds warnings in Western `GTOS` (`src/GTOS/main_west.c`).

## Verified Bugs Preserved in the Matched Code

Matching the original machine code byte-for-byte surfaced real bugs present in the retail executables:

- **Off-by-one `.bss` clear and Japanese `argc`/`argv` wipe (`src/start.c`):** Every executable's startup routine `_crt_start` clears `.bss` downward with:
  ```c
  g_crt_main_argc = argc;
  g_crt_main_argv = argv;
  p = (long *)end;
  while (p >= (long *)_fbss) {
      *--p = 0;
  }
  ```
  1. Using `>=` instead of `>` executes one extra iteration when `p == _fbss`, zeroing the 4 bytes immediately *before* `_fbss` (the final word of `.data`).
  2. In Japan, `g_crt_main_argc` (`argc`) and `g_crt_main_argv` (`argv`) were uninitialized (`COMMON`/`.bss`), so the clear loop immediately erased `argc` and `argv` right after storing them. North America and Europe fixed the second bug by explicitly initializing both to `0` (moving them into `.data`), while keeping the `>=` off-by-one loop.
- **Unreachable `mode == 37` check in Western PAL display setup (`src/BOOT/disp_mode.c`):** `disp_set_mode(int arg0)` masks `int mode = arg0 & 7;` at entry (restricting `mode` to `0..7`), then under `#if defined(VERSION_US) || defined(VERSION_EU)` tests `if (mode == 7 || mode == 37)` to choose `screen.y = 0x10` vs `0x18`. Because `mode` can never equal `37` (the raw `arg0` value `0x20 | 5` passed by EU's `show_region_screen()`), the `mode == 37` arm is dead code and EU mode `37` always falls through to `screen.y = 0x18`.
- **Double-drawn license medal icons in Western `GTMENU` (`src/GTMENU/license_results.c`):** When adding best-time text to the License Center summary screen, Western builds call `draw_menu_icon(ot, (short)x, (short)y, idx + 19);` inside `if (show_times) { if (grade != 0) ... }` and then draw the exact same icon a second time immediately below (`if (results[i] != 0)`).

## Hybrid Compiler & Assembler Mix Across 15 Executables

Reproducing all 15 executables byte-exact proves that Gran Turismo was not built with a single compiler or SDK drop — it combines **four distinct C compilers** and **four assemblers** inside a single linked binary:

1. **Game C code — GNU C 2.7.2 (`gcc-2.7.2-sn32`) + GNU `as` 2.8.1:** Compiled with `-G0 -mmips-as -fsigned-char` across a mix of `-O2` and `-O1 -fschedule-insns -fschedule-insns2` (with per-unit `-frerun-cse-after-loop`, `-mhard-float`, and `-fforce-addr` variants recorded in the build tables under `config/gt/`). All 15 executables have empty `.sdata` and `.sbss` (`-G0`; no code addresses `$gp`, though the linker still sets header `gp0 = ceil16(_fbss) + 0x8000`).
2. **In-house 24-voice SPU sound driver — SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`):** **100 sound-driver C units** across the four audio-enabled programs (`10` in `GTEND`, `23` in `GTOS`, `31` in `GTMENU`, `36` in `GTMAIN`), compiled as raw ELF32 objects and linked directly by `gnu-ld` on 4-byte section boundaries (even where `.text` starts at `12 mod 16` in EU `GTMAIN`).
3. **Sony `3.7-unix` NEWS-OS archives (Japan only):** `LIBETC.A`, `LIBCD.A`, `LIBPRESS.A`, and JP `GTEND`'s `LIBGPU` (`src/lib/gpu/ext_37.c`, `prim_37.c`, `sys_37.c`) were built with **GNU C 2.6.0** + **Sony NEWS-OS MIPS RISCompiler `as` 2.11** (`vstamp = 0x020b`), while `LIBCARD.A` was compiled with **Sony NEWS-OS native MIPS `cc` 2.11** (`ccom2.11`/`uopt2.11`/`ugen2.11`/`as12.11`).
4. **Sony Runtime Library 4.1 / 4.2 / 4.2-patches:** Compiled with **Cygnus/Sony GCC 2.7.2** (`-O2 -G0 -fsigned-char -mmips-as`, with divide-by-zero traps enabled) and assembled with Unix MIPS `as`.

## Startup, Custom Mini-CRT, and Cross-Executable Infrastructure

Because each of the five executables loads standalone at `0x80010000` with no resident kernel library beyond BIOS syscalls and Sony's SDK, Polyphony links a compact custom C runtime and shared subsystems into every program:

- **`src/start.c` (`0x80010000`–`0x80010158`):** Hand-written entry `_start` saves caller `$s0`–`$s7`, `$sp`, and `$ra`, switches `$sp` if `g_crt_stack_top` is non-zero, and jumps to `_crt_start` (which records section extents `_ftext..etext`, `_fdata..edata`, `_fbss..end`, clears `.bss`, calls `crt_runtime_init()`, invokes `main(argc, argv)`, and passes its return value to `crt_exit` / `__do_global_dtors` / `_crt_exit`). A companion return trampoline `_crt_return` restores `$s0`–`$s7`, `$sp`, and `$ra` to return cleanly to a parent loader.
- **Custom mini-CRT (`src/crt/` and shared `src/GTMAIN/crt_runtime_init.c`..`crt_getcwd.c`, 39 routines, `6,212` B per region in `GTMAIN`):** Every executable pulls in `src/crt/exit.c` (plus program-specific variants `exit_gtend.c`, `exit_gtmenu.c`, `exit_gtos.c` with `__main`, `__do_global_ctors`, `__do_global_dtors`), `src/crt/_exit.c` (BIOS `A(0x06)` `_exit` stub), `src/crt/heap.c` (16 KiB `.comm` buffer), `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`), custom `_doprnt`/`crt_sprintf_gtos_alias` (`crt_sprintf.c`, `fmt_emit_hex.c`), path resolution (`path_resolve` in `path_resolve.c`, `crt_getcwd` in `crt_getcwd.c`), and five hand-written word-aligned MIPS assembly string/memory routines (`crt_memset`, `crt_strcpy`, `strcmp`, `crt_strlen`, and `crt_strrchr`) alongside Sony's `LIBC` kernel stubs (`src/lib/c2/`).
- **Duplicated engine infrastructure across executables:** Alongside the mini-CRT and the 100-unit IDO 7.1 sound driver, all five programs duplicate core subsystems (CD-ROM ISO 9660 directory/TOC loader, `@(#)GT-ZIP` forward LZ77 decoder, `GtosSpuState` SPU-RAM persistence & CRC-16/rolling checksum, ordering-table pools, VSync callback lists, controller polling/neGcon decoding, and stack-copied BIOS `A(0x43)` `Exec` trampolines), while `GTOS` and `GTEND` both duplicate the GTE `LZCS`/`LZCR` MDEC video decoder and CD-XA streaming controller.

Proof: `src/start.c`, `src/crt/exit.c`, `src/crt/exit_gtend.c`, `src/crt/_exit.c`, `src/crt/heap.c`, `config/gt/BOOT.LNK`, `config/gt/GTEND.LNK`.

## Verified Physics, AI, and Replay Mechanisms in `GTMAIN`

- **Western Arcade Mode Runs Physics at `1.25×` Time-Warp Speed (`game_mode_settings.c`, `set_catchup_base_scale.c`, `car_reset.c`, `car_update_time_step.c`):** In North America and Europe (`#if defined(VERSION_US) || defined(VERSION_EU)`), `apply_game_mode_settings` calls `set_catchup_base_scale(125)` whenever `g_gtmain_session_settings[0] == 1` (`START_GTOS`, Arcade Mode), setting `g_gtmain_ai_handicap_global_scale = 5120` (`1.25` in `Q12`) instead of `4096` (`1.00`). Because `car_reset`, `catchup_params_init`, and `battle_apply_catchup` all apply `g_gtmain_ai_handicap_global_scale` to each car's `scale` (`+0x6A6`) — which `car_update_time_step` directly multiplies into `car->dt` — every car in Western Arcade Mode simulates physics 25% faster against the wall-clock race timer than in Japanese Arcade Mode or GT Simulation Mode, using identical car specs.
- **Rubber-Banding Literally Warps Individual Cars' Physics Clocks (`car_update_time_step.c`, `ai_update_catchup.c`, `battle_apply_catchup.c`, `catchup_params_init.c`, `step_race_physics.c`):** Gran Turismo's catch-up system does not cheat tire grip or horsepower in Mode 0 or 2P Battle — it scales each car's own physics timestep `car->dt = (car->scale * g_gtmain_phys_dt_fixed) / 4096`. In single-player races, AI catch-up is evaluated along a chain of adjacent cars toward the player (`±10%` default time-warp, with two additional corner-speed modes in `g_gtmain_ai_rubberband_mode`); in 2P Battle, the trailing player receives up to `+15%` (Weak) or `+20%` (Strong) local time acceleration, disabled in pit lane.
- **Hidden Built-In ABS and 2WD-Only TCS (`car_apply_abs.c`, `car_apply_tcs.c`, `car_update_player_controls.c`, `gtmain_race_setup.c`, `car_physics_init.c`):** Although GT1 exposes no assist toggles in its UI, both proportional ABS and 2WD-only TCS run active by default (`race_setup_defaults`). Installing a Brake Balance Controller actually alters the ABS pullback slope (`160 - setting`, default `70`), while `car_update_player_controls` unconditionally forces TCS on in Reverse (`gear == 0`).
- **Sequential Twin-Turbo Lag Simulation & Blow-Off Valve Trigger (`engine_init_turbo_curve.c`, `engine_calc_turbo_boost.c`, `car_engine_torque.c`):** GT1 simulates two independent turbocharger spool shafts (`car->spool[0..1]`) with per-stage first-order lag rates and parabolic boost curves, plus a dedicated blow-off valve audio state machine (`car->f32`) that fires when throttle drops below 50% and re-arms above 75%, alongside a rev limiter with 500 RPM hysteresis.
- **Original Roll-Damper Copy-Paste Bug & Identical ATTESA Lateral-G Branches (`update_car_suspensions.c`, `car_physics_init.c`, `car_drivetrain.c`):** In `update_car_suspensions` (`update_car_suspensions.c`, all regions), roll spring torque uses the front/rear roll lever-over-inertia constants (`c6c`, `c70`), but roll damper torque immediately below uses the *pitch* lever-over-inertia constants (`c64`, `c68`). Separately, in `car_calc_drivetrain` (`car_drivetrain.c`), active rear-biased AWD (`drive_type == 4`) computes `|lat_accel|` (`f788`) and branches on `if (lat > 0)`, yet both branches execute the exact same torque-split formula.
- **Exact Slipstream Geometry: `100 km/h` Threshold, 1-Second Wake, 75% Drag & Downforce Cut (`car_proximity.c`, `update_car_physics.c`, `physics_tables.c`):** Drafting activates only behind cars traveling faster than `100 km/h` (`0x1BC88` Q12 m/s), extends exactly `1.0` second behind within the leader's half-width, and linearly scales both aerodynamic drag and downforce down to `25%` (`g_gtmain_slipstream_min_drag_q12 = 1024`) in full draft — while `car_build_physics_params` adds `10%` of combined wing downforce as induced drag.
- **NTSC `3000 Hz` (`1/3 ms`) vs PAL `1000 Hz` (`1 ms`) Sub-Frame Race Clock (`race_clock_tick.c`, `race_ctrl_check.c`, `car_lap_timing.c`):** To eliminate cumulative rounding drift at 60 Hz (`16.667 ms/frame`), JP and US `GTMAIN` tick the race clock in `1/3 ms` increments (`+50` at 60 Hz, `+100` at 30 Hz) and divide by `3` on readout, whereas PAL (`VERSION_EU`) ticks directly in `1 ms` increments (`+20` at 50 Hz, `+40` at 25 Hz). Both linearly interpolate exact sub-frame crossing times for laps, splits, and `50/100/200/400/1000 m` checkpoints.
- **Delta-Masked RLE Replay Codec with 4-Bit Pedals (`input_stream_record.c`, `input_stream_put_run.c`, `input_stream_play.c`):** Replays achieve compact deterministic playback by quantizing throttle and brake into 4-bit nibbles inside a 4-byte controller frame (`pad_flags`, `buttons`, `steer`, `pedals`), emitting only changed fields under a 4-bit mask with inline 3-bit repeat counts (`0..7`) and 1-to-4-byte prefix-coded extended runs up to an `8,184`-byte stream cap.
- **Regional Gameplay Fixes Across JP → US → EU:** Verified in matched C: (1) Western `car_calc_drivetrain` (`car_drivetrain.c`) switches clutch engagement above `10 km/h` from launch mode (`2`) to rev-matching (`3`); (2) Western `car_update_gearbox` (`car_update_gearbox.c`) fixes neutral free-rev fixed-point truncation, and Europe adds a `hold_shift` parameter preventing 50 Hz double-shifts (`car_select_gear.c`); (3) Western `car_update_pit_state` (`car_update_pit_state.c`) skips the 5-second pit stop when all four tires are unworn; (4) `engine_sample_dyno` (`engine_torque_curve.c`) splits into three regional unit conversions (`PS` + `kgf·m` in JP, `BHP` + `kgf·m` in EU, `BHP` + `lb·ft` in US); and (5) `car_update_feedback` (`car_update_telemetry.c`) adds `abs(v)` in US/EU to fix curb vibration when reversing.

## Simulation Mode Runs on a Pre-Tokenized Binary HTML Browser (`GTMENU.EXE`)

Gran Turismo's entire Simulation Mode UI—652 screens spanning dealerships, tuning shops, garage, car wash, machine tests, and memory-card dialogs (`g_gtmenu_html_page_table[652]` in `src/GTMENU/page_table_lookup.c`)—is authored as HTML pages compiled offline into a custom binary bytecode interpreted at runtime by `load_menu_page` (`src/GTMENU/load_menu_page.c`).
- Supports 23 HTML tag opcodes (`<A>`, `<AREA>`, `<BODY>`, `<TABLE>`, `<TR>`, `<TD>`, `<TH>`, `<IMG>`, `<MAP>`, `<FONT>`, `<FRAMESET>`, lists, headings) with bit 7 (`0x80`) flagging closing tags and opcode `0x42` encoding inline strings.
- Clickable UI hotspots are literally `<MAP>` / `<AREA SHAPE=RECT|CIRCLE HREF=...>` imagemaps (`src/GTMENU/parse_tag_area.c`, `src/GTMENU/link_area.c`), navigated via 4.12 fixed-point directional cone scoring (`cursor_navigate_dir_gtmenu`, `src/GTMENU/cursor_navigate.c`) and an exponentially easing cursor (`cursor_update_glide`, `cursor_glide.c`) whose background is saved and restored in interlaced mode via 17 per-field `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets (`src/GTMENU/cursor_save_bg.c`, `cursor_restore_bg.c`).

Proof: `src/GTMENU/page_table_lookup.c`, `src/GTMENU/load_menu_page.c`, `src/GTMENU/parse_tag_area.c`, `src/GTMENU/link_area.c`, `src/GTMENU/cursor_navigate.c`, `src/GTMENU/cursor_save_bg.c`.

## Why `MENU_IMG.ARC` Grew Nearly 5× in North America and Europe (Nested 5-Language `@(#)GT-ARC`)

On disc, `MENU_IMG.ARC` jumps from `25,069,888` bytes in Japan to `121,237,504` bytes in North America and `121,239,552` bytes in Europe. `menu_img_open` (`src/GTMENU/menu_img_open.c`) reveals why:
- In Japan, `MENU_IMG.ARC` is a single flat `@(#)GT-ARC` archive.
- In both North America and Europe, `MENU_IMG.ARC` was wrapped into a **two-level nested `@(#)GT-ARC`** containing **all five European language sub-archives** (English, French, German, Spanish, Italian). `menu_img_open(lang_index)` opens the outer header, seeks to `(arc->entries[lang_index].offset >> 11) + lba`, and opens the inner language archive with a second `cd_open_archive_header` call—meaning the North American disc physically carries all five localized menu image archives even though `GTOS` locks `REGION_MODE = 0` (`src/GTOS/shell_main_loop.c`).

Proof: `src/GTMENU/menu_img_open.c`, `src/GTMENU/cd_open_archive_header.c`, `src/GTOS/shell_main_loop.c`, retail ISO 9660 file sizes.

## Yen-Denominated Economy Scaled Only at Print Time, and Removed Racing-Mod Prerequisite in the West

Two verified regional logic splits show how Polyphony localized Gran Turismo's economy and progression without rewriting its underlying database:
- **Economy Scaling (`src/GTMENU/font_print_amount.c`):** Every car, tuning part, prize, and car wash (`5,000`) remains denominated in Japanese Yen in all three builds (stored divided by 100 in `GtosSpuState`). In North America and Europe, `font_print_amount` simply divides by `100` (`amount / 100`) at display time, turning ¥5,000 into `50` Cr; simultaneously, `confirm_draw` (`src/GTMENU/confirm_draw.c`) converts PS to HP via `v * 1000 / 1014`.
- **Weight Reduction Gate Removed for Racing Modification (`src/GTMENU/part_install.c`):** In Japan, `part_install_purchased` refuses Racing Modification (`0x1e`) with `-4` (`NEED-LIGHTWEIGHT.HTM`) unless Weight Reduction Stage 3 is already fitted (`part_weight_stage(car[0x0c] - 1) < 3`). North America and Europe `#if`-out that check entirely, allowing immediate Racing Modification without buying Weight Reduction Stages 1–3.

Proof: `src/GTMENU/font_print_amount.c`, `src/GTMENU/confirm_draw.c`, `src/GTMENU/part_install.c`, `src/GTMENU/car_parts_value.c`.

## Japan's Analog-Brake Flag Bug Fixed in Western Builds (`src/GTMAIN/car_controls_decode.c`)

In `GTMAIN`, `PlayerPad.analog` (`include/player_pad.h`) assigns bit `1` (`0x02`) to analog throttle and bit `2` (`0x04`) to analog brake. In Japan's `decode_car_controls` (`src/GTMAIN/car_controls_decode.c`), a copy-paste defect checked `(flags & 2) == 0` for **both** throttle and brake, coupling brake input mode to throttle input mode. North America and Europe fixed line 68 (`#if defined(VERSION_US) || defined(VERSION_EU)`) to test `(flags & 4) == 0` for the brake.

Proof: `src/GTMAIN/car_controls_decode.c`, `include/player_pad.h`.

## Single-Motor Dual Analog Downmix and DualShock Actuator Alignment (`src/GTMAIN/player_pad_update_actuators.c`)

Gran Turismo supports both Sony's original single-motor Dual Analog controller (SCPH-1180) and the dual-motor DualShock (SCPH-1200) through a unified two-channel vibration pipeline (`player_pad_update_actuators` in `src/GTMAIN/player_pad_update_actuators.c`, `pad_poll_actuator` in `src/GTEND/pad_poll_actuator.c`):
- When `PadGetState(port)` reports `2` (`PadStateFindCTP1`, single-motor Dual Analog), `act_cnt` is set to `1` and the two-motor rumble pair `(v0, v1)` is downmixed into `[0x40, (v0 != 0 || v1 >= 97)]`.
- When `PadGetState(port)` reports `6` (`PadStateStable`, DualShock), the driver queries `PadInfoAct(port, -1, 0)`, sends `[v0, v1]` via `PadSetAct`, and locks the 6-byte alignment vector `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`k_gtmain_dualshock_act_align_0` in `src/GTMAIN/mc_driver.c`) via `PadSetActAlign`.

Proof: `src/GTMAIN/player_pad_update_actuators.c`, `src/GTMAIN/mc_driver.c`, `src/GTEND/pad_poll_actuator.c`, `src/GTMAIN/car_vibration.c`.

## Retail Voice-Stealing Tie-Breaker Fallthrough Bug (All 12 Audio Executables)

When all 24 SPU voices are busy, Pass 2 of `voice_alloc` (`src/GTEND/8001705C.s`, `src/GTOS/8003C714.s`, `src/GTMENU/8002F788.s`, `src/GTMAIN/8007EE68.s`) enforces `v->active == 1` and `v->prio >= req_prio` (lower number = higher priority), then executes three tie-breaker comparisons against the best victim (`cand.prio != best_prio`, `cand.keyon < best_keyon`, `cand.age > best_age`). However, all three conditional branches jump to the replacement block, and the final fallthrough path has a `nop` instead of skipping replacement — so **every** eligible victim unconditionally replaces the previous best candidate. Priority protection still holds, but among stealable voices, Gran Turismo's retail sound driver always steals the last eligible voice in the 24-slot round-robin scan rather than the oldest or lowest-priority voice.

Proof: `src/GTEND/8001705C.s`, `src/GTOS/8003C714.s`, `src/GTMENU/8002F788.s`, `src/GTMAIN/8007EE68.s`.

## GTE Light & Color Matrices Repurposed for Frustum Culling, Reflections, Flares, and Replay LOD

Polyphony repurposed the PlayStation GTE's Light and Color matrices far beyond standard diffuse lighting, and added camera-zoom LOD promotion in replays:

- **Four-plane frustum culling (`frustum_cull_points`, `src/GTMAIN/frustum_cull_points.c`):** Loads the four side frustum plane normals into the Light (`$8..$12`) and Color (`$16..$20`) matrices, computing left/right/top/bottom clip outcodes in two `MVMVA` instructions (`0x4a4be012`, `0x4a4ce012`).
- **Real-time reflection mapping (`car_body_render`, `src/GTOS/car_body_render.c`):** Loads the view-space car orientation into the Light Matrix so `EMIT_ENV_TRI`/`EMIT_ENV_QUAD` compute reflection `(u, v)` coordinates directly from vertex normals via `GTE_ENV0`–`GTE_ENV2`.
- **Screen-space hexagonal flares (`draw_course_light_flares`, `src/GTMAIN/80026714.s`; `draw_object_light_flares`, `src/GTMAIN/8002E32C.s`):** Hijacks GTE `OFX`/`OFY` to each lamp's projected screen center and uses four `RTPT` calls over `3547/4096 ≈ √3/2` hexagonal geometry to emit 13-packet (`392` B) additive Gouraud flares (`1 DR_TPAGE 0xE1000220` + `6 POLY_G4` + `6 POLY_G3`).
- **Telephoto replay LOD promotion (`draw_course_blocks`, `src/GTMAIN/course_blocks_draw.c`):** Distant `kind == 3` course blocks normally render flares only (`draw_course_block_lod`), but when `replay_mode == 1 && H >= 0x183` (telephoto replay zoom), `draw_course_blocks` promotes them to full `draw_course_block` geometry to prevent pop-in under zoomed cameras.

Proof: `src/GTMAIN/frustum_cull_points.c`, `src/GTOS/car_body_render.c`, `src/GTMAIN/80026714.s`, `src/GTMAIN/8002E32C.s`, `src/GTMAIN/course_blocks_draw.c`.

## Exact NTSC/PAL & Hi-Fi Physical Doppler Scaling

In `update_car_audio` (`src/GTMAIN/car_audio_update.c`), Polyphony evaluates the physical Doppler ratio `((c_sound + v_cam) << 12) / (c_sound + v_car)` using four frame-rate-matched speed-of-sound constants: `0x5AAA` (NTSC 30 fps), `0xB554` (NTSC 60 fps Hi-Fi), `0x6CCC` (PAL 25 fps, exact `6/5` ratio), and `0xD998` (PAL 50 fps Hi-Fi). Separately, European `GTMAIN` (`src/GTMAIN/engine_sound.c`) removes Japan and North America's `200` RPM floor and per-frame pitch/volume slew clamps while changing engine ADSR from `0x0003000F` to `0x0007000F`.

Proof: `src/GTMAIN/car_audio_update.c`, `src/GTMAIN/engine_sound.c`.

## Real-Time 4bpp Anti-Aliased BIOS Kanji Downsampling & Zero-Contention CD/MDEC DMA Arbitration

Two low-level hardware pipelines eliminate disc bloat and DMA stalls in retail builds:

- **On-the-fly BIOS Kanji downsampling (`glyph_rasterize_4bpp`, `src/GTOS/glyph_rasterize_4bpp.c`; `glyph_cache_lookup`, `src/GTMAIN/glyph_cache_lookup.c`):** Rather than storing pre-rendered Kanji bitmaps on disc, Gran Turismo reads the PlayStation BIOS's 1-bit `15×15` Kanji ROM (`Krom2RawAdd2`) on demand, horizontally filters 4-bit nibbles through `k_kanji_nibble_aa_lut` (`k_gtmain_kanji_nibble_aa_lut`), vertically blends scanlines with a 3-of-4 phase filter into `12×12` 4bpp anti-aliased tiles, and indexes them in a radix-bit binary trie before flushing to VRAM.
- **Zero-contention CD/MDEC DMA arbitration (`movie_cd_ready_hook`, `src/GTEND/movie_cd_ready_hook.c`; `mdec_slice_next`, `src/GTEND/mdec_slice_next.c`; `movie_decode_start`, `src/GTEND/movie_decode.c`):** `movie_cd_ready_hook` inspects `MdecSlice.state` and defers CD sector DMA (`flags |= 8`) whenever MDEC is actively decoding, letting `mdec_slice_next` drain the held sector cleanly between 16-pixel slice uploads — while `GTEND` stages all 16 slices in an `80 KiB` contiguous array (`g_gtend_movie_slice_buf`) rather than `GTOS`'s 2-slice ping-pong buffer, eliminating `DrawSync(0)` stalls.
- **Regional `GTEND` interlace & Root Counter 2 tuning (`src/GTEND/frame_loop.c`):** `frame_loop_run` flips its `GPUSTAT` bit-31 interlace field-parity lock between Japan (`0 -> 1`) and North America/Europe (`1 -> 0`) and widens its Root Counter 2 post-VBlank draw delay from `0x1838` (NTSC) to `0x4E20` (PAL).

Proof: `src/GTOS/glyph_rasterize_4bpp.c`, `src/GTMAIN/glyph_cache_lookup.c`, `src/GTEND/movie_cd_ready_hook.c`, `src/GTEND/mdec_slice_next.c`, `src/GTEND/movie_decode.c`, `src/GTEND/frame_loop.c`.
