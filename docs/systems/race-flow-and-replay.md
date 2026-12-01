# Race Flow, AI, Rubber-Banding, Timing, and Replay Compression

`GTMAIN.EXE` orchestrates all seven game modes (`include/game_mode.h`: Arcade `0`, Time Trial `1`, 2P Battle `2`, Championship `3`, License Test `4`, Special Event `5`, Hi-Fi `6`), sub-frame lap/split timing, AI driving and rubber-banding, post-race executable chain-loading, and deterministic run-length-encoded input replays.

## Session Dispatch and Post-Race Routing (`session.c`, `race_update.c`, `race_finish.c`, `arcade_race_result.c`, `race_prize_award.c`)

- **Entry & default exit (`run_session`, `src/GTMAIN/session.c`):** Reads the start-kind enum (`include/start_kind.h`) from `g_gtmain_session_settings[0]`:
  - `START_GTOS (1)` → `run_arcade_session()`, default `next_exe = "gtos.exe"`.
  - `START_GTMENU (2)` → `run_gt_mode_session()`, sets `next_exe = "gtmenu.exe"`.
  - `START_REPLAY (3)` (and `START_DEMO (4)` in US/EU, setting `demo_replay = 1`) → `run_replay_session()`, returns to `"gtos.exe"`.
- **Ending triggers (`"gtend.exe"`):**
  - **Arcade Mode (`arcade_race_result.c`):** Winning on Normal so that `all_arcade_tracks_cleared_normal()` transitions from `0` to nonzero switches `next_exe` to `"gtend.exe"`.
  - **GT Mode (`race_prize_award.c`):** Winning the fourth championship tier (`g_gtmain_active_series_or_license_class == 3`) in 1st place (`place == 0`) with the prerequisite cups won (`(state->best.word & 0xFFFFFF) == 0x10101`) sets `next_exe = "gtend.exe"`.
- **Per-frame race loop (`race_update`, `race_update.c`):** Polls pads (`update_player_pads`), runs pause or license overlay menus, updates audio, and while unpaused ticks `tick_start_countdown` → `race_finish_update` → `update_smoke_particles` → `update_race_cars` → `update_race_timers` → `camera_update` (plus second camera and `update_split_mode` in 2P Battle) → `race_hud_overlay_update`. Pausing calls `stop_all_pad_vibration()`.
- **Mode finish dispatch (`race_finish`, `race_finish.c`):** Routes completion to `arcade_finish`, `time_attack_finish`, `battle_finish`, `championship_finish` (each followed by `play_finish_track`), or `special_event_finish`.

## Sub-Frame Timing, NTSC vs PAL Clocks, and License Tests (`car_lap_timing.c`, `race_ctrl_check.c`, `race_ctrl.c`, `race_standings.c`, `race_clock_tick.c`)

- **Drift-free NTSC `1/3 ms` clock vs PAL `1 ms` clock (`race_clock_tick.c`, `race_ctrl_check.c`, `car_lap_timing.c`):**
  - **Japan & North America (NTSC):** `g_gtmain_race_clock_ticks` advances at **`3000 Hz` (`1/3 ms` units)**: `+50` per 60 Hz frame (`frame_rate_mode == 1`) or `+100` per 30 Hz frame (`frame_rate_mode == 0`), avoiding cumulative millisecond rounding drift at 60 fps. Recorded millisecond timestamps divide `(ticks + interp) / 3`, and the empty sentinel is `0x405F7DFD` (`3 × 99:59:59.999`).
  - **Europe (`VERSION_EU`, PAL):** Counts directly in **`1000 Hz` (`1 ms` units)**: `+20` per 50 Hz frame or `+40` per 25 Hz frame, with sentinel `0x157529FF` (`99:59:59.999`).
- **Sub-frame line-crossing interpolation (`car_update_lap_and_splits`, `car_lap_timing.c`):** Whenever a car crosses a speed-test distance checkpoint (`distance_checkpoints[5] = {50, 100, 200, 400, 1000}` m, `race_timing.c`), a course `gap_points[]` split, or the start/finish line, the crossing timestamp is linearly interpolated inside the frame by `((crossing_pos - prev_pos) * frame_ticks) / (cur_pos - prev_pos)`.
- **Anti-reverse lap guard & standings (`car_lap_timing.c`, `race_standings_update`, `race_standings.c`):** Crossing the start/finish line backwards sets `flags_3a |= 2`, suppressing split/lap credit and decrementing effective lap count in `race_standings_update` (insertion sort over `g_gtmain_cars_by_rank[6]`) until crossed forward again. Lap count saturates at `10,000`.
- **Four License Test modes (`RaceCtrl` at `g_gtmain_race_ctrl_state`, `race_ctrl.h`, `race_ctrl.c`, `race_ctrl_check.c`):**
  - Any license test aborts immediately (`race_ctrl_abort`) if **all 4 wheels leave the track** (`car_count_offtrack_wheels == 4`, code `4`) or a wall impact exceeds `0x400` (`car->f2a > 1024`, code `5`).
  - **Mode 1 (Accel & Braking):** Uses `car_corner_course_span`: rear-most corner must pass `target`, front-most corner must not pass `limit` (overshoot aborts with code `3`), speed must drop below `0x472` (`1138` = `1.0 km/h`) with `0` wheels off-track, and adds sub-frame stopping-time `bonus = (speed * frame_ticks) / 0x472`.
  - **Mode 2 (Single sector):** Finishes on sector `1`, recording best split time.
  - **Mode 3 (Full lap):** Finishes when `lap > target`, recording best lap time.
  - **Mode 4 (Oval / multi-lap):** Tracks `oval_track_distance` (lap length `0x7C0000`) and records cumulative time at `lap == target`.

## AI Driving, Overtaking, and Time-Warp Rubber-Banding (`course_line_follow.c`, `ai_drive_race.c`, `catchup_params_init.c`–`ai_update_catchup.c`, `car_update_time_step.c`, `game_mode_settings.c`)

- **Physics-based corner speed & braking (`course_line_check_braking`, `course_line_follow.c`):** For every circular-arc corner (`Seg40.f00 == 1`), AI computes target cornering speed from centripetal physics `sqrt(r * grip / (1 ± sin(bank)))`, incorporating measured road banking and live 4-wheel tire-wear grip, clamped between `20 km/h` (`22760`) and top speed. Braking triggers when `(wp_pos - cur_dist) >> 4 <= (v^2 - v_target^2) / (2 * a_decel)`.
- **Pure-pursuit yaw steering & recovery (`ai_drive_race`, `ai_drive_race.c`):**
  - Holds steering straight for `START_GRACE_TIME` at race start: **`6000` ticks** in Japan/US (`2.0 s` at `3000 Hz`), shortened to **`2000` ticks** in Europe (`2.0 s` at `1000 Hz` — identical real-world duration!).
  - Computes curvature yaw-rate demand `yaw_req = (cross(vel_dir, lookahead) * speed / dist^2) * 1304`, steers proportionally to `yaw_req - yaw_rate` plus slip-angle feedforward `car->f6cc`, and lifts throttle (up to `-50%` on RWD cars) when counter-steering or saturating `max_steer`.
  - Uses a 3-state spin/wall recovery FSM (`car->f6f4`: enters reverse recovery if heading error `>= 60°` (`683`), exits once aligned within `30°` (`341`) and moving `>= 5 km/h`).
  - Uses the 8-zone proximity radar and time-to-collision `threat` from `car_update_proximity` (`car_proximity.c`) to switch between racing lines (`course_line_toward_1` / `toward_2` / `rejoin`) when overtaking or yielding.
  - Enforces pit-lane AI speed targets of `122 km/h` (`0x21E54`) on pit approach, `102 km/h` (`0x1C56C`) in pit lane, and `20 km/h` (`22760`) in the pit box.
- **Time-warp rubber-banding (`car_update_time_step`, `car_update_time_step.c`; `ai_update_catchup`, `ai_update_catchup.c`; `battle_apply_catchup`, `battle_apply_catchup.c`; `catchup_params_init`, `catchup_params_init.c`):**
  - Each car's local physics timestep scales by `car->scale / 4096` (`car->dt = (car->scale * g_gtmain_phys_dt_fixed) / 4096`).
  - In single-player races (`step_race_physics`, `step_race_physics.c`), `ai_update_catchup` measures each AI car against the **adjacent car in the standings toward the player** (forming an elastic pack chain) and supports three modes (`g_gtmain_ai_rubberband_mode`): **Mode 0** warps `car->scale` directly (default up to `+10%` boost over `50–100 m` trailing, `-10%` slowdown over `10–50 m` leading); **Mode 1** scales AI target corner speed multiplicatively (`car->f6a8`); **Mode 2** adds a corner-speed offset (`±100 km/h` per `±1.0` scale).
  - In **2P Battle**, `battle_apply_catchup` warps the trailing player's `car->scale` using `set_catchup_boost_level` (`catchup_boost_level.c`): Weak = up to `+15%` over `20–100 m`; Strong = up to `+20%` over `10–20 m` (disabled in pit lane).
- **Western Arcade Mode `1.25×` global time-scale (`game_mode_settings.c`, `set_catchup_base_scale.c`, `car_reset.c`):**
  - On `#if defined(VERSION_US) || defined(VERSION_EU)`, `apply_game_mode_settings` checks `if (g_gtmain_session_settings[0] == 1)` (`START_GTOS`, Arcade Mode) and calls `set_catchup_base_scale(125)`, setting `g_gtmain_ai_handicap_global_scale = 5120` (`1.25` in `Q12`) instead of `4096` (`1.00`).
  - `car_reset`, `catchup_params_init`, and `battle_apply_catchup` all apply `g_gtmain_ai_handicap_global_scale`, meaning **every car in North American and European Arcade Mode runs its physics clock 25% faster than Japanese Arcade Mode and GT Simulation Mode**, yielding faster sense of speed and shorter lap times from identical car specs.

## Deterministic Replay Input Compression and Storage (`input_stream*.c`, `replay_edc.c`, `replay_blocks.c`, `replay_list_draw.c`)

Replays do not store car positions; `CarSlot.ctrl_type` (`CAR_CTRL_REPLAY = 5`, `CAR_CTRL_REPLAY_ONCE = 6`, `car_physics.h`) feeds recorded controller inputs back through the deterministic fixed-point physics loop.

- **Delta-masked RLE codec (`struct InputStream`, `input_stream.h`, `input_stream_record.c`, `input_stream_put_run.c`, `input_stream_play.c`, `input_stream_finish.c`):**
  - Each frame packs 4 bytes of controller state: `pad_flags` (analog mode bits), low 8 `buttons`, signed 8-bit `steer`, and `pedals` (4-bit `throttle` in low nibble `0..15`, 4-bit `brake` in high nibble `0..15`).
  - Identical consecutive frames increment `stream->repeat`. Whenever any of the 4 bytes changes, `input_stream_put_run` emits:
    1. **1-byte header:** bits `0..2` hold `repeat & 7`; bits `3..6` (`0x08`, `0x10`, `0x20`, `0x40`) flag which of `pad_flags`, `buttons`, `steer`, `pedals` changed; bit `7` (`0x80`) flags an extended repeat count (`repeat >= 8`).
    2. **0–4 payload bytes:** Only the fields flagged in bits `3..6`.
    3. **1–4 extended repeat bytes (if bit 7 set):** Big-endian prefix-coded `repeat >> 3`: `0xxxxxxx` (7-bit, `< 128`), `10xxxxxx xxxxxxxx` (14-bit, `< 16,384`), `110xxxxx ...` (21-bit, `< 2,097,152`), or `1110xxxx ...` (28-bit).
  - Recording stops automatically (`stream->ended = 1`) once `stream->offset >= 8184` bytes (`8 KiB` stream buffer minus an 8-byte margin).
- **Memory-card replay integrity and block sizing (`replay_edc.c`, `replay_blocks.c`, `replay_list_draw.c`):**
  - `replay_header_set_edc` / `replay_header_verify_edc` protect the `0x1780`-byte (`6,016` B) replay header with a 32-bit EDC checksum at offset `+0x1708` (zeroed during calculation).
  - `mc_select_replay_blocks` lets the user allocate `2..max_blocks` memory-card blocks, setting payload capacity to `(blocks << 6) - 47` 128-byte frames.
  - `mc_draw_replay_list` (`replay_list_draw.c`) renders the scrollable replay catalogue (with localized prompts and neGcon-specific button hints when `(raw_pad[1] & 0xF0) == 0x20`), shifting the usage bar `4 px` lower (`y + 190` vs `y + 186`) in Western releases.
