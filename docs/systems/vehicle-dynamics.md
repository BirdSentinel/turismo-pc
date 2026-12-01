# Vehicle Dynamics, Suspension, Tires, and Collision

Gran Turismo's physics engine uses no floating-point arithmetic. Every vehicle in a race (up to 6 `CarSlot` records, `3,380` bytes each, embedding a `CarPhys` body in `src/GTMAIN/car_physics.h`) is stepped in 32-bit and 64-bit fixed-point integer math (`include/gt_phys_math.h`) using the PlayStation's 1 KiB Scratchpad RAM (`0x1F800000`) as a per-pass workspace across all active cars.

## Fixed-Point Units and Math (`include/gt_phys_math.h`)

The entire simulation shares a consistent SI fixed-point unit system:

| Quantity | Scale | Verified Examples in Source |
| --- | --- | --- |
| Length / world position | `Q12` meters (`4096 = 1.0 m`) | Pit jack height `1228` (`0.30 m`, `pit_jack_lift_height.c`); wall-clearance offsets |
| Course longitudinal distance | `Q16` meters (`65536 = 1.0 m`) | `pos << 4`; checkpoints `50, 100, 200, 400, 1000` shifted `<< 16` (`car_lap_timing.c`) |
| Velocity | `Q12` m/s (`4096 = 1.0 m/s`) | `1138 = 1 km/h`, `2276 = 2 km/h`, `5690 = 5 km/h`, `11380 = 10 km/h`, `45520 = 40 km/h`, `113800` (`0x1BC88`) `= 100 km/h` |
| Time step (`dt`) | `Q16` seconds (`65536 = 1.0 s`) | `car_update_time_step` (`car_update_time_step.c`); `inv_dt` in `Q12` Hz |
| Angles | `4096 = 360°` (`yaw & 0xFFF`) | `512 = 45°`, `1024 = 90°`, `2048 = 180°`; `gt_sin_tbl` / `gt_cos_tbl` in `Q12` |
| Gravity | `Q12` m/s² | `40141` (`40141 / 4096 = 9.80005 m/s²`, `update_car_suspensions.c`, `car_physics_init.c`) |

`include/gt_phys_math.h` defines truncating signed fixed-point multiplies (`FMUL`, `FMUL_16`, `FMUL32`, `FMUL32_16`) that add `+4095` (or `+65535`) to negative products before shifting right, matching GCC 2.7.2's signed division-by-power-of-two expansion.

## Per-Frame Physics Pipeline (`src/GTMAIN/step_race_physics.c`, `update_car_physics.c`, `step_car_dynamics.c`)

Each tick, `step_race_physics` (`src/GTMAIN/step_race_physics.c`) runs a strict multi-pass pipeline in structure-of-arrays order (looping over all `count` cars per stage to keep Scratchpad RAM hot and avoid instruction-cache thrashing):

1. **`update_car_physics` (`src/GTMAIN/update_car_physics.c`):**
   - Updates per-car timers and per-car time step (`car_update_time_step`, `car_update_time_step.c`), where each car's `dt` and `inv_dt` scale individually by `car->scale / 4096` (used for rubber-banding and Western Arcade Mode speed scaling).
   - Evaluates aerodynamic drag, downforce, and slipstream reduction.
   - Evaluates peak engine torque (`curve_eval_i32`) and RPM-proportional engine braking torque.
   - Computes dynamic wheel loads (`update_car_wheel_loads`, `car_wheel_loads.c`) and tire slip angles (`update_car_slip_angles`, `update_car_slip_angles.c`).
   - Dispatches player pad / replay input (`decode_car_controls`, `car_update_player_controls`) or AI (`car_update_ai`).
   - Runs `step_car_dynamics` (`src/GTMAIN/step_car_dynamics.c`) and caches position/yaw step deltas (`car_cache_step_deltas`, `car_cache_step_deltas.c`).
2. **Collision pass (`step_collision` → `update_car_collisions`, `src/GTMAIN/car_collisions.c`):** Skipped during the start countdown (`start_countdown_seconds != 0`); runs swept wall checks, car-to-car impulse resolution, penetration push-out, and pairwise proximity/slipstream detection.
3. **Surface & wheel-contact pass:** `build_wheel_surface_queries` (`build_wheel_surface_queries.c`) → `probe_wheel_surfaces` (`probe_wheel_surfaces.c`) → `update_wheel_contacts` (`update_wheel_contacts.c`), staging `ContactSample` records in Scratchpad RAM at `0x1F800004` (`WHEEL_QUERY_SCRATCHPAD`).
4. **Suspension & chassis pose pass:** `update_car_body_poses` (`update_car_body_poses.c`) invokes `update_car_suspensions` (`update_car_suspensions.c`), `car_update_local_velocities` (`car_update_telemetry.c`), and `car_update_feedback` (`car_update_telemetry.c`).
5. **Standings, lap progression, race clock, render pose, and catch-up pass:** `race_standings_update` → `update_race_progress` → race clock tick → `update_car_render_pose` → `ai_update_catchup` / 2P battle catch-up.

### 1 KiB Scratchpad RAM (`0x1F800000`) Pass Multiplexing

| Pass | Scratchpad Layout | Footprint | Source |
| --- | --- | --- | --- |
| Drivetrain & half-step dynamics | `SpadRootD5C4` (6 cars × 84 B + header) | `508` B at `0x1F800000` | `step_car_dynamics.c`, `car_drivetrain.c` |
| Step deltas & swept wall probing | `SCRATCH_STEP_DELTA` + 4 × `Ray44` corner rays | `0x1F800004` / `0x1F8000B4` | `car_collisions.c`, `car_probe_wall_hits.c` |
| Wheel-to-track surface queries | `WHEEL_QUERY_SCRATCHPAD` (24 `ContactSample` records) | `0x1F800004` | `build_wheel_surface_queries.c` |
| Suspension & chassis pose | `SpadSusp` (6 cars × 56 B) | `336` B at `0x1F800000` | `update_car_suspensions.c` |
| 3D viewport & quad subdivision | `RenderCtx` + `subdiv_stk[25]` / `subdiv_v[38]` | `~1,024` B at `0x1F800000` | `race_viewport_draw.c`, `course_block_draw_clipped.c` |

### Leapfrog Half-Step Integration (`src/GTMAIN/step_car_dynamics.c`)

Inside `step_car_dynamics`, Scratchpad RAM (`SpadRootD5C4` at `0x1F800000`, `4 + 6 × 84 = 508` bytes) stages per-car drivetrain, heading trig, inverse inertia, saved speed, and rolling resistance. To keep stiff wheel-spin dynamics stable without sub-stepping the entire car, axle angular velocity is integrated with a **two-half-step midpoint scheme**:

1. `car_calc_drivetrain` and `car_apply_collision_force`, plus rolling resistance (`SPAD->cars[i].drag`).
2. `car_calc_longitudinal_forces` at the start of the step.
3. **First half-step (`dt >> 1`):** `car_integrate_axle_speed` for front and rear axles, clamped against `saved_speed` so tire traction cannot reverse slip sign mid-step.
4. `car_calc_longitudinal_forces` re-evaluated at the midpoint.
5. Full-step `car_store_wheel_slip` → `car_update_wheel_grip` → `car_calc_cornering_forces` → `car_calc_lateral_forces` → `car_integrate_longitudinal` (`car_integrate_longitudinal.c`).
6. **Second half-step (`dt - (dt >> 1)`):** `car_integrate_axle_speed` with overshoot clamping.
7. `car_update_gearbox` → `car_integrate_yaw_and_lateral` (`car_integrate_yaw_and_lateral.c`, yaw rate clamped to `±4096`) → `car_integrate_world_velocity` (`car_integrate_world_velocity.c`, snapping nearly-stopped cars within `±1137` ≈ `±1 km/h` to rest) → `car_update_tire_wear` (`car_update_tire_wear.c`, when enabled and car is outside the pit-lane no-wear flag `flags_3a & 0x10`).

## Aerodynamics, Induced Drag, and Slipstream (`src/GTMAIN/car_physics_init.c`, `update_car_physics.c`, `car_proximity.c`)

In `car_build_physics_params` (`src/GTMAIN/car_physics_init.c`), frontal area (`width * height`) and air-density factor (`g_gtmain_air_density_q12 = 3276` ≈ `0.80`) derive three per-car coefficients, with **10% induced drag from wing downforce**:

```c
area          = FMUL(width, height);
drag_k        = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (cd_raw << 12) / 100));
downforce_k_f = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clf_raw << 12) / 100));
downforce_k_r = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clr_raw << 12) / 100));
drag_k       += (downforce_k_r + downforce_k_f) / 10;
```

Every tick (`update_car_physics`, `update_car_physics.c`; standalone helpers in `drag.c` and `downforce.c`), dynamic pressure `q = ((|fwd_speed| >> 5)^2) / 4096` is scaled by `update_slipstream(phys)` and applied identically to **both drag and front/rear downforce**:

- **Slipstream wake geometry (`car_update_proximity`, `car_proximity.c`):** Activates only when the lead car exceeds `0x1BC88` (`113,800` Q12 m/s = **`100.0 km/h`**). The trailing car must lie behind the leader within `1.0` second of travel (`-lead_speed < dx < 0`, capped by the `0x64000` = `100 m` broadphase) and inside the leader's body half-width (`|dy| < lead_halfw`). Raw slipstream input rises linearly from `0` at 1 second behind to `4096` (`100%`) at the rear bumper (`((dx + spd) << 12) / spd`), accumulating across multiple lead cars up to `4096`.
- **Smooth ramp and 75% aero cut (`update_slipstream`, `update_car_physics.c`):** `phys->slipstream` ramps up at `(slipstream_in * (dt / 16)) / 4096` and decays at `dt / 64` when out of the wake. The resulting aerodynamic multiplier interpolates from `4096` (`1.00`) down to `g_gtmain_slipstream_min_drag_q12 = 0x0400` (`1024` = **`0.25`**) — full slipstream cuts **both drag and downforce by 75%**.

## Suspension, Dampers, Anti-Roll Bars, and Weight Transfer (`src/GTMAIN/solve_wheel_suspension.c`, `update_car_suspensions.c`, `car_physics_init.c`)

`car_build_physics_params` (`car_physics_init.c`) computes sprung mass (`mass - 2 * (unsprung_f + unsprung_r)`) and solves static ride sag analytically — using the exact quadratic formula `(-k1 + sqrt(k1^2 - 4*k2*c)) / (2*k2)` whenever progressive bump-stop stiffness `k_bump` is nonzero.

Each tick, `update_car_suspensions` (`src/GTMAIN/update_car_suspensions.c`) stages per-car working data (`SpadSusp` at `0x1F800000`, `56` bytes per car) across five passes:

1. **Suspension travel & ground mask:** Computes each wheel's compression `susp_len[k]` from `car->pos[2] + w->offset_z - w->ground_height - w->ripple_height` scaled by `inv_scale = (car->f80 << 12) / car->axis_z[2]` plus `ride_offset - ride_h[axle]`, flagging bottomed-out corners (`susp_len < min_comp`) in `car->ground_mask`.
2. **Per-wheel spring and 6-regime damper (`solve_wheel_suspension`, `src/GTMAIN/solve_wheel_suspension.c`):**
   - If `comp > max_comp`, the wheel leaves the ground (`grounded = 0`, `air_count++`, `force_total = 0`, `damper_f = 0`, returns `-preload`).
   - Otherwise `comp` clamps at `min_comp`, producing linear spring force `-(clamped * k_spring) / 4096` plus a **quadratic bump-stop term** `+ FMUL((clamped * clamped) / 4096, k_bump)` when compressed past zero (`clamped < 0`).
   - Damper force evaluates compression velocity `vel = FMUL(comp - prev_comp, inv_dt)` against a **6-segment asymmetric piecewise-linear bump/rebound curve** with independent low-speed slopes (`d_pos_slope1`, `d_neg_slope1`), high-speed slopes (`d_pos_slope2`, `d_neg_slope2`), knee speeds (`d_*_speed1`), and saturation ceilings (`d_*_speed2`, `d_*_force2`).
3. **Quadratic anti-roll bars and load transfer (`update_car_suspensions.c`):**
   - Anti-roll bar force is **quadratic in left-right travel difference**: `diff = w[L].comp - w[R].comp`, `arb = FMUL(sign(diff) * FMUL32(diff, diff), spec->arb_k)`.
   - Longitudinal and lateral chassis acceleration (`f79c - f794` and `-f788`) transfer load through CG-height-to-wheelbase/track ratios (`cfg->c20`, `cfg->c1e`), combined with half of `downforce_f` / `downforce_r` at each corner.
4. **Pitch, roll, heave, and pit-jack override (`update_car_suspensions.c`, `pit_jack_lift_height.c`, `chassis_height.c`):**
   - During a pit stop (`timer_0c >= 2`), `pit_jack_lift_height` (`pit_jack_lift_height.c`) lifts the chassis linearly over `0.5 s` to `1228` (`0.30 m`), holds it raised for `4.0 s` while slewing yaw onto the pit-box heading (`CourseLineTbl->lines[4]`) at `(dt * 341) / 65536`, and drops it back to `0` over the final `0.5 s`, resetting pitch/roll/vertical velocity via `car_apply_body_height_floor` (`chassis_height.c`).
   - Normally, pitch, roll, and vertical velocity integrate spring impulses followed by damper impulses; any damper impulse that flips the sign of `pitch_vel`, `roll_vel`, or `vel[2]` snaps that velocity to `0` to prevent stiff-damper oscillation. Pitch and roll clamp hard to `±512` (`±45°`). Gravity subtracts `FMUL32_16(dt, 40141)` (`9.80 m/s²`) from `vel[2]`.
   - **Original roll-damper quirk:** In `update_car_suspensions.c` (all three regions), roll spring torque uses the front/rear roll lever-over-inertia constants `cfg->c6c` and `cfg->c70` (`half_track / I_roll`), whereas roll **damper** torque immediately below uses `cfg->c64` and `cfg->c68` (`wheelbase_arm / I_pitch`), an apparent copy-paste from the pitch block above it.
5. **Bottom-out geometry correction (`update_car_suspensions.c`):** If any corner remains below `min_comp`, adjusts chassis `roll`, `pitch`, and `pos[2]` directly via `atan2_long` and clamps downward velocity `vel[2]` to the road plane tangent.

## Tires, Camber, Surface Tables, and Tire Wear

- **Dynamic camber & load sensitivity (`update_car_wheel_loads`, `src/GTMAIN/car_wheel_loads.c`):** Effective camber at each wheel equals `|static_camber ∓ (car_roll - road_roll)|`, looked up through front/rear camber curves (`curve_table_lookup`). Each wheel's vertical load is scaled by its tire-wear grip factor (when wear is active), passed through a nonlinear **load-sensitivity curve** (`curve_eval_i32`), multiplied by its camber factor, and finally scaled by the track surface grip table `g_gtmain_surface_grip_scale_q12[surface]`.
- **Slip-angle deadband and lateral damping (`calc_slip_angle`, `calc_slip_angle.c`; `car_calc_cornering_forces`, `car_cornering_forces.c`; `car_calc_lateral_forces`, `car_calc_lateral_forces.c`):**
  - Slip-angle weighting fades linearly from `0` at `<= 1138` (`1.0 km/h`) to `4096` (`1.0`) at `>= 11380` (`10.0 km/h`) to prevent `atan2` singularity jitter at low speed.
  - Below `5690` (`5.0 km/h`) with axle slip within `±1137`, `calc_low_speed_lateral_damping` adds viscous lateral damping so stopped cars do not creep sideways on banked turns.
  - `tire_curve_eval_angle` (`tire_curve_eval_angle.c`) folds slip angles symmetrically around `±90°` (`±1024`).
- **8-Surface Physics Tables (`physics_init_tables`, `src/GTMAIN/physics_tables.c`; `update_wheel_contacts`, `update_wheel_contacts.c`):**
  Ground height per wheel is exponentially filtered (`0.25 * old + 0.75 * (new >> 4)`). Surfaces `0..7` carry three table-driven parameters initialized from `drag_setup`:

  | Surface ID | Grip (`g_gtmain_surface_grip_scale_q12`) | Rolling Drag Mult (`g_gtmain_surface_drag_scale_q12`) | Vertical Ripple (`surface_ripple_scale`) | Notes |
  | --- | ---: | ---: | ---: | --- |
  | `0` (Asphalt) | `100%` | `0.1×` | `0%` | Only surface that heats/wears tires |
  | `1` (Curb / rumble) | `90%` | `0.2×` | `0%` | Generates front-wheel curb vibration in `car_update_feedback` |
  | `2`, `5`, `6` (Off-track) | `80%` | `12.8×` | `50%` (`2`), `100%` (`5`), `0%` (`6`) | Accumulates car dirt (`car->f7b0`) |
  | `3`, `4` (Deep grass / sand) | `80%` | `25.5×` | `50%` (`3`), `100%` (`4`) | Extreme drag (`255×` asphalt) + procedural `sin(x)+cos(z)` suspension ripple |
  | `7` (Special / apron) | `100%` | `1.0×` | `0%` | Full grip, `10×` asphalt rolling drag |

  Rolling resistance also multiplies total surface-weighted load by an 8-point speed curve `g_gtmain_aero_drag_curve` (`0, 4, 20, 58, 116, 200, 308, 400 km/h` → coefficients `0.000, 0.000, 0.010, 0.015, 0.032, 0.072, 0.144, 0.255`).
- **Cold-to-Overheated Tire Wear Model (`car_update_tire_wear`, `src/GTMAIN/car_update_tire_wear.c`; `tire_temperature_level.c`):**
  - Tires accumulate wear/heat only on asphalt (`surface == 0`), proportional to `((load + static_load) / 3) * (lon_slip * k_lon + lat_slip * k_lat) * dt`. Longitudinal slip heats tires **4.375× faster** than lateral slip (`35%` vs `8%`, `car_physics_init.c`), and stickier compounds (`grip >= 175`) wear at twice the slope of street tires.
  - Each tire starts **cold** at negative temperature (`-50,000` in level 1; `-30,000` in level 2) with a `-10%` cold-grip penalty, warms to `100%` peak grip at `0`, wears gently to `85%` grip at the knee (`300,000` / `150,000`), and drops steeply to `75%` grip at saturation (`350,000` / `180,000`). Once any hot tire drops below `87%` grip (`g_gtmain_tire_pit_grip_thresh_q12`), `flags_3a |= 4` (plus `|= 8` for AI) signals a pit stop.

## Wall Collisions and Car-to-Car Collision (`src/GTMAIN/car_collisions.c`, `car_collision_resolve.c`, `car_collision_separate.c`, `car_wall_hit_response.c`)

1. **Swept wall probing and tangent slide (`car_advance_check_wall`, `car_slide_along_wall`, `car_collisions.c`):** Advances `(x, y, z, yaw)`, flips the double-buffered 4-corner array (`car_update_corners`), and casts 4 corner rays via `car_probe_wall_hits` (`car_probe_wall_hits.c`). On impact at fraction `t`, rolls back `(4096 - t)` of the step, nudges outward by `(-hit_nx >> 4, +hit_nz >> 4)`, computes steering kickback (`car_wall_hit_response`, `car_wall_hit_response.c`, clamped to `±64`), projects velocity onto the wall tangent, and performs one secondary wall check on the remaining fraction. *Regional difference:* Japan skips wall checks when `car_at_line_endpoint` is nonzero; North America and Europe check the `start_countdown_seconds` macro (`g_gtmain_us_countdown_secs` / `g_gtmain_eu_countdown_secs`) instead.
2. **Car-to-car impulse & separation (`car_collision_resolve`, `car_collision_resolve.c`; `car_collision_separate`, `car_collision_separate.c`):**
   - `car_collision_resolve` exchanges mass-weighted normal momentum `(mA*vA - mB*vB) / (mA + mB)` **plus a constant minimum rebound velocity of `5690` (`5.0 km/h`)** along the contact normal, accounting for Gran Turismo's distinct bounce on light taps. Against immobile `state == 4` cars, the moving car absorbs `2×` weight (`w = 8192`).
   - `car_collision_separate` re-checks rival corners against an inner box (`15/16` length, `15/32` half-width), clamps normalized penetration `max_pen` to `[2048, 4096]`, scales by stiffness `313,601`, and applies equal-and-opposite `push[0..1]` forces (doubled against `state == 4`).

*Boundary:* Engine torque curves, sequential twin-turbo spooling, drivetrain torque splits, ABS/TCS, and gearbox shifting live in [drivetrain-and-wheels.md](drivetrain-and-wheels.md).
