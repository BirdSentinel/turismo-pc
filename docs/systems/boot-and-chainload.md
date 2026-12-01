# Boot and Chain-Loading

Every Gran Turismo executable loads at `0x80010000`, runs from its own startup at `0x80010000`, and overwrites itself in place when transitioning to another executable. No resident kernel or loader remains in main RAM between programs.

## Startup Sequence (`src/start.c`)

All fifteen executables share the same startup unit (`src/start.c`), placed first in `.text` at `0x80010000`:

1. **`_start` (`0x80010000`–`0x8001004B`):** Hand-written MIPS assembly saves the caller's `$s0`–`$s7` into `g_boot_saved_regs[8]`, `$sp` into `g_boot_saved_sp`, and `$ra` into `g_boot_saved_ra`. If the optional custom stack pointer word `g_crt_stack_top` (defined in `src/crt/exit*.c`, initialized to `0`) is nonzero, it switches `$sp` to it; otherwise it preserves `0x801FFF00` from `SYSTEM.CNF` / BIOS `Exec`. Jumps to `_crt_start`.
2. **Return stub (`_crt_return`, `0x8001004C`–`0x8001008B`):** Restores `$ra`, `$sp`, and `$s0`–`$s7` from the save block, copies `$a0` into `$v0`, and returns to `$ra`.
3. **C initializer (`_crt_start`, `0x8001008C`):**
   - Records linker section extents (`programTextSize = etext - _ftext`, `programDataSize = edata - _fdata`, `programBssSize = end - _fbss`) alongside `_ftext`, `_fdata`, `_fbss`, and saves `argc`/`argv`.
   - Zeroes `.bss`/`COMMON` backward in 32-bit words from `end` down to `_fbss` (using `p >= _fbss`, so the final iteration at `p == _fbss` writes one off-by-one zero word at `_fbss - 4`, the last word of `.data`).
   - Calls `crt_runtime_init()` (`src/GTMAIN/crt_runtime_init.c`: `heap_init()`, `crt_env_init()`, and `crt_init_hook_noop()`).
   - Calls `main(argc, argv)`, whose compiler-emitted prologue invokes `__main()` -> `__do_global_ctors()` in `src/crt/exit*.c`.
   - Passes `main`'s return code to `crt_exit` (`src/crt/exit*.c`: `__do_global_dtors()` -> `_crt_exit()` / BIOS `A(0x06)`).

## Boot Program (`src/BOOT/`)

`BOOT` (`SCPS_100.45` / `SCUS_941.94` / `SCES_009.84`) is launched by the PlayStation BIOS via `SYSTEM.CNF` (`TCB = 4`, `EVENT = 10`, `STACK = 801fff00`). Its `main` (`src/BOOT/main.c`) executes a deterministic seven-stage boot sequence:

1. **Hardware startup:** Calls `ResetCallback()`, `CdInit()`, initializes controllers (`src/BOOT/pad_init.c` -> `PadInitDirect` + `PadStartCom`), initializes the GPU (`ResetGraph(3)`), geometry coprocessor (`InitGeom()`), and installs the VSync callback (`src/BOOT/vsync_init.c`).
2. **Initial `GtosSpuState` creation:** Zeroes the `0xB3C0`-byte persistent state block, stamps its regional magic (`0x47544F53` `"GTOS"` in Japan; `0x47546F73` `"GTos"` in North America and Europe), writes initial default fields (`unk_6b58 = 214`, `unk_6b5a = 3809`, regional flag bytes), initializes player 1 and player 2 controller binding blocks (`p1`, `p2`), and sets up default leaderboard/record tables (`src/BOOT/init_state_tables.c`, `src/BOOT/default_records.c`, `src/BOOT/gold_silver_entries.c`).
3. **Asynchronous `GTOS.EXE` preload:** Queues an asynchronous CD-ROM read of `"gtos.exe"` directly into free main RAM beginning at `end` (immediately above `BOOT`'s `.bss`), via `src/BOOT/cd_load_start.c`.
4. **Boot splash presentation (`src/BOOT/splash.c`):** Configures display buffers and ordering tables, decompresses the embedded `@(#)GT-ZIP` splash images (`src/BOOT/splash_data.s`) using the forward LZ77 decompressor (`src/BOOT/gtzip.c` -> `src/BOOT/gtzip_decompress.c`), and runs the splash sequence while `GTOS.EXE` streams from disc. In Western builds, `show_boot_splash` calls `show_region_screen()` (`src/BOOT/region_screen.c`): Europe displays the 19,876-byte warning splash (`k_boot_splash_eu_warning_gtzip`) for 150 PAL frames (3 seconds) while polling `cd_load_poll()`, then clears VRAM over 3 frames before the main splashes and passes PAL display mode `38` (vs `6` in North America and `5` in Japan); North America retains the same 19,876-byte blob in `.data` (`BOOT_US`), but its `show_region_screen()` is an empty stub.
5. **CD transfer barrier:** Spins until the asynchronous `GTOS.EXE` read completes (`src/BOOT/cd_load_poll.c`).
6. **SPU-RAM state handoff (`src/BOOT/store_state.c`):**
   - Calls `SpuInit()`.
   - Converts elapsed VSync ticks to seconds (`ticks / 50` in Europe, `ticks / 60` in Japan and North America) and adds them to offset `+0x40` of the state block.
   - Computes the 32-bit checksum (`src/BOOT/state_checksum.c`: rolling 16-bit XOR/add sum seeded at `0xAAAA` in bits `31..16`, CRC-16 polynomial `0x11021` seeded at `0x3770` in bits `15..0`).
   - Silences all 24 SPU voice volume registers (`0x1F801C00` + `i * 16`).
   - Sets the SPU transfer address to `0x2000`, switches to DMA transfer mode, writes all `0xB3C0` bytes via `SpuWrite`, waits for `SpuIsTransferCompleted(1)`, and calls `SpuQuit()`.
7. **Teardown and stack-trampoline `Exec` (`src/BOOT/start_program.c`, `src/BOOT/exec_image.c`):**
   - Stops controllers, VSync hooks, and `StopCallback()`.
   - Enters a critical section (`EnterCriticalSection()`), flushes caches (`FlushCache()`), copies the 256-byte position-independent loader (`src/BOOT/exec_image.c`) into a local 256-byte stack buffer (`int local_108[64]`), and calls it on the stack with `(load_buf, 0x801FFF00)`.
   - Running from the stack so it can safely overwrite `0x80010000`, the trampoline copies the `struct XF_HDR` header from `load_buf`, copies `head.exec.t_size` bytes from `load_buf + 0x800` onto `head.exec.t_addr` (`0x80010000`), sets `head.exec.s_addr = 0x801FFF00` and `s_size = 0`, and invokes PlayStation BIOS `A(0x43)` (`Exec(&head.exec, 1, 0)`).

## Five-Program Handoff Reference

Every executable in the chain implements the same SPU-RAM persistence contract (`include/gtos_state.h`, `0xB3C0` bytes at SPU RAM `0x2000`) and copies an identical 256-byte position-independent BIOS `A(0x43)` (`Exec`) loader onto the stack so it can safely overwrite `0x80010000`:

| Program | Entry (`main`) | SPU State Load | SPU State Save | Stack Launcher -> BIOS `A(0x43)` Stub | Outgoing Targets |
| --- | --- | --- | --- | --- | --- |
| **`BOOT`** | `src/BOOT/main.c` (`main`) | *(creates initial state)* | `src/BOOT/store_state.c` (`store_gtos_state`) | `start_program` (`src/BOOT/start_program.c`) -> `exec_image` (`src/BOOT/exec_image.c`) | `gtos.exe` |
| **`GTOS`** | `src/GTOS/main.c` (JP), `src/GTOS/main_west.c` (US/EU) | `src/GTOS/spu_state_load.c` (`spu_state_load`) | `src/GTOS/spu_state_save.c` (`spu_state_save`) | `exec_boot_image` (`src/GTOS/exec_boot_image.c`) -> `exec_trampoline` (`src/GTOS/exec_trampoline.c`) | `gtmain.exe`, `gtmenu.exe`, `gtend.exe` *(+ `gtos.exe` in US/EU via `src/GTOS/exec_program.c`)* |
| **`GTMENU`** | `src/GTMENU/main.c` (`main`) | `src/GTMENU/gtmenu_spu_state_load.c` (`gtmenu_spu_state_load`) | `src/GTMENU/gtmenu_spu_state_save.c` (`gtmenu_spu_state_save`) | `exec_overlay_image` (`src/GTMENU/exec_overlay_image.c`) -> `exec_overlay_stub` (`src/GTMENU/exec_overlay_stub.c`) | `gtos.exe`, `gtmain.exe` (`src/GTMENU/main.c` / `src/GTMENU/gtmenu_exit_to_exe_west.c`) |
| **`GTMAIN`** | `src/GTMAIN/gtmain_entry_jp.c` (`main` -> `gtmain_run_main` in `src/GTMAIN/gtmain_main.c`) | `src/GTMAIN/spu_read_gtos_state.c` (`spu_read_gtos_state`) | `src/GTMAIN/spu_write_gtos_state.c` (`spu_write_gtos_state`) | `exec_overlay_from_stack` (`src/GTMAIN/exec_overlay_from_stack.c`) -> `exec_psx_buffer` (`src/GTMAIN/exec_psx_buffer.c`) | `gtos.exe`, `gtmenu.exe`, `gtend.exe` (`src/GTMAIN/session.c`, `src/GTMAIN/race_prize_award.c`, `src/GTMAIN/arcade_race_result.c`, `src/GTMAIN/gtmain_exec_next.c`) |
| **`GTEND`** | `src/GTEND/main.c` (`main`) | `src/GTEND/gtos_state_load.c` (`gtos_state_load`) | `src/GTEND/gtos_state_save.c` (`gtos_state_save`) | `psx_exe_launch` (`src/GTEND/psx_exe_launch.c`) -> `psx_exe_exec_trampoline` (`src/GTEND/psx_exe_exec_trampoline.c`) | `gtos.exe` (`src/GTEND/exec_gtos.c`) |
