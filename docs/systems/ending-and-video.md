# Ending Sequence, Credits, and MDEC Video Streaming

`GTEND.EXE` is Gran Turismo's self-contained ending movie and staff-credits executable. It pairs a custom Root-Counter-timed interlaced frame loop with a DMA-arbitrated CD-to-MDEC video ring, a GTE `LZCS`/`LZCR`-accelerated bitstream decoder, CD-XA audio sync, and regionally tuned staff-credits scroll timing.

## Entry Guard, Setup, and Return Handoff to `GTOS` (`main.c`, `exec_gtos.c`)

`main` (`src/GTEND/main.c`) initializes callbacks, CD-ROM, the SGI IDO 7.1 sound driver (`sound_driver_init`), controllers (`pad_init`), GPU (`ResetGraph(3)`), GTE (`InitGeom()`), installs `sound_driver_vsync_tick_us` on the VSync list, and reads `GtosSpuState` from SPU RAM at `0x2000` (`gtos_state_load`):

- **Fast-exit guard:** Immediately checks `g_gtend_gtos_state[0x6BF4]`. If that ending trigger byte is `0` (including on a cold standalone boot with zeroed SPU RAM), `GTEND` skips `"system.dat"` and playback and immediately calls `exec_gtos()`.
- **Credits & movie setup (flag nonzero):** Loads `"system.dat"` (`0x4000`-byte buffer `g_system_dat_buf`), locates `STREAM.DAT` (`stream_dat_locate`), loads the ending instrument bank (`ending_load_inst_bank`), locates `MUSIC.DAT` (`music_file_locate_us`), enables CD audio mixing (`spu_set_cd_enable(1)`, `g_gtend_cd_audio_volume = 0x7FFF`), runs `ending_run()`, and then calls `exec_gtos()`.
- **Return handoff (`exec_gtos`, `src/GTEND/exec_gtos.c`; `gtos_state_save`, `src/GTEND/gtos_state_save.c`; `psx_exe_launch`, `src/GTEND/psx_exe_launch.c`):**
  1. Resets the CRT heap (`heap_init`) and loads `"gtos.exe"` via `cd_file_load_retry`.
  2. Adds elapsed playtime (`g_gtend_session_vsync_ticks / 50` in Europe, `/ 60` in Japan/USA) to `state->data[0x3C]`, stamps `GTOS_STATE_MAGIC` (`"GTOS"` JP / `"GTos"` US & EU), recomputes the 32-bit rolling-sum + CRC-16 checksum (`gtos_state_checksum`), zeroes all 24 hardware SPU voice volume registers, and DMAs `0xB3C0` bytes back to SPU RAM `0x2000`.
  3. Shuts down pads, sound driver (`sound_driver_quit`), VSync list, and callbacks (`StopCallback`).
  4. Enters a critical section, flushes caches, copies `psx_exe_exec_trampoline` (`src/GTEND/psx_exe_exec_trampoline.c`, `0x100` bytes) onto the stack, copies the loaded `GTOS.EXE` text into `head.exec.t_addr`, and invokes BIOS `A(0x43)` (`Exec`) with `k_gtend_exec_stack_addr`.

## Interlaced Frame Loop and Root Counter 2 Draw Scheduling (`frame_loop.c`, `ending.c`)

`ending_run` (`src/GTEND/ending.c`) configures a 32-entry ordering table (`g_gtend_ot_buffer`), double-buffered `16 KiB` primitive buffers (`g_gtend_gpu_packet_pool`), and `640×480` interlaced display via `disp_set_mode` (`src/GTEND/disp_set_mode.c`), with regional mode words reflecting both the Western 8-entry mode table and PAL video output:
- **Japan:** `disp_set_mode(13)` (`0x08 | 5` — `640×480` interlaced, NTSC)
- **North America:** `disp_set_mode(14)` (`0x08 | 6` — `640×480` interlaced, NTSC; mode index shifted +1 by the added `640×256` entry)
- **Europe:** `disp_set_mode(46)` (`0x20 | 0x08 | 6` — `640×480` interlaced, PAL `SetVideoMode(1)` with `screen.y = 24`)

`frame_loop_run` (`src/GTEND/frame_loop.c`) drives `ending_update`, `ending_is_done`, and `ending_draw` at **half vertical refresh rate** (`30 Hz` NTSC / `25 Hz` PAL, waiting `while (g_gtend_frame_vblank_count < 2)`):
- **Interlace field-parity lock (`GPUSTAT` `0x1F801814` bit 31):** Before entering the main loop, spins on `GPUSTAT & 0x80000000` to lock execution to a fixed interlace field. Japan locks on the `0 -> 1` edge; North America and Europe invert the wait to lock on the `1 -> 0` edge.
- **Root Counter 2 delayed OT submission (`draw_timer_handler`):** On each VSync, `frame_loop_vsync_handler` arms hardware **Root Counter 2 (`0xF2000002`, sysclk/8)** for **`0x1838` (`6,200` ticks ≈ `1.46 ms`) in Japan/USA** or **`0x4E20` (`20,000` ticks ≈ `4.72 ms`) in Europe**, firing `disp_draw_ot(1)` cleanly after vertical blanking.

## Pipelined CD-to-MDEC Movie Ring and DMA Arbitration

`ending_run` allocates the entire streaming pipeline from the CRT heap before calling `ending_movie_init` and `ending_movie_open(9)` (`src/GTEND/ending_movie.c`, `src/GTEND/stream_dat_select_movie.c`):
- **4-slot CD frame ring (`g_gtend_movie_ring_bufs[0..3]`):** Four `30,240`-byte buffers (`15` × `2,016`-byte sector payloads).
- **Double-buffered MDEC run-level buffers (`g_gtend_movie_rl_buf`):** `0x40000` bytes split into two `128 KiB` RL buffers (`movie_set_rl_buffers`), alternated on every frame in `movie_decode_frame_gtend` (`src/GTEND/movie_frame.c`).
- **16-slice VRAM upload staging area (`g_gtend_movie_slice_buf`):** `0x14000` bytes (`16` × `0x1400` = `80 KiB`). Unlike `GTOS`'s 2-slice ping-pong decoder (`src/GTOS/mdec_slice.c`, which calls `DrawSync(0)` in 16-bit mode), `GTEND`'s `movie_decode_start` (`src/GTEND/movie_decode.c`) and `mdec_slice_next` (`src/GTEND/mdec_slice_next.c`) step backward across dedicated `0x1400`-byte slots (`(left - 1) * 0x1400 + g_gtend_movie_slice_buf`) so `LoadImage` uploads each finished 16-pixel column to VRAM concurrently while MDEC decodes the next column without stalling on `DrawSync`.
- **Custom `"IS"` sector protocol (`movie_ring_read_sector`, `src/GTEND/movie_ring_read_sector.c`; `MovieRing` in `include/movie_ring.h`):**
  - Reads the 10-word header (8-byte XA subheader + `StrHdr`), validating magic `0x0160` + `0x5349` (`"IS"`), `chunk`, `total_chunks`, `frame`, and `end_frame & 0x3FFFFFFF`.
  - Streams `504` words (`0x7E0` = `2,016` bytes) per sector into the active ring slot, setting `MOVIE_RING_SKIP` (`2`) to drop sectors until the next `chunk == 0` on ring overflow or sequence mismatch, and `MOVIE_RING_END` (`4`) once `frame >= end_frame`.
- **Zero-contention CD/MDEC DMA arbitration (`movie_cd_ready_hook`, `src/GTEND/movie_cd_ready_hook.c`; `mdec_slice_next`, `src/GTEND/mdec_slice_next.c`):**
  - When a CD `CdlDataReady` interrupt fires, `movie_cd_ready_hook` inspects `MdecSlice.state` (`rec + 0x24`, `include/mdec_slice.h`).
  - If MDEC is idle (`state != 0`), it pulls the sector immediately via `movie_ring_read_sector`.
  - If MDEC is actively decoding (`state == 0`), it sets **flag bit 3 (`flags |= 8`, held-sector flag)** and defers the CD DMA so CD-ROM and MDEC never contend for the PlayStation DMA bus. As soon as `DecDCToutCallback` fires `mdec_slice_next`, it uploads the finished slice with `LoadImage`, tests `if (*stream & 8)`, clears bit 3, and drains the held sector between slices.
- **XA audio sync & VRAM double buffering (`movie.c`, `cd_ready.c`, `xa_check_end.c`, `ending_movie_update.c`):**
  - `movie_set_sectors` configures double-speed CD-XA streaming (`xa_set_cd_mode(0x80)`, `xa_set_filter(1, 7)`, `xa_set_loop(0)`, sector range from `STREAM.DAT` table entry 9).
  - `cd_ready_callback` (`src/GTEND/cd_ready.c`) invokes `movie_cd_ready_hook` on every `CdlDataReady` sector and calls `xa_check_end` (`src/GTEND/xa_check_end.c`) on non-hooked sectors (`(buf[1] & 0x80) == 0`) to pause cleanly at the end sector; `movie_poll_status` (`src/GTEND/movie_poll_status.c`) gates decoding on both XA play state (`xa_poll_state(0)`) and ring/MDEC readiness.
  - After a 15-frame startup countdown (`g_gtend_movie_play[1] = 0xF`) and 2-frame display prime (`g_gtend_movie_show_delay = 2`), `ending_movie_update` decodes alternating frames into the right-hand VRAM areas **`(640, 0)`** (`tpage = 0x0A`) and **`(640, 256)`** (`tpage = 0x1A`) from `k_gtend_movie_vram_coords` (`src/GTEND/gtend_data_0.s`), while `ending_draw` (`src/GTEND/ending_draw.c`) composites the ready frame as a 15-bit textured quad (`tpage | 0x320`) that fades in over the first 16 movie frames (`frame * 8`) and fades out over the final 64 scroll pixels (`level * 2`) or during `CREDITS_FADE`.

## GTE-Accelerated MDEC Bitstream Decoder (`mdec_decode_bitstream.c`)

To unpack Polyphony's custom compressed video frames into PlayStation MDEC run-level words without software bit-scan loops, `mdec_decode_bitstream` (`src/GTEND/mdec_decode_bitstream.c`) uses the GTE's `LZCS` / `LZCR` leading-zero hardware registers (`mtc2 $30`, `mfc2 $31`):

1. Copies the 2-word MDEC header (`out[0..1]`), computes `blocks = ((w + 15) >> 4) * ((h + 15) >> 4) * 6`, and allocates `blocks * 2` bytes on the stack via `__builtin_alloca`.
2. Decompresses the planar DC coefficient stream via forward LZSS (`lzss_decompress`, `src/GTEND/lzss_decompress.c`) into `blocks` high bytes followed by `blocks` low bytes, interleaving `(*dc_hi++ << 8) | *dc_lo++` at the start of each 8×8 block.
3. Decodes AC coefficients from a 32-bit bit buffer:
   - Leading `1` (`(int)buf < 0`): top 3 bits `< 6` emits `0xFE00` end-of-block (2 bits); `6` emits `+1` (`0x0001`, 3 bits); `7` emits `-1` (`0x03FF`, 3 bits).
   - Leading `0`: GTE `LZCS`/`LZCR` computes `lz`; `lz == 5` reads a raw 16-bit escaped RLE word after 6 prefix bits; `(buf >> 23) == 0` consumes 9 zero bits and indexes the extended table; otherwise indexes 64-word-per-`lz` table `k_gtend_mdec_vlc_table_base` (`val >> 26` = bit length, low 16 bits = MDEC word).
4. Pads remaining words up to `out[0] << 2` bytes with `0xFE00`.

## Staff Credits Layout, Scroll Timing, and Regional Pacing

`credits_layout_build` (`src/GTEND/credits_layout_build.c`), `credits_reset` (`src/GTEND/credits_reset.c`), `credits_draw_text` (`src/GTEND/credits_draw_text.c`), and `credits_roll` (`src/GTEND/credits_roll.c`) drive the three-phase (`CREDITS_SCROLL -> CREDITS_HOLD -> CREDITS_FADE`) roll at **2 pixels per frame** (`credits_scroll += 2`), drawing black backing rectangles (`add_flat_rect`) and color-coded lines (pressing `START` in `ending_update` jumps straight to `CREDITS_FADE`). Because Western builds added 26 credit entries (296 vs 270) and Europe runs at 25 Hz instead of 30 Hz, Polyphony retuned spacing, hold duration, fade length, and exit delay across all three regions:

| Parameter | Japan (30 Hz) | North America (30 Hz) | Europe (25 Hz PAL) |
| --- | ---: | ---: | ---: |
| Source credit items (`g_gtend_credits_source_count`) | `270` | `296` | `296` |
| Spacer height (`type == 8`) | `104` px | `82` px | `62` px |
| Title / section top gap (`type == 0` / `type == 1`) | `500` / `104` px | `240` / `76` px | `210` / `58` px |
| Font 2 line box height (`h`) | `19` px | `20` px | `20` px |
| Post-roll hold (`credits_hold`) | `0x96` (`150` frames = `5.0 s`) | `0x5A` (`90` frames = `3.0 s`) | `0x4B` (`75` frames = `3.0 s`) |
| Fade-out threshold (`credits_fade`, `+3`/frame) | `300` (`100` frames = `3.33 s`) | `300` (`100` frames = `3.33 s`) | `250` (`84` frames = `3.36 s`) |
| Post-movie exit pause (`vsync_wait_50_frames_eu`, `src/GTEND/wait_one_second.c`) | `0x3C` (`60` vblanks) | `0x3C` (`60` vblanks) | `0x32` (`50` vblanks) |
| Root Counter 2 draw delay (`frame_loop.c`) | `0x1838` (`6,200` ticks) | `0x1838` (`6,200` ticks) | `0x4E20` (`20,000` ticks) |

## Regional Library Split in `GTEND`

Japanese `GTEND.EXE` is the sole executable among all fifteen that links Sony's `3.7` Unix `LIBGPU` (`sys.c` v1.129 with a 64-entry command queue, `src/lib/gpu/sys_37.c`) rather than the custom 4-entry `LIBGPU:SYS` linked by North American and European `GTEND.EXE` and all twelve other executables ([findings.md](../findings.md#custom-4-entry-libgpusys-queue-and-split-gtend-library-version)). All three `GTEND` builds also link a 16-byte `LIBSND:VM_VIB` stub (`src/lib/snd/vm/vm_vib.c`).

*Runtime proof boundary:* Cold-boot headless checks for `gtend_jp`, `gtend_us`, and `gtend_eu` start with zeroed SPU RAM and therefore exercise the `flag == 0` fast-exit path through SPU state reload, `GTOS.EXE` CD load, SPU state write, and BIOS `Exec` handoff rather than live credits/video playback.
