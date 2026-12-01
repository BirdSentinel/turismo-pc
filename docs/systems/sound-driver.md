# Sound Driver

Gran Turismo does not use Sony's `LIBSND` sequence or voice manager for runtime audio. Instead, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` each link an in-house 24-voice PlayStation SPU driver and custom `"SEQG"`/`"INST"` sequencer compiled with **SGI IDO C 7.1** (`-non_shared -G 0 -O2 -mips1 -EL`) and placed immediately before Sony's Runtime Library block (`LIBPAD` onward). Only `BOOT` omits this driver, using `LIBSPU` solely to transfer `GtosSpuState` into SPU RAM before `Exec`.

## Why the Sound Driver Was Compiled with SGI IDO C 7.1

While the rest of Gran Turismo's game code was compiled with GNU C 2.7.2 into MIPS ECOFF objects, the audio library (~100 C translation units across the four audio-capable executables: 10 in `GTEND`, 36 in `GTMAIN`, 31 in `GTMENU`, and 23 in `GTOS`, plus shared assembly helpers) was developed and pre-built on an SGI IRIX workstation with SGI's native **IDO C 7.1** cross-targeting little-endian MIPS I (`-non_shared -G 0 -O2 -mips1 -EL`):
- **Selective static-archive linking:** The four programs pull only the archive members they reference:
  - `GTEND` links only the minimal 24-voice SPU core, `"INST"` bank relocator, pitch/pan tables, and reverb controller (no sequencer, no engine synth).
  - `GTOS` and `GTMENU` link the SPU core **plus** the 16-track `"SEQG"` sequence player for shell and dealership music.
  - `GTMAIN` links the SPU core, `"SEQG"` sequencer, **and** the two-channel engine RPM-band crossfader (`src/GTMAIN/engine_sound.c`).
- **Direct ELF32-into-ECOFF linking:** Patched GNU `ld` 2.9.1 linked the raw ELF32 IDO 7.1 objects directly alongside the game's ECOFF objects on 4-byte boundaries (even though IDO pads each object's `.text` to 16 bytes, `GTMAIN`'s sound region starts at `8 mod 16` in Japan/North America and `12 mod 16` in Europe).

## Hardware Interface, Voice Pool, and Lock-Free Concurrency

The driver accesses the PlayStation SPU registers directly at memory-mapped base `0x1F801C00` (`src/GTEND/sound_driver_init.c`, `src/GTEND/sound_driver_tick.c`; `src/GTOS/gtos_sound_init.c`, `src/GTOS/gtos_voice_update.c`):

- **Initialization (`sound_driver_init` / `gtos_sound_init`):** Calls `SpuInit()`, sets master stereo volume (`mvol_l` / `mvol_r`) to `0x3FFF`, selects DMA transfer mode (`spu_set_transfer_mode(0)`), zeroes the 24-voice pool, seeds `last_voice = 23` so the first round-robin allocation probes voice `0`, and initializes the tick rate to `60` Hz (`scale = (rate << 8) / 60`).
- **Per-voice descriptor (`struct Voice` / `struct SpuVoice`, 40 bytes × 24 voices, `src/GTOS/voice.h`):** Stores `active`, `playing`, `keyon`, `prio`, `lock`, `dirty` bitmask (`bit 0` = pitch, `bit 1` = stereo volume, `bit 2` = `adsr1`/`adsr2`/`ssa`), `trig` (pending key-on), `stop` (pending key-off), stereo volume (`vol_l`, `vol_r`), hardware `pitch`, sample start address `ssa`, `adsr1`/`adsr2`, a caller-owned `signed char *handle` back-pointer, `age`, `timer`, `elapsed`, and reverb enable `rev`.
- **Two-level lock-free synchronization (no `EnterCriticalSection`):**
  - `lock == 0`: idle/unlocked.
  - `lock == 1`: **allocator / ownership lock** acquired by `voice_alloc` and voice setters (`src/GTMAIN/8007E728.s`, `8007E858.s`, `8007E8A8.s`) while verifying `v->handle == caller_handle` so a stolen or expired voice cannot be corrupted by a stale handle.
  - `lock == 2`: **VSync-ISR write lock** raised inside `voice_start` (`src/GTEND/800171BC.s`) and register setters while mutating multi-field voice parameters; `sound_driver_update_gtend` (`gtos_voice_update` in `GTOS`) skips any voice with `v->lock == 2` so the VSync interrupt handler never observes torn volume/pitch/ADSR state.

## 24-Voice Allocator and Stealing Policy (`voice_alloc`)

`voice_alloc(int prio)` (`src/GTEND/8001705C.s`, `src/GTOS/8003C714.s`, `src/GTMENU/8002F788.s`, `src/GTMAIN/8007EE68.s`) runs a two-pass round-robin scan starting at `(last_voice + 1) % 24`:

1. **Free-voice pass (24 slots):** Probes each slot with `lock == 0 && active == 0`, writes `lock = 1`, re-checks `active == 0` (handling a race with VSync expiry), records `v->prio = prio`, updates `last_voice`, and returns the voice index.
2. **Voice-stealing pass (24 slots):** If all 24 voices are busy, scans again for stealable voices:
   - Requires `lock == 0`, `active == 1` (never steals `active == 2` reserved voices), and `v->prio >= req_prio` (**lower numeric `prio` = higher priority**). If a voice expired mid-scan (`active == 0`), claims it immediately.
   - **Retail tie-breaker fallthrough bug:** Lines 69–78 of `voice_alloc` (identical across all 12 audio-enabled executables) compare each eligible victim against the current best candidate by priority (`cand.prio != best_prio`), sustain state (`cand.keyon < best_keyon`, preferring released voices over keyed-on voices), and age (`cand.age > best_age`, preferring older voices). However, all three conditional branches target `.L_voice_alloc_steal_replace`, and the final fallthrough path has a `nop` instead of branching to `.L_voice_alloc_steal_unlock`—causing **every** eligible victim (`active == 1 && prio >= req_prio`) to unconditionally overwrite the current best victim. As a result, priority protection (`v->prio >= req_prio`) still holds strictly, but among stealable voices the allocator always steals the **last** eligible slot encountered in the 24-voice round-robin walk rather than the oldest or lowest-priority one.
   - Upon committing a steal, writes `-1` back through the victim's `handle` pointer (if non-null), clears `v->handle`, sets `lock = 1` + `stop = 1`, and returns the stolen voice index (or `-1` if no voice had `prio >= req_prio`).

## Per-Frame Batched SPU Flush (`sound_driver_tick.c`)

Installed on the VSync callback chain, `sound_driver_update_gtend` (`src/GTEND/sound_driver_tick.c`; `gtos_voice_update` in `src/GTOS/gtos_voice_update.c`) batches all 24 voices into minimal hardware register writes:

1. **Envelope & duration expiry:** For each voice with `lock != 2`, if `playing != 0 && trig == 0`, reads hardware `spu->v[i].envx`. If `envx == 0` or `elapsed > timer`, marks the voice stopped and resets `*v->handle = -1` (when `active == 1`).
2. **24-bit mask accumulation:** Builds `koff_mask` (`stop != 0`, or active `keyon` being retriggered by `trig != 0`), `dirty_mask` (`dirty != 0`), and `kon_mask` (`trig != 0`), while incrementing `age` and advancing `elapsed += spu->v[i].pitch` for timed voices (`timer != 0`).
3. **Ordered hardware register flush:**
   - Writes `koff_lo` / `koff_hi` if `koff_mask != 0`.
   - Walks only set bits of `dirty_mask`, flushing `pitch` (`d & 1`), `vol_l`/`vol_r` masked with `0x7FFF` (`d & 2`), and `adsr1`/`adsr2`/`ssa` (`d & 4`).
   - Writes `kon_lo` / `kon_hi` if `kon_mask != 0`.
   - If the reverb-dirty flag is set, rebuilds the 24-bit reverb enable mask from `v->rev` and writes `eon_lo` / `eon_hi`.
- **Reverb configuration (`spu_reverb_set_mode`, `src/GTEND/spu_reverb_set_mode.c`; `include/spu_reverb.h`):** Mutes `rvol_l`/`rvol_r`, clears bit 7 of SPU control (`0x1F801DAA`), loads the preset's reverb work-area base address (`k_*_spu_reverb_base_addr[m]`), copies all 32 hardware reverb registers (`dAPF1..vRIN`) to `0x1F801DC0`, re-enables reverb writes, and returns the reserved SPU RAM size `(0x10000 - base) << 3`. Modes `7` (Echo) and `8` (Delay) dynamically recompute delay tap offsets from variadic `delay` (and `feedback` for mode 7) arguments.

## Instrument Bank Relocation (`"INST"`) and Pitch/Pan Math

- **`InstBank` (`include/inst_bank.h`, `src/GTEND/inst_bank_relocate.c`, `src/GTOS/inst_bank_relocate.c`):** Identified by magic `0x54534E49` (`"INST"`). Stores 20-byte `Sample` descriptors (`spu_off = spu_addr >> 3`, `vol`, `base_note`, `adsr1`, `prio`, `pan`, `rev`, `[min_note, max_note]` keysplit range, asymmetric `bend_down`/`bend_up`, `adsr2_and_len`) and multi-layer `Prog` tables. `inst_bank_relocate(b, spu_addr)` patches main-RAM pointers by `delta = (u32)b - b->base` and shifts every sample's `spu_off` by `(spu_addr - b->spu_base) >> 3`.
- **SPU DMA upload (`spu_dma_upload`, `src/GTEND/spu_dma_upload.c`; `gtend_load_inst_bank`, `src/GTEND/inst_bank_load.c`):** Reads the bank entry from `SOUND.DAT`, copies the header/tables into permanent RAM, relocates both temporary and permanent copies, and DMAs `spu_data_size` bytes to `bank->spu_base` via `SpuWrite` + `SpuIsTransferCompleted(1)`.
- **Pitch & constant-power pan (`src/GTEND/sound_calc_pitch.c`, `sound_calc_pan_vol.c`):**
  - Notes carry 8 fractional bits per semitone (`3072` = 1 octave). `sound_calc_pitch(note, base)` folds `note - base` into `[0, 3071]` tracking `oct`, looks up a 384-entry (`32` steps/semitone) table `k_*_spu_pitch_table[diff >> 3]`, and bit-shifts by `oct`.
  - `sound_calc_pan_vol` computes stereo gain from a 128-entry pan curve (`L = tbl[127 - pan] * vol >> 14`, `R = tbl[pan] * vol >> 14`).

## Custom 16-Track `"SEQG"` Sequencer (`GTOS`, `GTMENU`, `GTMAIN`)

Menu and dealership background music (separate from CD-XA race tracks) runs on Polyphony's custom `"SEQG"` sequencer (`include/sequence_bank.h`, `include/sequencer.h`, `src/GTOS/sequence.h`, `src/GTOS/seq_note_on.c`–`seq_bank_relocate.c`):
- **Bank format (`SeqBank`, magic `0x47514553` `"SEQG"`):** Holds `SeqHdr` entries with `vol`, `tempo`, and `tracks[16]` pointers relocated by `seq_bank_relocate` (`src/GTOS/seq_bank_relocate.c`, `src/GTMENU/seq_bank_relocate.c`).
- **Timing & 25-slot polyphony (`seq_tick`, `src/GTOS/seq_tick.c`; `seq_init`, `src/GTOS/seq_init.c`):** Maintains a linked list of active `GtosSequence` instances, advancing each via `step = 480000000 / rate` (480 PPQN in microseconds) against `tempo`, with Bresenham linear volume faders (`GtosSeqFade`) per sequence and master, and **25** `SeqSlot` note-tracking slots (handling note gate-off, live pitch bend `(bend * range) >> 5`, and live volume/pan updates).
- **Compact track bytecode (`seq_play_tracks`, `src/GTOS/seq_play_tracks.c`):** Uses 7-bit variable-length delta times (`0x80` continuation bit) and opcodes:
  - `0x80..0xFF`: Note-on (`note = cmd & 0x7F`, `vel`, variable-length `dur`), triggering all matching `[min_note, max_note]` sample layers in `Prog` (`seq_note_on`, `src/GTOS/seq_note_on.c`)
  - `0x40..0x7F`: 14-bit signed pitch bend (`-8192..+8191`)
  - `0x20..0x3F`: Compact 5-bit loop start (`1..32` repeats; 4-level nested loop stack `loop_ptr[4]`/`loop_cnt[4]`)
  - `0x00`: End of track; `0x01`: 8-bit loop start (`255` = infinite); `0x02`: Loop end; `0x03`: Program change; `0x04`: Curved track volume (`k_gtos_seq_velocity_vol_table[*p++]`); `0x05`: Track pan; `0x06`: 24-bit tempo change.
- **Regional additions (`VERSION_US` / `VERSION_EU`):** North America and Europe add `seq_set_master_volume` (`src/GTOS/seq_set_master_volume.c`) and global SFX volume scaling `g_sfx_master_volume` in `sound_entry_play` (`src/GTEND/sound_entry_play.c`) and `sfx_play_entry` (`src/GTMAIN/sfx_play_entry.c`).

## SPU Audio RAM Map (512 KiB: `0x00000`–`0x7FFFF`)

| Address Span | Size | Occupant | Notes |
| --- | --- | --- | --- |
| `0x00000`–`0x0100F` | `4 KiB` | PlayStation SPU capture & dummy loop area | Reserved by hardware/SDK |
| `0x02000`–`0x0D3BF` | `0xB3C0` B (`45 KiB`) | `GtosSpuState` cross-executable handoff | Active across BIOS `Exec` transitions; overwritten by audio during play |
| `0x01010`–`0x2C7FF` | Dynamic | `"INST"` SFX & `"SEQG"` instrument sample banks | Relocated by `inst_bank_relocate` from `SOUND.DAT` |
| `0x2C800`–top | Dynamic | `GTMAIN` `"ENGN"` per-car engine banks (3 in 1P, 4 in 2P) | Uploaded on 16-byte boundaries (`eng_bank_load.c`) |
| `reverb_base`–`0x7FFFF` | `(0x10000 - base) << 3` | Hardware SPU reverb work area | Selected by `spu_reverb_set_mode` |

## Code Spans Across Programs

| Program | Japan | North America | Europe |
| --- | --- | --- | --- |
| `GTOS` | `0x8003ACA0`–`0x8003C8F4` | `0x8003BF7C`–`0x8003DC20` | `0x8003C144`–`0x8003DDE8` |
| `GTMENU` | `0x8002DCE8`–`0x8002F968` | `0x8002E7FC`–`0x800304CC` | `0x8002E814`–`0x800304E4` |
| `GTMAIN` | `0x8007CF48`–`0x8007F208` | `0x8007D708`–`0x8007F9C8` | `0x8007D61C`–`0x8007F80C` |
| `GTEND` | `0x8001673C`–`0x8001723C` | `0x80016840`–`0x80017340` | `0x8001683C`–`0x8001733C` |

## Relationship to `LIBSPU`, `LIBSND`, and CD-XA

- **SPU DMA & initialization:** Sample bank uploads (`SOUND.DAT`), reverb setup, and cross-executable `GtosSpuState` transfers at SPU RAM `0x2000` use Sony's `LIBSPU` (`src/lib/spu/` — Runtime Library `4.2` across all regions, with Japan's distinct `spu_id` stamp `0x19117350`/`0x314050c3` in `s_ini.c`).
- **`LIBSND`:** Omitted from `BOOT`, `GTOS`, `GTMENU`, and `GTMAIN`; `GTEND` alone carries a 16-byte `LIBSND:VM_VIB` stub (`src/lib/snd/vm/vm_vib.c`).
- **Race music streaming:** Race BGM (`MUSIC.DAT`) streams directly from CD-XA Form 2 sectors through the CD-ROM hardware mixer (`src/GTMAIN/race_sound_start.c`, `play_xa_track.c`) while SPU voices handle engines, turbo, tires, and impacts.
