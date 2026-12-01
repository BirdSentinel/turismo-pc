# Disc I/O, Archives, and Streaming

Gran Turismo bypasses Sony's blocking `CdSearchFile` for most runtime reads, running its own interrupt-driven ISO 9660 walker, a unified `@(#)GT-ARC` sector/LZSS archive loader, a `SYSTEM.DAT` (`@(#)GTENV`) path indirection table, an interrupt-driven CD-XA music state machine, and a custom MDEC movie ring buffer.

## Asynchronous ISO 9660 Directory Lookup (`src/GTMENU/cd_dir_read.c`)

Rather than blocking in BIOS/LIBCD search calls, Gran Turismo walks ISO 9660 sectors inside its CD ready callback (`cd_dir_begin_read` -> `cd_dir_sector_cb` in `src/GTMENU/cd_dir_read.c`, `src/GTMENU/cd_directory.h`):

1. **`CD_DIR_SCAN_VOLUME`:** Starts reading at ISO 9660 sector `16` (`ISO_FIRST_VOLUME_SECTOR`), validating the `"CD001"` signature on each `CdVolumeDescriptor`. Stops on `ISO_VOLUME_TERMINATOR` (`255`) and, upon finding `ISO_VOLUME_PRIMARY` (`1`), extracts the root directory extent LBA (`p->root.lba`) and transitions to `CD_DIR_WALK_PATH`.
2. **`CD_DIR_WALK_PATH`:** Splits the requested path on `'/'`, scans the loaded directory sector for each component via `cd_dir_find_entry`, and advances `g_gtmenu_cd_cur_sector_lba` to the matched extent's LBA until the path terminates.
3. **Sector Verification & Retry (`src/GTMENU/cd_read_async.c`, `cd_stop_for_retry.c`, `cd_handle_error.c`):** On every arriving data sector (`cd_read_ready_cb_gtmenu`), the CD driver reads the first 3 words (`CdGetSector(buf, 3)`) to verify `CdPosToInt(buf) == g_gtmenu_cd_cur_sector_lba`. Any sector mismatch sets error code `3` and calls `cd_stop_for_retry()` (`src/GTMENU/cd_stop_for_retry.c`, pausing and re-seeking `g_gtmenu_cd_cur_sector_lba`). On `CdlDiskError` (`5`), `cd_handle_error_boot` (`src/GTMENU/cd_handle_error.c`, `src/BOOT/cd_handle_error.c`) checks `CdlStatShellOpen` (`0x10`) to trigger `cd_on_lid_open()` / `cd_reset_disc_state()` (error `4`) versus transient read error (`2`).

## Executable Preloading and `PSLZ` Chain-Loading

- **Overlapped Boot Preload (`src/BOOT/cd_load_start.c`, `cd_load_poll.c`):** `BOOT` initiates an asynchronous `LIBCD` transfer of `"gtos.exe"` directly into free main RAM above `end` while decompressing and displaying its embedded `@(#)GT-ZIP` splash screens (`src/BOOT/gtzip.c`), spinning on the completion barrier only before saving `GtosSpuState` to SPU RAM and jumping to the stack `Exec` trampoline.
- **Runtime Chain-Loading (`cd_load_file_retry`):** `GTOS` (`src/GTOS/exec_program.c`), `GTMENU` (`src/GTMENU/main.c`, `gtmenu_exit_to_exe_west.c`), and `GTMAIN` (`src/GTMAIN/gtmain_exec_next.c`) load the next `PSLZ`-packed executable via `cd_load_file_retry`, save `GtosSpuState`, tear down `LIBCARD`/`LIBPAD`/sound/VSync callbacks, and invoke the BIOS `Exec` trampoline; the loaded executable's 92-word `PSLZ` stub then unpacks itself backward in place to `0x80010000` (see [formats.md](../formats.md)).

## `SYSTEM.DAT` (`@(#)GTENV`) Path Indirection

Every runtime executable (`GTOS`, `GTMENU`, `GTMAIN`, `GTEND`) loads `"system.dat"` into a 16 KiB buffer (`g_system_dat_buf`) via `load_system_dat` / `system_dat_load` (`src/GTMENU/load_system_dat.c`, `src/GTMAIN/load_system_dat.c`, `src/GTEND/system_dat_load.c`), fixing up 12 internal table pointers (`p18`..`p44`) in place. Asset loaders query disc filenames dynamically through `crt_getenv` (`src/GTMAIN/crt_getenv.c`) and `crt_getenv_csv_field` (`crt_getenv_csv_field.c`) against the trailing environment block at `p44`—including `"car.file"`, `"arcade.car"`, `"course.file"`, `"sky.file"`, `"pitmenu.file"`, `"arcade2.file"`, `"sound"`, `"music.file"`, `"menu.cursor"`, and `"menu.shortcut"`.

## Universal `@(#)GT-ARC` Archive & Streaming LZSS Layer

`CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT` all share Polyphony's `@(#)GT-ARC` archive reader (`cd_open_archive_header` in `src/GTMENU/cd_open_archive_header.c`, `cd_load_archive_entry` in `src/GTMENU/cd_load_archive_entry.c`):

- **Header Discovery:** `cd_open_archive_header` reads the first 2,048-byte sector at the archive's base LBA, computes `size = *(short *)(sector + 14) * 12 + 16`, allocates and copies the full directory table, and streams any overflow sectors beyond 2 KiB.
- **Raw vs Streaming LZSS Dispatch:** `cd_load_archive_entry` inspects `header->flags & 0x8000`:
  - **Clear (`0`):** Performs a sector-aligned synchronous read from `base_sector + (entry.offset / 2048)` via `cd_read_sectors_sync`.
  - **Set (`0x8000`):** Streams compressed bytes from `(base_sector * 2048) + entry.offset` directly into destination RAM through `cd_read_lz_stream` (`src/GTMENU/cd_read_lz_stream.c`, identical algorithm in `src/GTEND/cd_lzss_decompress.c`) using a **32 KiB stack ring buffer (`unsigned char ring[16][2048]`, 16 CD sectors)**—decoding forward LZ77 tokens on the fly without an intermediate buffer.
- **Western Ring-Buffer Recovery Fix (`cd_lz_wait_sector`, `src/GTMENU/cd_lz_ring.c`):** When the 16-sector LZ ring fills (`cnt >= 16`), `cd_lz_sector_cb` pauses the CD stream. In Japan, `cd_lz_wait_sector` aborts with `-1` if the stream is stopped with zero queued sectors (`g_gtmenu_cd_ring_buffered_count == 0`). North America and Europe rewrote `cd_lz_wait_sector` into a recovery loop that returns `-1` only on lid-open (`g_gtmenu_cd_status_code_west == 4`) and otherwise re-installs `cd_lz_sector_cb` and restarts reading at `g_gtmenu_cd_cur_sector_lba` via `cd_read_start_sector`.

## Per-Archive Streaming Patterns

- **`CAR.DAT` (`load_car_slots`, `src/GTMENU/load_car_slots.c`):** Deduplicates the active car list, **insertion-sorts distinct car IDs in ascending LBA order** to avoid backward CD seeks, and loads each car as an adjacent pair of archive entries: `2 * (id + car_file_base)` (texture image at `+0x60` uploaded to VRAM + per-color 512-byte CLUTs at `+0x8060`) followed by `2 * (id + car_file_base) + 1` (3D mesh). `car_file_set_base` (`src/GTMENU/car_file_set_base.c`) switches `car_file_base` between `0` (stock bodies) and `carcode_count` (Racing Modification bodies).
- **`CARCADE.DAT` (`src/GTOS/carcade.h`, `carcade_read_maker_step.c`):** Opened in `GTOS` Arcade Mode car selection; streams manufacturer car slots asynchronously per frame (`carcade_poll_player_load`, `carcade_abort_read`) so players can scroll smoothly without stalling.
- **`COURSE.DAT` (`src/GTMAIN/course_data.h`, `course_data.c`):** Loaded in `GTMAIN` and fixed up in place by `course_set_pointers`, resolving `nodes` (`TrackNodes`), `models` (`ModelTable`), meshes, and `camera_events` (`CameraEventList`).
- **`MENU_IMG.ARC` and `MENU_RAW.ARC` (`src/GTMENU/menu_img_open.c`, `menu_img_load.c`, `resource_name_index.h`):**
  - `MENU_RAW.ARC` is loaded whole into RAM and holds the newline-delimited filename list at `*(int *)(base + 0x1C)`, indexed into `ResourceNameIndex` (`find_resource_name`) to translate string names (like `"system.tim"` or `"LOADSAVE.HTM"`) into integer `MENU_IMG.ARC` entry indices.
  - **Flat vs Two-Level Nested Archive:** In **Japan**, `MENU_IMG.ARC` (`25.07 MB`) is a flat `@(#)GT-ARC`. In **North America and Europe** (`121.24 MB`, nearly 5× larger), `MENU_IMG.ARC` is a **two-level nested `@(#)GT-ARC`**: `menu_img_open(lang_index)` reads the outer header, computes sub-archive LBA `(arc->entries[lang_index].offset >> 11) + lba`, and calls `cd_open_archive_header(0, &sub_lba, 0, 0)` a second time to open the selected language's inner archive.

## CD-XA Music Streaming (`MUSIC.DAT`)

Interleaved CD-XA music tracks (`struct XaTrack { int offset; int sectors; }` in `include/xa_track.h`, relative to `MUSIC.DAT`'s base LBA) run on an asynchronous interrupt-driven state machine (`src/GTMAIN/xa_stream.h`, `xa_sync.c`, `xa_filter.c`, `xa_check_end.c`, `xa_disc_error.c`, `xa_restart_pause.c`; mirrored in `src/GTOS/xa_stream_set_mode.c`..`xa_stream_finish.c`):

1. **Startup Sequence (`xa_sync_callback`, `src/GTMAIN/xa_sync.c`):** Chains non-blocking `CdControlF` commands across `CdlComplete` interrupts:
   `xa_send_filter` (`CdlSetfilter` with file `g_gtmain_xa_filter_file` and channel `g_gtmain_xa_filter_channel`, `XA_WAIT_FILTER`) -> `CdlSetmode` (`XA_WAIT_MODE`) -> `CdlSetloc` (`XA_WAIT_SETLOC`) -> `CdlReadS` (`XA_WAIT_READ`) -> polls `CdlNop` until `CdlStatRead` is set, then issues `CdlGetlocL` (`XA_WAIT_GETLOC`).
2. **Interleave-Aware Loop Detection (`gtmain_xa_check_end`, `src/GTMAIN/xa_check_end.c`):** Converts the `CdlGetlocL` position with `CdPosToInt`, masks out intra-interleave sector bits (`pos = (pos & ~mask) | (start & mask)`), and compares against `end` (`g_gtmain_xa_end_sector`). When `pos >= end`, resets `g_gtmain_xa_cur_sector = start` and either stops (`xa_pause_for_stop`, `xa_repeat == 0`) or loops seamlessly (`xa_pause_for_restart` -> `XA_WAIT_RESTART_PAUSE` -> `xa_send_filter`, `xa_repeat != 0`).
3. **Disc Error Recovery (`xa_handle_disc_error`, `src/GTMAIN/xa_disc_error.c`):** On `CdlDiskError`, if `CdlStatShellOpen` is set it calls `cd_reset_disc_state()` and restores normal CD callbacks (`xa_restore_cd_callbacks`). On a transient `CdlStatError`, if the error occurred during a `CdlGetlocL` poll (`XA_WAIT_GETLOC`), it ignores the missed position query and resumes `XA_READING`; otherwise it pauses cleanly via `xa_pause_for_stop()`.

## FMV Streaming (`STREAM.DAT`, `src/GTOS/play_opening_movie.c`, `movie_ring_push_sector.c`)

Opening and ending FMVs stream from `STREAM.DAT` (located once by `stream_file_locate` in `src/GTOS/stream_file_locate.c` / `src/GTEND/stream_dat_locate.c`; clips indexed by `movie_select_clip` in `src/GTOS/movie_select_clip.c` adding `STREAM.DAT`'s base LBA to the `(sector_offset, sector_count)` pair in `SYSTEM.DAT`):

- **Movie Ring Buffer (`MovieRing`, `include/movie_ring.h`):** `play_opening_movie` (`src/GTOS/play_opening_movie.c`) allocates **`77` frame buffers in Japan (`76` in US/EU)** of **`8,064` bytes** (`4 × 2,016` B) each.
- **Sector Framing (`movie_ring_push_sector`, `src/GTOS/movie_ring_push_sector.c`):** Reads 10 words (`8`-byte XA subheader + `32`-byte `MovieSectorHeader`), verifies magic `0x0160` and custom type `0x5349` (`"IS"`), skips out-of-order or overrun frames using `MOVIE_RING_SKIP` (`2`), reads `504` words (`2,016` B) of custom MDEC frame payload per chunk, and sets `MOVIE_RING_END` (`4`) once `incoming >= (last_frame & 0x3FFFFFFF)`.
