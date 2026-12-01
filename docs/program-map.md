# Program Map

Gran Turismo is split into five separate PlayStation executables per regional disc (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`). Every executable loads at `0x80010000`, enters at its own startup (`src/start.c`), and never stays resident in main RAM: moving between major modes DMAs the `0xB3C0`-byte `GtosSpuState` record into SPU audio RAM (`0x2000`) and overwrites `0x80010000` through a stack-copied BIOS `A(0x43)` (`Exec`) loader.

## The Five-Executable Chain

```mermaid
flowchart TD
    CNF["SYSTEM.CNF<br/>(STACK = 0x801FFF00)"] --> BOOT["BOOT<br/>SCPS_100.45 / SCUS_941.94 / SCES_009.84<br/>HW init, @(#)GT-ZIP splashes, async GTOS preload"]
    BOOT -->|"gtos.exe"| GTOS["GTOS.EXE<br/>Shell: title, Arcade/Sim hub, options, memory card, movies"]
    GTOS -->|"gtmenu.exe"| GTMENU["GTMENU.EXE<br/>Dealerships, garage, tuning, car & course select"]
    GTMENU -->|"gtos.exe"| GTOS
    GTMENU -->|"gtmain.exe"| GTMAIN["GTMAIN.EXE<br/>Race engine: 3D GTE renderer, physics, AI, pits, replays"]
    GTOS -->|"gtmain.exe"| GTMAIN
    GTMAIN -->|"gtos.exe"| GTOS
    GTMAIN -->|"gtmenu.exe"| GTMENU
    GTMAIN -->|"gtend.exe (ending unlocked)"| GTEND["GTEND.EXE<br/>Ending movies, staff credits"]
    GTOS -->|"gtend.exe"| GTEND
    GTEND -->|"gtos.exe (also immediately if state[+0x6BF4] == 0)"| GTOS

    SPU[("SPU RAM @ 0x2000<br/>GtosSpuState (0xB3C0 bytes)<br/>magic + payload + 32-bit checksum")]
    BOOT -.->|"SpuWrite"| SPU
    GTOS <-.->|"SpuRead / SpuWrite"| SPU
    GTMENU <-.->|"SpuRead / SpuWrite"| SPU
    GTMAIN <-.->|"SpuRead / SpuWrite"| SPU
    GTEND <-.->|"SpuRead / SpuWrite"| SPU
```

Direct chain-load call sites across all five executables:
- **`BOOT` (`src/BOOT/main.c`):** preloads `"gtos.exe"` at `end` (top of `.bss`) and hands off through `start_program` (`src/BOOT/start_program.c`) -> `exec_image` (`src/BOOT/exec_image.c`).
- **`GTOS` (`src/GTOS/exec_program.c`):** dispatches `"gtmain.exe"`, `"gtmenu.exe"`, `"gtend.exe"` (and `"gtos.exe"` in US/EU) through `spu_state_save` (`src/GTOS/spu_state_save.c`) -> `exec_boot_image` (`src/GTOS/exec_boot_image.c`).
- **`GTMENU` (`src/GTMENU/main.c`, `src/GTMENU/gtmenu_exit_to_exe_west.c`):** selects `"gtos.exe"` or `"gtmain.exe"` (`flags & 2`) and launches via `exec_overlay_image` (`src/GTMENU/exec_overlay_image.c`).
- **`GTMAIN` (`src/GTMAIN/session.c`, `src/GTMAIN/race_prize_award.c`, `src/GTMAIN/arcade_race_result.c`, `src/GTMAIN/gtmain_exec_next.c`):** selects `"gtos.exe"`, `"gtmenu.exe"`, or `"gtend.exe"` and launches via `exec_overlay_from_stack` (`src/GTMAIN/exec_overlay_from_stack.c`).
- **`GTEND` (`src/GTEND/exec_gtos.c`):** reloads `"gtos.exe"`, saves updated `GtosSpuState` to SPU RAM, stops controllers and audio, and executes `GTOS.EXE` via `psx_exe_launch` (`src/GTEND/psx_exe_launch.c`).

Full step-by-step startup and chain-load walkthrough: [systems/boot-and-chainload.md](systems/boot-and-chainload.md).

## Memory Map Across All Fifteen Executables

Every unpacked executable loads at `0x80010000` with entry `0x80010000` and initial stack `0x801FFF00`. Sections lie in GNU `ld` MIPS ECOFF order:

1. **`.text`**: startup (`0x80010000`–`0x8001008C`) and C init (`0x8001008C`–`0x80010154`/`0x80010158`), followed by the program's own C/assembly units, the SGI IDO 7.1 sound driver (all programs except `BOOT`), Sony's Runtime Library (starting with `LIBPAD`), and Polyphony's mini-CRT (`src/crt/` and shared helpers).
2. **`.rdata` and `.data`**: packed directly after `.text` (`_fdata = ceil16(.data_start)`).
3. **`.bss` and `COMMON`**: cleared to zero at boot by `src/start.c` from `_fbss` to `end`; `.sdata` and `.sbss` are empty in all 15 builds, and header `gp0 = ceil16(_fbss) + 0x8000`.


```
PlayStation Main RAM (2 MiB: 0x80000000 - 0x801FFFFF)
+-------------------------+----------------------------------------------------------+
| 0x80000000 - 0x8000FFFF | PlayStation BIOS kernel, exception vectors, A/B/C tables |
+-------------------------+----------------------------------------------------------+
| 0x80010000 (_ftext)     | src/start.c (_start, _crt_return, _crt_start .bss clear) |
|                         | Program C / assembly units                               |
|                         | In-house SGI IDO C 7.1 sound driver (all except BOOT)    |
|                         | Sony Runtime Library (LIBPAD first, then LIBGPU/SPU/...) |
|                         | Polyphony mini-CRT (src/crt/)                            |
+-------------------------+----------------------------------------------------------+
| etext .. _fbss          | .rdata and .data (_fdata = ceil16(.data_start))          |
+-------------------------+----------------------------------------------------------+
| _fbss .. end            | .bss and 16-byte-aligned COMMON blocks (zeroed at boot)  |
+-------------------------+----------------------------------------------------------+
| end .. stack            | Dynamic heap / CD staging buffer for next PS-X EXE image |
+-------------------------+----------------------------------------------------------+
| 0x801FFF00              | Initial stack pointer ($sp; grows downward)              |
|                         | 256-byte stack copy of BIOS A(0x43) Exec trampoline      |
+-------------------------+----------------------------------------------------------+

Auxiliary Hardware RAM
- Scratchpad RAM (0x1F800000, 1 KiB): GTMAIN per-tick renderer, suspension & drivetrain workspace
- SPU Audio RAM  (0x00002000, 0xB3C0 B): GtosSpuState persisted across BIOS Exec handoffs
```

### Japan (`SCPS-10045`)

| Program | Unpacked Size | Own Code End | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT` | `145,408` B (`0x23000` body) | `0x8001323C` | `0x8001D5CC` | `0x800328BC` | `0x8007B0B0` | `0x8003A8C0` |
| `GTOS` | `522,240` B (`0x7F000` body) | `0x8003C8F4` | `0x80048E64` | `0x8008EB64` | `0x801CE100` | `0x80096B70` |
| `GTMENU` | `393,216` B (`0x5F800` body) | `0x80040C9C` | `0x8004DBF0` | `0x8006F74C` | `0x8009E510` | `0x80077750` |
| `GTMAIN` | `636,928` B (`0x9B000` body) | `0x8007F208` | `0x80089E98` | `0x800AACC0` | `0x801F1C88` | `0x800B2CC0` |
| `GTEND` | `139,264` B (`0x21800` body) | `0x8001723C` | `0x800235CC` | `0x80031168` | `0x8004DA24` | `0x80039170` |

### North America (`SCUS-94194`)

| Program | Unpacked Size | Own Code End | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_US` | `165,888` B (`0x28000` body) | `0x800134B0` | `0x8001E2F0` | `0x80037CD4` | `0x800A84A0` | `0x8003FCE0` |
| `GTOS_US` | `417,792` B (`0x65800` body) | `0x8003DC20` | `0x8004B2E0` | `0x800756C4` | `0x801B56C4` | `0x8007D6D0` |
| `GTMENU_US` | `450,560` B (`0x6D800` body) | `0x80041A3C` | `0x8004F850` | `0x8007D234` | `0x800ACA00` | `0x80085240` |
| `GTMAIN_US` | `673,792` B (`0xA4000` body) | `0x8007F9C8` | `0x8008B848` | `0x800B38F4` | `0x801FB724` | `0x800BB900` |
| `GTEND_US` | `208,896` B (`0x32800` body) | `0x80017340` | `0x80023840` | `0x80042378` | `0x8005D864` | `0x8004A380` |

### Europe (`SCES-00984`)

| Program | Unpacked Size | Own Code End | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_EU` | `167,936` B (`0x28800` body) | `0x80013580` | `0x8001E3C0` | `0x8003864C` | `0x800A8E10` | `0x80040650` |
| `GTOS_EU` | `419,840` B (`0x66000` body) | `0x8003DDE8` | `0x8004B4A8` | `0x80075B3C` | `0x801B5B34` | `0x8007DB40` |
| `GTMENU_EU` | `450,560` B (`0x6D800` body) | `0x80041A50` | `0x8004F864` | `0x8007D248` | `0x800ACA10` | `0x80085250` |
| `GTMAIN_EU` | `671,744` B (`0xA3800` body) | `0x8007F80C` | `0x8008B68C` | `0x800B3744` | `0x801FB574` | `0x800BB750` |
| `GTEND_EU` | `208,896` B (`0x32800` body) | `0x8001733C` | `0x8002383C` | `0x80042374` | `0x8005D864` | `0x8004A380` |

*(Unpacked file size equals the 2,048-byte `0x800` PS-X EXE header plus the body size in parentheses.)*

## Regional Compile Guards

One source tree builds all three releases using single-define guards (detailed release comparison in [history.md](history.md)):
- **Japan (`SCPS-10045`):** unguarded default (`#else`)
- **North America (`SCUS-94194`):** `#ifdef VERSION_US`
- **Europe (`SCES-00984`):** `#ifdef VERSION_EU`
- **Shared Western code:** `#if defined(VERSION_US) || defined(VERSION_EU)`

## Systems

Every subsystem document under `docs/systems/` is indexed here, grounded directly in matched source units and headers:

### Core Runtime, I/O, and Audio
- [Boot and Chain-Loading](systems/boot-and-chainload.md) — `src/start.c`, `BOOT` startup, `@(#)GT-ZIP` splashes, SPU-RAM `GtosSpuState` handoff, and stack-trampoline `Exec`
- [Disc Preloading and Streaming Decompression](systems/disc-and-streaming.md) — async `GTOS.EXE` preload, completion barrier, and `GTEND`'s 32 KiB ring-buffer streaming LZSS decoder
- [Sound Driver](systems/sound-driver.md) — SGI IDO C 7.1 24-voice SPU driver, voice-handle locking, per-frame batched flush, and `LIBSPU` / CD-XA integration
- [Engine Sound Synthesis](systems/engine-sound.md) — `GTMAIN`'s two-channel RPM-band crossfader and regional 3- vs 4-argument pitch/volume helpers
- [Input and Controller](systems/input-and-controller.md) — pre-4.2 JP vs `4.2-patches` Western `LIBPAD`, neGcon analog button synthesis, Western peripheral filter, and 16-button auto-repeat

### Race Engine (`GTMAIN`)
- [3D Mesh Rendering and Environment Mapping](systems/mesh-rendering.md) — bit-packed polygon indices, direct inline COP2 (`GTE_RTPT`, `GTE_NCLIP`, `GTE_ENV0`–`2`) car reflection mapping, `ADD_PRIM`, and 4-entry `LIBGPU:SYS`
- [Vehicle Suspension and Car-to-Car Collision](systems/vehicle-dynamics.md) — Q12/Q16 fixed-point math (`include/gt_phys_math.h`), Scratchpad RAM (`0x1F800000`) suspension passes, and bounding-box collision impulses
- [Drivetrain, Gears, and Wheels](systems/drivetrain-and-wheels.md) — physical tire radius derivation, gear ratios, viscous center differential torque split, Western clutch threshold, and wheel spin
- [Course Progression and Pit-Stop State Machine](systems/course-and-pits.md) — `CourseLineTbl` / `PitTable` waypoint tracking and the Western four-wheel tire-wear pit guard
- [Race Flow, Exit Routing, and Replay Lists](systems/race-flow-and-replay.md) — `RaceCtrl`, post-race executable dispatch (`gtos.exe` / `gtmenu.exe` / `gtend.exe`), and replay list rendering

### Shell, Dealerships, and Ending (`GTOS`, `GTMENU`, `GTEND`)
- [Shell Menus and Dealership Buffers](systems/menus-and-garage.md) — pre-tokenized binary HTML UI engine (23 opcodes, 652 pages), 3D showroom turntable, garage 1-based car packing, and `GTOS` shell
- [Dealership Purchases and Tuning Parts](systems/purchases-and-parts.md) — yen-denominated economy (stored at 1/100 scale), car purchase validation, 20-category tuning-part database (with Western 4-byte record shrink), `SettingData` EDC, and Memory Card (`bu%d%d:%s`) I/O
- [Ending Sequence and MDEC Bitstream Decoding](systems/ending-and-video.md) — `GTEND` ending flag guard, GTE `LZCS`/`LZCR` MDEC frame decoder, and Japan's 3.7 `LIBGPU` split

## Where to find things

| To find | Look at |
| --- | --- |
| Program startup & `.bss` clear | `src/start.c` (`0x80010000`–`0x80010158`) |
| Boot sequence & `GTOS.EXE` preload | `src/BOOT/main.c`, `src/BOOT/splash.c`, `src/BOOT/cd_load_start.c`, `src/BOOT/cd_load_poll.c` |
| Stack-trampoline BIOS `Exec` handoff | `src/BOOT/start_program.c`, `src/BOOT/exec_image.c` |
| Persistent SPU-RAM state (`GtosSpuState`) | `include/gtos_state.h`, `src/BOOT/store_state.c`, `src/BOOT/state_checksum.c`, `src/GTEND/gtos_state_load.c`, `src/GTEND/gtos_state_save.c` |
| Forward LZ77 (`@(#)GT-ZIP`) & streaming LZSS | `src/BOOT/gtzip.c`, `src/BOOT/gtzip_decompress.c`, `src/GTEND/cd_lzss_decompress.c` |
| In-house IDO 7.1 24-voice sound driver | `src/GTEND/sound_driver_init.c`..`src/GTEND/800171BC.s`, `src/GTMAIN/engine_sound.c` |
| GTE 3D mesh & environment-map rendering | `include/gt_render.h`, `include/gt_mesh_render.h`, `src/GTMAIN/course_block_draw.c`, `scene_mesh_draw.c`, `scene_mesh_draw_clipped.c` |
| Suspension, collision, drivetrain & pits | `include/gt_phys_math.h`, `src/GTMAIN/update_car_suspensions.c`, `car_collision_separate.c`, `src/GTMAIN/car_drivetrain.c`, `car_build_transmission.c`, `car_update_telemetry.c`, `car_update_pit_state.c` |
| Dealership purchases & tuning part tables | `src/GTMENU/carinfo_buy.c`, `car_parts_value.c`, `prepare_shop_part_preview.c` |
| GTMENU ordering-table pool | `src/GTMENU/ot_pool.h` |
| Shell menu & memory-card records | `src/GTOS/menu_list.h`, `src/GTOS/menu_command.h`, `src/GTOS/memory_card_state.h`, `include/texture_sprite.h` |
| Controller polling, neGcon & `LIBPAD` | `src/BOOT/pad_init.c`, `src/BOOT/pad_decode_packet.c`, `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c` |
| Custom 4-entry `LIBGPU:SYS` & JP `GTEND` 3.7 GPU | `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c` |
| Polyphony mini-CRT & global ctors/dtors | `src/crt/exit.c`, `exit_gtend.c`, `_exit.c`, `heap.c` |
| GTE `LZCS` MDEC video decoder | `src/GTEND/mdec_decode_bitstream.c` |

## Source Tree Overview

| Directory | Contents |
| --- | --- |
| `src/start.c` | Startup assembly (`0x80010000`–`0x8001008C`) and C init (`0x8001008C`) shared by all 15 executables. |
| `src/BOOT/` | Bootloader, `@(#)GT-ZIP` decompressor, splash display, CD loader, SPU state writer, stack `Exec` trampoline, and extracted splash wrappers. |
| `src/GTOS/` | System shell, menu/sprite/memory-card headers, and IDO 7.1 sound driver units. |
| `src/GTMENU/` | Dealerships, garage, tuning shops, ordering-table pool, and IDO 7.1 sound driver units. |
| `src/GTMAIN/` | Race engine, 3D mesh renderer, physics, drivetrain, AI, pit logic, replays, shared mini-CRT units, and IDO 7.1 sound driver units. |
| `src/GTEND/` | Ending sequence, streaming LZSS, GTE `LZCS` MDEC decoder, credits renderer, and IDO 7.1 sound driver units. |
| `src/crt/` | Polyphony's mini-CRT (`exit.c`, `exit_gtos.c`, `exit_gtmenu.c`, `exit_gtend.c`, `_exit.c`, `heap.c`, `libgcc2.c`, `ctor_pad.c`, `rdata_pad.c`). |
| `src/lib/` | Decompiled Sony Runtime Library modules (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`). |
