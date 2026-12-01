# Engine Sound Synthesis and Race Audio Mixing

On top of the 24-voice SGI IDO C 7.1 SPU driver ([sound-driver.md](sound-driver.md)), `GTMAIN` synthesizes multi-layered vehicle audio per race car: two independent RPM-band crossfading engine banks (intake/engine bay and exhaust), twin-turbo spool whine, surface-aware four-wheel tire screech, and collision impacts—all modulated in real time by camera perspective, inverse-distance attenuation, stereo panning, and physical 3D Doppler shift.

## Per-Car `"ENGN"` Banks and SPU RAM Layout (`car_banks.c`, `eng_bank_load.c`)

Each 386-byte car record stores two engine bank IDs at offset `+0x176` (`CarBankIds.bank0` and `bank1`, `src/GTMAIN/car_banks.c`):
- **Bank loading (`load_car_banks`, `src/GTMAIN/car_banks.c`):** Tracks currently resident bank IDs in `g_gtmain_car_engine_loaded_ids[4]` and reloads only when cars change. Entries are loaded from `SOUND.DAT` at archive index `id + 3`, relocated in place by `engine_bank_relocate` (`src/GTMAIN/engine_sound.c`, checking magic `0x4E474E45` `"ENGN"` and shifting its two sample-group tables plus SPU addresses), and uploaded sequentially to SPU RAM starting at **`0x2C800`** on 16-byte boundaries (`load_engine_audio_bank`, `src/GTMAIN/eng_bank_load.c`).
- **1P vs 2P allocation:**
  - In single-player modes, `load_car_banks` loads **3 banks**: Player 1's `bank0` (intake/engine bay), Player 1's `bank1` (exhaust), and a single **shared generic rival bank (`id = 54`, archive entry `57`)** used by every AI car (`init_car_engines`, `src/GTMAIN/car_engines.c`, stops `eng0` on AI cars and runs only `eng1` on `banks[2]` to conserve SPU voices and RAM).
  - In 2P Battle (`GAME_MODE_2P_BATTLE`), `load_car_banks` loads **4 banks**: Player 1's `bank0`/`bank1` and Player 2's `bank0`/`bank1`, initialized via `init_player1_engine` / `init_player2_engine` (`src/GTMAIN/car_engine.c`, enabling reverb on both pairs via `engine_reverb_on`, `src/GTMAIN/engine_reverb.c`).

## Two-Voice Equal-Power RPM Crossfader (`src/GTMAIN/engine_sound.c`)

Each `struct EngState_CF48` instance (two per car: `eng1` at `car + 0x848` and `eng2` at `car + 0x870`) holds a pointer to an array of `struct EngEntry_CF48` sample bands (`div`, `min`, `max`, `vol`, `mul`, `spu_addr`), current `rpm`, Doppler pitch multiplier `gain` (Q12, `0x1000` = 1.0), priority `prio`, stereo volume `(vol_l, vol_r)`, and two SPU channel slots `ch[0]` and `ch[1]`:

1. **RPM clamping & band selection (`engine_sound_update`):**
   - Japan and North America clamp `rpm` to at least `200`; Europe omits the floor.
   - Walks `s->eng[0..s->count-1]`:
     - **Inside a band (`rpm >= cur->min && rpm <= cur->max`):** Plays a single sample on `ch[0]` (`ch[0].idx = i`, `ch[1].idx = -1`).
     - **In the gap between bands (`rpm > prev->max && rpm < cur->min`):** Assigns the lower band to `ch[0]` (`i - 1`) and the upper band to `ch[1]` (`i`) so both play simultaneously across the transition.
2. **Click-free voice-continuity swap:** If either newly chosen band is already playing on the *other* channel slot (`ch[0].idx == ch[1].cur_idx || ch[1].idx == ch[0].cur_idx`), swaps `ch[0].idx` and `ch[1].idx` so the live SPU voice continues uninterrupted with updated pitch/volume instead of suffering a key-off/key-on click.
3. **Pitch & equal-power sine crossfade (`engine_sound_set_pitch`, `engine_sound_set_volume`):**
   - Pitch: `x = ((e->mul * rpm) / e->div) * s->gain >> 12` (clamped `>= 1`).
   - Volume: Inside a band gap, computes linear Q14 blend position `ratio` between `other->max` and `e->min` (or `other->min` and `e->max`), then shapes it through the quarter-wave sine table **`gt_sin_tbl[((ratio << 10) >> 14) & 0xFFF] * 0x3FFF >> 12`** for a constant-power (`sin² + cos² = 1`) crossfade before scaling by `e->vol` and stereo `(s->vol_l, s->vol_r)`.
4. **SPU dispatch:** Live matching bands update pitch (`voice_set_pitch`) and volume (`voice_set_volume`) in place. Band switches key off and detach the old voice (`voice_key_off` + `voice_release`), set `ssa = spu_addr >> 3`, `rev = 1`, `length = 0`, and key on via `voice_play` with fixed ADSR **`0x0003000F`** (Japan/USA) or **`0x0007000F`** (Europe).

### Regional Crossfader Differences (`VERSION_EU` vs Japan/USA)

| Behaviour | Japan & North America | Europe (`VERSION_EU`) |
| --- | --- | --- |
| Minimum RPM clamp | `if (rpm < 200) rpm = 200` | None |
| Pitch helper signature & slew clamp | `engine_sound_set_pitch(s, i, rpm, limit)` — clamps live pitch change to `[cur / 2, cur * 2]` per frame | 3 arguments `(s, i, rpm)` — slew clamp removed |
| Volume helper signature & slew clamp | `engine_sound_set_volume(s, i, rpm, limit)` — clamps live stereo delta to `±4096` per frame | 3 arguments `(s, i, rpm)` — slew clamp removed |
| Fixed voice ADSR word | `0x0003000F` | `0x0007000F` |

## Five-Layer Per-Car Race Audio Mixer (`src/GTMAIN/car_audio_update.c`)

Every tick, `update_all_car_audio` (`src/GTMAIN/all_car_audio_update.c`) walks the camera-distance-sorted car list `g_gtmain_car_render_sort_head` (built by `sort_car_by_camera_distance`, `src/GTMAIN/car_camera_sort.c`) and calls `update_car_audio(0x1F800000, car, idx, prio)` with **`prio` starting at `8` and incrementing by `+5` per car** (`8, 13, 18, 23, ...`), guaranteeing closer cars always outrank distant cars in the 24-voice pool:

### Distance Attenuation, 3D Doppler Shift, and Stereo Panning

- **Inverse-distance volume (`sort_car_by_camera_distance`, `src/GTMAIN/car_camera_sort.c`):** Computes `scale = num / ((dist >> 16) + 1)` clamped to `0x4000`, using `num = 0x80000` for player cars and all cars during replays, vs `num = 0x18000` (silenced to `0` below `0x400`) for AI cars during live racing.
- **Physical Doppler equation (`update_car_audio` lines 102–145):** For AI cars and replay cameras (`!is_player || replay == 1`), projects car velocity `v_car` and camera velocity `v_cam` onto the normalized camera-to-car vector and computes:
  ```c
  pitch = ((c_sound + v_cam) << 12) / (c_sound + v_car);
  ```
  The speed-of-sound constant `c_sound` adapts to both video standard and Hi-Fi frame rate so pitch shift remains physically consistent across 25/30/50/60 Hz ticks:
  - **Japan / North America (NTSC):** `0x5AAA` (`23,210`) at 30 fps; doubled to `0xB554` (`46,420`) in 60 fps Hi-Fi mode (`frame_rate_mode == 2`).
  - **Europe (PAL, `VERSION_EU`):** `0x6CCC` (`27,852`, exact `6/5` scaling) at 25 fps; doubled to `0xD998` (`55,704`) in 50 fps Hi-Fi mode.
- **Near-field stereo pan softening (`update_car_audio` lines 147–162):** Rotates the camera-to-car vector into camera space, normalizes its horizontal `(x, z)` projection, scales `dx` linearly by `(dist >> 3) / 4096` whenever `dist <= 0x7FFF` (avoiding jarring hard-L/hard-R snaps as cars pass close to the camera), and maps `(dx >> 5) + 64` to `[0, 127]`.

### Camera-Mode Mix Matrix and Auxiliary Vehicle Sounds

`car->view_mode` rebalances the three primary mix buses (`vol1` = `eng1` intake/engine bay, `vol2` = `eng2` exhaust, `vol3` = turbo whine):

| `view_mode` | Perspective | `eng1` (intake) | `eng2` (exhaust) | `vol3` (turbo) |
| --- | --- | ---: | ---: | ---: |
| `0` | External / replay / rival | `1228 / 4096` (~30%) | `2457 / 4096` (~60%) | `737 / 4096` (~18%) |
| `1` | Chase camera | `1720 / 4096` (~42%) | `2211 / 4096` (~54%) | `1720 / 4096` (~42%) |
| `2` | Bumper / hood camera | `2457 / 4096` (~60%) | `1228 / 4096` (~30%) | `2457 / 4096` (~60%) |

From these buses, `update_car_audio` drives up to five sound layers per car (`g_gtmain_sfx_entry_table` holds the 20-byte `SoundEntry` SFX table):
1. **Intake / engine bay (`eng1`, `prio + 1`, player cars only):** Driven by `car->f4e` (`CarPhys.f26` RPM) and `vol1`.
2. **Exhaust (`eng2`, `prio`, all cars):** Driven by `car->f4e` RPM and `vol2`.
3. **Twin-turbo spool whine (`car_voice_update`, `src/GTMAIN/car_voice_update.c`, SFX ID `24`, `prio + 2`, player cars only):** Driven by `car->f58` (`CarPhys.f30 = max(spool[0], spool[1])` from `car_engine_torque`, `src/GTMAIN/car_engine_torque.c`). Pitch scales as `((spool << 12) / 6144) * doppler >> 12`, and volume ramps linearly with `t_pitch` below unity (`0x1000`).
4. **Surface-aware tire screech (`car_voice_update`, SFX ID `21`, `prio + 4`, players and replays):** Driven by `car->f8ae = (wheel[0..3].f02) * 32` (`update_car_render_pose`, `src/GTMAIN/car_render_pose.c`), where `WheelPhys.f02` (`src/GTMAIN/car_update_telemetry.c`) thresholds paved-surface lateral/longitudinal slip at `>= 96` and explicitly zeroes screech on dirt/grass/gravel surfaces (`surface 2..5`). Scaled by `(car->f8ae * ((vol * 3072) >> 12)) / 0x4000`.
5. **Collision impact (`play_sfx_pan` / `play_sfx_pan_west`, SFX ID `13`, `prio + 3`, live racing only):** Fires on the exact tick a car-to-car or wall impact sets `phys.timer_22 == frame_rate` (`src/GTMAIN/car_collisions.c`), with volume scaled by `min(phys.f2a << 3, 0x1000)`.

### Regional Master Volume Change

In Japan, `g_gtmain_sfx_volume_setting` acts as a boolean SFX mute flag (`0` = enabled, nonzero = muted) in `car_voice_update` and `play_sfx_pan`. In North America and Europe, `g_gtmain_sfx_volume_setting` was repurposed into an 8-bit volume level (`0` = muted, `1..255` scaled by `(g_gtmain_sfx_volume_setting + 1) / 256` in `car_voice_update`), paired with master car/SFX gain `g_sfx_master_volume` in `update_car_audio` and `sfx_play_entry` (`src/GTMAIN/sfx_play_entry.c`).
