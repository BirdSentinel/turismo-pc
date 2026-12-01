# Drivetrain, Engine, Turbo, Gears, and Wheels

Gran Turismo models engine torque curves, sequential twin-turbocharger spool lag, rev-limiter fuel cut, five drivetrain topologies (including viscous and active rear-biased AWD), proportional ABS/TCS controllers, clutch rev-matching, and physical tire geometry entirely in `Q12`/`Q16` fixed-point arithmetic (`include/gt_phys_math.h`), staging per-tick drivetrain outputs for all six cars in Scratchpad RAM (`0x1F800000`).

## Engine Torque Curves, Sequential Twin-Turbo, and Dyno Math (`src/GTMAIN/engine_init_turbo_curve.c`, `engine_torque_curve.c`, `engine_calc_turbo_boost.c`, `car_engine_torque.c`)

- **Torque curve & engine braking (`engine_build_torque_curve`, `engine_torque_curve.c`):** Converts up to 16 `(rpm, torque)` points from `CarSpec` into an `EngineCurve` (`xs[i] = ((rpm * 100) << 12) / 60`, in `Q12` rev/s) and derives linear RPM-proportional pumping/friction drag `eng->unk90` (`car->f694 = FMUL(unk90, rpm_rps)`).
- **Parabolic dual-turbo boost curves (`engine_init_turbo_curve`, `engine_init_turbo_curve.c`; `engine_calc_turbo_boost`, `engine_calc_turbo_boost.c`):** Up to two independent turbo stages are modeled as downward-opening parabolas centered at `center[i] = rpm_peak * 100` (vanishing at `0` and `2 * center[i]`):
  ```c
  boost = 4096 + sum_i( height[i] - (((spool[i] - center[i])^2 / 4096) * scale[i]) >> 12 );
  ```
- **Per-tick twin-turbo spool lag, blow-off valve, and rev limiter (`car_engine_torque`, `car_engine_torque.c`):**
  - Each active turbo shaft (`car->spool[0]`, `car->spool[1]`) integrates first-order spool lag toward `target = FMUL32(car->boost_ratio, car->rpm)` at its own rate `spec->f110[i]` over `dt`, clamped so spool never overshoots `car->rpm`.
  - Effective boost-weighted throttle is `mult = FMUL32(car->accel, engine_calc_boost_clamped(eng, spool[0], spool[1]))`, normalized against full-spool boost at `car->rpm`.
  - **Blow-off valve audio trigger (`car->f32`):** Dropping throttle below `50%` (`< 2048`) latches `car->f32 = max(boost_out, 1)` for one frame to trigger the blow-off sound, then holds `-1` until throttle rises back above `75%` (`> 3072`).
  - **Rev limiter (`car->rev_cut`):** Cuts fuel at `rpm >= spec->rpm_limit` with **`500 RPM` hysteresis** (re-enabling only when `rpm < spec->rpm_limit - 500`). While cut, returns pure engine braking `-car->f694`; otherwise returns `FMUL(throttle, peak_torque + engine_braking) - engine_braking`.
- **Regional dealership/garage dyno unit conversion (`engine_sample_dyno`, `engine_torque_curve.c`):** Sweeps `100 RPM` steps up to `max_rpm`:
  - **Japan:** metric `PS` (`(torque_kgfm * rpm) / 2864`) and `kgf·m` (`r * 10 / 39`).
  - **Europe (`VERSION_EU`):** converts `PS` → mechanical `BHP` via `* 1000 / 1014`, keeping metric torque.
  - **North America (`VERSION_US`):** converts `PS` → `BHP` (`* 1000 / 1014`) **and** `kgf·m` → `lb·ft` (`* 72329 / 10000`).

## Tire Radius, Gear Ratios, and Inertia (`src/GTMAIN/car_build_transmission.c`)

Before a race starts, `car_build_transmission` (`src/GTMAIN/car_build_transmission.c`) builds each car's runtime `Transmission`:

- **Five internal `drive_type` modes:** Maps `car->drivetrain` and `car->awd_type` to `0` (FR/MR RWD), `1` (FF FWD), `2` (front-biased 4WD with viscous center differential), `3` (fixed-split rear-biased 4WD), and `4` (active rear-biased AWD, e.g. ATTESA E-TS), converting `front_torque_split` into `Q12` (`(split << 12) / 100`).
- **Total gear ratios (`Q12`):** `((long long)gear_ratios[i] * ((long long)final_drive << 12)) / 1000000`, plus `speed_factor[i] = (total_ratio[i] << 12) / ((tire_radius * 25736) / 4096)` (where `25736 / 4096 = 2π = 6.2832`).
- **Physical tire radius from sidewall markings:**
  ```c
  tire_width_m = ((tire_width * 10 + 5) * 4096) / 1000;
  rim_radius   = (rim_inch * 127 * 8192) / 20000;          /* inches * 25.4 mm / 2 in Q12 */
  tire_radius  = rim_radius + (tire_width_m * (tire_aspect * 5)) / 100;
  inv_radius   = 0x1000000 / tire_radius;
  ```
- **Drivetrain rotational inertia & AT shift points:** Clamps raw wheel inertia (`raw - 12`, minimum `1`), computes per-gear reflected inverse inertia `inv_inertia[i]`, and derives `gear_shift_up` / `gear_shift_down` RPM thresholds against `eng->min_rpm` and `eng->max_rpm`.

## Per-Tick Torque Split, Clutch, and Braking (`src/GTMAIN/car_drivetrain.c`, `car_wheel_spin.c`)

Each physics tick, `car_calc_drivetrain(car, idx)` (`src/GTMAIN/car_drivetrain.c`) writes front/rear drive and brake torques into Scratchpad RAM (`0x1F800000`) and updates per-axle drive masks (`flag_f`, `flag_r`: bit `3` = primary driven axle with reflected engine inertia, bit `2` = secondary driven axle, bit `1` = braking active, bit `0` = axle airborne):

1. **Four-state clutch (`car->clutch`):**
   - `0` = disengaged/neutral; `1` = locked; `2` = standing-start slipping launch clutch (`clutch_t2`); `3` = rev-matching shift clutch (`clutch_t3`), which overrides throttle to `0` (`rpm_copy > gear_rpm`) or `4096` (`rpm_copy <= gear_rpm`) to synchronize engine and gearbox speed.
   - **Regional fix (`#if defined(VERSION_US) || defined(VERSION_EU)`):** In Japan, engaging from neutral (`clutch == 0`) always selects `clutch = 2`. In North America and Europe, speeds outside `[-11380, +11380]` (`±10 km/h`) select `clutch = 3` (rev-matched engagement) instead.
2. **Braking & handbrake torque:** Scales `f016 * spec->brake_f`, `f018 * spec->brake_r`, and `handbrake * spec->handbrake_r` (rear axle only) by `>> 12`.
3. **AWD torque distribution:**
   - **Viscous center differential (`drive_type == 2`):** `vcd_torque = FMUL12(FMUL12(k, speed_f) - speed_r, vcd_ratio)` transfers torque from front to rear based on axle speed difference.
   - **Fixed-split 4WD (`drive_type == 3`):** `front = FMUL12(torque, vcd_ratio)`, `rear = torque - front`.
   - **Active rear-biased AWD (`drive_type == 4`, ATTESA-style):** Runs 100% RWD until rear wheels spin faster than front (`speed_r - speed_f > 0`). Transfer then ramps linearly with rear speed (saturating at `45520` = `40 km/h`) up to a **50% (`2048`) front cap** and sets `flag_f = 4`. *(Code note: `car_drivetrain.c` computes `lat = |car->f788|` and branches on `if (lat > 0)`, but both branches execute the identical torque-split formula.)*
4. **Longitudinal slip & axle integration (`car_calc_longitudinal_forces`, `car_drivetrain.c`; `car_integrate_axle_speed`, `car_wheel_spin.c`):** Computes signed longitudinal slip ratio per axle (tapered linearly to zero below `22760` = `20 km/h` and deadbanded within `±568` ≈ `±0.5 km/h`), looks up front/rear longitudinal friction curves, and integrates axle speeds across two half-steps (`dt >> 1` and `dt - (dt >> 1)`). Braking deceleration clamps axle speed cleanly at `0` without reversing direction.

## Hidden Built-In ABS and TCS (`src/GTMAIN/car_apply_abs.c`, `car_apply_tcs.c`, `car_update_player_controls.c`)

Although Gran Turismo 1 exposes no ABS/TCS menu toggles, `car_update_player_controls` (`car_update_player_controls.c`) and `ai_drive_race` (`ai_drive_race.c`) run proportional traction and anti-lock controllers under the hood (enabled by default in `race_setup_defaults`, `gtmain_race_setup.c`):

- **Proportional ABS (`car_apply_abs`, `car_apply_abs.c`):** Modulates `brake_f` and `brake_r` independently from the worst grounded-wheel slip on each axle against `spec->f256`/`f296` with baseline `0xCCC` (`0.80`) and slope `spec->f4d0`/`f4d4`. Installing a Brake Balance Controller changes the slope from default `70` (`7.0`) to `160 - setting` (`car_physics_init.c`), so higher brake-controller values reduce ABS pullback and allow harder braking.
- **2WD-Only TCS (`car_apply_tcs`, `car_apply_tcs.c`):** Returns immediately for all 4WD drivetrains (`drive_type == 2, 3, 4`) and whenever the clutch is unlocked or RPM is below half of `f5be`. On 2WD cars, throttles back proportionally to excess wheel slip (`g_gtmain_tcs_base_scale_q12 = 1.0`, slope `g_gtmain_tcs_slip_gain_q12 = 0.5`). Notably, `car_update_player_controls` (`car_update_player_controls.c`) **unconditionally forces TCS on in Reverse (`gear == 0`)** regardless of the TCS flag.

## Gearbox, Automatic Shifting, and Regional Fixes (`src/GTMAIN/car_update_gearbox.c`, `car_select_gear.c`)

`car_update_gearbox` (`car_update_gearbox.c`) updates `car->engine_rpm` (free-revving in neutral, locking to driven-axle speed when `clutch == 1`, or snapping `clutch = 1` the tick `engine_rpm` crosses `gear_rpm`) and calls `car_select_gear` (`car_select_gear.c`):

- **AT wheelspin upshift lock (`auto_shift`, `car_select_gear.c`):** Even above `up_rpm`, automatic mode refuses to upshift unless at least one grounded driven wheel exceeds its traction threshold (`front_thresh` / `rear_thresh`), preventing premature shifts during wheelspin—except for an emergency over-rev upshift when chassis speed exceeds `(rpm_limit + 1000) / gear_ratio`.
- **Two regional gearbox fixes:**
  - **US & EU neutral free-rev precision (`car_update_gearbox.c`):** Reorders neutral RPM integration from `FMUL(FMUL32_16(torque, dt), f490)` (JP) to `FMUL_16(FMUL(torque, f490), dt)` (US/EU), avoiding premature truncation of small torques.
  - **EU-only double-shift guard (`car_update_gearbox.c`, `car_select_gear.c`):** Europe adds a third `hold_shift` parameter to `car_select_gear` (`hold_shift = 1` on the frame clutch lock-up completes), blocking back-to-back automatic shifts at 50 Hz PAL.

## Velocity Projection, Speedometer, and Feedback (`src/GTMAIN/car_update_telemetry.c`)

- `car_update_local_velocities` projects 3D `vel` onto `axis_x` (`fwd_speed`) and `axis_y` (`lat_speed`), locks undriven axles (`flag[a] == 0`) to `fwd_speed`, advances visual wheel spin by `FMUL(FMUL(dt * axle_speed >> 16, inv_rad), 652)` (`652 / 4096 ≈ 1 / 2π` turns), and computes the HUD speedometer:
  - **Japan & Europe:** `FMUL(|fwd_speed|, 14745) >> 12` (`14745 / 4096 = 3.600` → **km/h**).
  - **North America (`VERSION_US`):** `FMUL(|fwd_speed|, 9164) >> 12` (`9164 / 4096 = 2.237` → **mph**).
- `car_update_feedback` drives DualShock vibration (`car->f6f6` continuous rumble `0..255` from slip, dampers, surface-1 curb hits—with a US/EU `abs(v)` fix when reversing over curbs—and collisions; `car->f6f7` heavy collision pulse for `1/5 s`) and accumulates **car dirtiness (`car->f7b0`)** from off-track slip and speed for GT Mode's Car Wash.

*Boundary:* Menu dyno graph rendering (`src/GTMAIN/dyno_chart_draw.c`) is separate from the per-tick drivetrain solver.
