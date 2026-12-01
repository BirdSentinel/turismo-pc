# Input and Controller

Gran Turismo supports standard PlayStation digital pads, Sony's single-motor Dual Analog (SCPH-1180) and dual-motor DualShock (SCPH-1200) controllers, the Namco neGcon analog twist controller, and PlayStation Multitaps (up to 8 logical ports) through `LIBPAD` direct-mode polling (`PadInitDirect` / `PadStartCom`).

## Regional `LIBPAD` Split

Controller support is one of the sharpest binary splits between the Japanese and Western builds:

| Build | `LIBPAD` Source | Details |
| --- | --- | --- |
| **Japan (`SCPS-10045`, all 5 EXEs)** | Unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/padmain.c`) | Stamp `0x1a0c7350` / `0x1041ac0a`; `9,264` B `.text`, `32` B `.rdata`, `112` B `.data`, `688` B `.bss`, `48` B common. All 2,316 instructions are identical (relocations masked) across `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. Exports `PadInitDirect`, `PadChkVsync`, `PadStartCom`, `PadStopCom`, `PadChkMtap`, `PadGetState`, `PadInfoMode`, `PadInfoAct`, `PadInfoComb`, `PadSetActAlign`, `PadSetMainMode`, and `PadSetAct`. |
| **North America & Europe (all 10 EXEs)** | Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`) | Split into 7 C modules in `src/lib/libpad/` (`padportd.c`, `padentry.c`, `padmain.c`, `padseqd.c`, `padcmd.c`, `waitrc2.c`, `padif.c`). Linked at the head of every executable's Sony library block. |

In `src/lib/libpad/padcmd.c`, the Western `4.2-patches` command state machine implements controller capability interrogation (`0x45` query mode, `0x4C` mode list, `0x46` actuator descriptor, `0x47`/`0x4B` actuator combinations), analog/digital mode switching (`0x44` via `_padSetMainMode`), and 6-byte actuator alignment mapping (`0x4D` via `_padSetActAlign`).

## 8-Port Multitap-Aware Direct Polling

Every executable initializes `LIBPAD` with two 64-byte receive buffers (128 bytes total) via `PadInitDirect(buf, buf + 64)` and starts background VSync communication with `PadStartCom()` (`src/BOOT/pad_init.c`, `src/GTOS/pad_sys_init.c`, `src/GTMENU/pad_hw_init.c`, `src/GTMAIN/pad_init_direct.c`, `src/GTEND/pad_init.c`):

- **Atomic 8-Port Snapshot (`pad_poll_all`, `src/GTMENU/pad_poll_all.c`):** Copies all 128 bytes from the live `LIBPAD` DMA buffer into a working buffer (`g_gtmenu_pad_latched_buf`), scans all **8 logical controller slots** (`0..3` on Port 1, `4..7` on Port 2) via `pad_scan_ports`, computes the connection-change bitmask `diff = mask ^ cur`, stores each connected slot's device byte in `types[8]`, and tallies connected device families across `counts[16]`.
- **Multitap Packet Unpacking (`pad_get_raw_buf`, `src/GTMENU/pad_get_raw_buf.c`):** Selects Port 1 (`+0`) or Port 2 (`+64`) via `(idx >> 2) << 6`. If the port header's high nibble equals `0x80` (PlayStation Multitap), it advances into sub-slot `((idx & 3) << 3) + 2` (8 bytes per sub-port after the 2-byte Multitap header). Consequently, Player 1 maps to logical port `0` (`0x00`) and Player 2 maps to logical port `4` (`0x10`).

## Default Bindings (`src/BOOT/pad_bindings.c`)

On first boot, `init_pad_bindings` (`src/BOOT/pad_bindings.c`) populates each player's 41-byte binding record inside `GtosSpuState` (guarded by `bindings[0] == 0`, then stamped `1`) with three controller-family presets:

- **Digital (`default_digital_bindings`, 9 bytes at `+1`):** `{ 10, 11, 7, 14, 15, 12, 9, 8, 13 }`
- **Namco neGcon (`k_boot_default_negcon_bindings`, 16 bytes at `+10`):** `{ 10, 11, 16, 17, 18, 12, 4, 6, 13, -128, 8, 64, 16, -64, 16, -64 }` (button assignments plus analog deadzone/range calibration parameters for twist steering and the I / II / L analog buttons)
- **Dual Analog / DualShock (`k_boot_default_analog_bindings`, 15 bytes at `+26`):** `{ 10, 11, 18, 14, 15, 12, 9, 8, 13, 0, -1, 0, -1, 14, 15 }`

## Packet Decoding, neGcon Synthesis, and Race Controls

### Raw Packet Decoding (`pad_decode_packet`, `src/BOOT/pad_decode_packet.c`)

1. **Disconnect check:** If `arg1 == 0 || arg1[0] != 0`, clears button state (`pad_buttons_clear`) and forces `btn = 0`.
2. **Digital buttons:** Inverts the active-low 16-bit halfword at `arg1[2..3]` (`raw = ~*(unsigned short *)(arg1 + 2)`).
3. **Western unsupported-peripheral filter (`#if defined(VERSION_US) || defined(VERSION_EU)`):** Inspects `arg1[1] & 0xF0` and rejects types `0x10` (PlayStation Mouse), `0x30`, and `0x60` (light gun / unsupported devices) as disconnected. Japan does not filter those three device nibbles.
4. **neGcon (`0x20`) menu-button synthesis (all 3 regions):** Compares analog bytes `arg1[5]` (I button), `arg1[6]` (II button), and `arg1[7]` (L shoulder) against threshold `0x68` (`104`), ORing bits `0x4000` (Cross), `0x8000` (Square), and `0x0400` (L1) into the digital mask so menus work without extra code paths.

### Race Control Decoding and Japan's Analog-Brake Bug (`src/GTMAIN/car_controls_decode.c`)

In `GTMAIN`, `PlayerPad` (`include/player_pad.h`) holds mapped `buttons`, `analog` capability flags (bit `0` = analog steer, bit `1` = analog throttle, bit `2` = analog brake, bit `3` = neGcon `0x20`), `steer`, `throttle`, and `brake`:

- `decode_car_controls` (`src/GTMAIN/car_controls_decode.c`) records or replays frames through `struct InputStream` (`src/GTMAIN/input_stream.h`), converts analog pedals from a 4-bit quantized value (`0..15`) into 4.12 fixed point via lookup table `k_gtmain_replay_throttle_lut[16]` (`0x0000, 0x0111, 0x0222, ..., 0x1000`), and scales analog steering by `-(pad->steer << 6)`.
- **Regional bug fix (`#if defined(VERSION_US) || defined(VERSION_EU)`):** In **Japan**, `decode_car_controls` mistakenly tested `(flags & 2) == 0` (the analog-throttle bit) for **both** throttle and brake, making independent digital/analog throttle-and-brake mappings impossible. **North America and Europe** corrected the brake branch to test `(flags & 4) == 0`.

## DualShock and Dual Analog Vibration Actuators (`src/GTMAIN/player_pad_update_actuators.c`, `car_vibration.c`)

Actuator polling runs through a shared 8-slot `PadMgr` (`player_pad_update_actuators` in `src/GTMAIN/player_pad_update_actuators.c`, `pad_poll_actuator` in `src/GTEND/pad_poll_actuator.c`, plus equivalent units in `GTOS` and `GTMENU`):

- **Controller State & Actuator Discovery:** Reads `PadGetState(port)`:
  - `0` (`PadStateDiscon`): disconnected (`act_cnt = 0`).
  - `2` (`PadStateFindCTP1`, original single-motor Dual Analog SCPH-1180): sets `act_cnt = 1`.
  - `6` (`PadStateStable`, DualShock SCPH-1200): queries `PadInfoAct(port, -1, 0)` (returning `2` motors).
- **Single-Motor Downmix vs DualShock Alignment:** When `slot->dirty != 0`:
  - On single-motor controllers (`act_cnt == 1`), the two-channel rumble request `(v0, v1)` is downmixed into Sony's SCPH-1180 two-byte packet `[0x40, on_off]`, turning the motor on if small-motor `v0 != 0` or large-motor `v1 >= 97`.
  - On DualShock (`act_cnt == 2`), `[v0, v1]` (small right motor binary on/off, large left motor `0..255` intensity) is registered with `PadSetAct(port, slot->buf, 2)`. While in `PadStateStable` (`6`), it calls `PadSetActAlign(port, k_gtmain_dualshock_act_align_0)` with the 6-byte alignment map `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`src/GTMAIN/mc_driver.c`) until accepted.
- **Per-Car Rumble Feed (`update_car_vibration`, `src/GTMAIN/car_vibration.c`):** During active racing (`replay_mode != 1` and vibration enabled), routes car physics rumble bytes (`+0x71F` small motor, `+0x71E` large motor) to port `0` (Player 1) or port `4` (Player 2), muting both when paused (`g_gtmain_finish_phase != 0`) or via `stop_all_pad_vibration()` (`src/GTMAIN/pad_vibration_stop.c`).

## Auto-Repeat Timers (`KeyRepeat`)

Each `PadState` (`include/player_pad.h`) tracks 16 independent per-button `KeyRepeat` timers (`delay`, `repeat`, `count`), initialized from a packed 4-byte timing word:

- **`BOOT`, `GTOS`, `GTMENU`, `GTEND`:** Default `0x00000A1E` — **`30`-frame initial delay, `10`-frame repeat interval** (`src/GTOS/title_screen_run.c`, `src/GTEND/player_pad_reset.c`).
- **`GTMAIN` (`init_player_pads`, `src/GTMAIN/player_pads.c`):** Explicitly halves `g_gtmain_pad_repeat_timing` from `0x00000A1E` to **`15`-frame initial delay, `5`-frame repeat interval** so in-race menus step at the same wall-clock cadence during 30 Hz race updates.

## Shutdown Before `Exec`

Before any executable chain-loads the next program (`src/BOOT/main.c`, `src/GTOS/exec_program.c`, `src/GTEND/exec_gtos.c`), it calls `PadStopCom()` before `StopCallback()` so `LIBPAD`'s serial interrupt handler cannot fire while `0x80010000` is being overwritten.
