# Course Geometry, Racing Lines, Wall Probing, and Pit Stops

`GTMAIN.EXE` represents every circuit through two complementary structures: a doubly-linked sequence of 3D track sectors (`CourseData` / `TrackNodes` in `src/GTMAIN/course_data.h` and `track_node.h`) used for surface queries, wall probing, and lap distance; and a set of up to eight piecewise analytical racing/pit lines (`CourseLineTbl` at `g_gtmain_course_line_tbl_ptr`, `src/GTMAIN/course_line.h`) used by AI navigation and the pit-stop state machine.

## Track Sectors and Longitudinal Distance (`course_data.h`, `track_node.h`, `course_sector.c`, `course_distance.c`, `oval_track_distance.c`)

- **`CourseData` (`g_gtmain_course_data_ptr`, `course_data.h`):** Holds pointers to `TrackNodes`, course 3D models, camera events, up to 8 `gap_points` (sector split distances plus the lap line at index `gap_point_count`), starting grid origin/angle (`grid_origin`, `grid_angle`), 16 starting `grid_pos[16][3]` slots, and 33 visibility-masked course objects.
- **Sector tracking (`update_course_sector`, `course_sector.c`):** Each `TrackNode` defines an entry plane (`origin[3]`, `normal[3]`), cumulative lap `distance`, and projection weights (`scale_here`, `scale_next`). Starting from a car's current sector, `update_course_sector` walks `prev` or `next` links until `dot(pos - node->origin, node->normal) >= 0` and the next node's dot product is `< 0`.
- **Continuous lap distance (`course_distance`, `course_distance.c`):** Projects the car onto both the current and next sector planes:
  ```c
  from = (dot(pos - node->origin, node->normal) * node->scale_here) >> 12;
  to   = (dot(next->origin - pos, next->normal) * node->scale_next) >> 12;
  fraction = ((long long)from * 4096) / (from + to);
  ```
  and interpolates modulo `TrackNodes->length`.
- **Analytical stadium-oval distance (`oval_track_frame_set`, `oval_track_distance`, `src/GTMAIN/oval_track_distance.c`):** License tests on the oval (mode `4`) bypass `TrackNode` lookup altogether, projecting `(pos - origin)` onto an analytical 2D stadium frame (`|x| <= 0xA000` straights with semicircular ends scaled by `* 84`, total lap `0x7C0000` in `Q16` meters).

## Swept Wall Probing and Surface Queries (`wall_probe.c`, `car_probe_wall_hits.c`, `probe_wheel_surfaces.c`, `update_wheel_contacts.c`)

- **Corner-ray wall intersection (`car_probe_wall_hits`, `car_probe_wall_hits.c`; `probe_track_walls`, `wall_probe.c`):** Packs each car's four swept corner segments (`pts[prev][0..3] << 4` to `pts[cur][0..3] << 4`) into four `Ray44` probes in Scratchpad RAM (`0x1F800004`), initialized to `hit_t = 4096` (no crossing). `probe_track_walls` tests all four rays against **three sectors** — `node`, `node->next`, and `node->prev` (`intersect_course_walls`) — returning a 4-bit corner hit mask, the earliest impact fraction `min_t`, and that wall's normal `(nx, ny)`.
- **Four-wheel surface queries (`build_wheel_surface_queries`, `build_wheel_surface_queries.c`; `probe_wheel_surfaces`, `probe_wheel_surfaces.c`; `update_wheel_contacts`, `update_wheel_contacts.c`):** Stages 24 `ContactSample` queries (6 cars × 4 wheels) at `0x1F800004`, retrieving per-wheel ground height, surface ID (`0..7`), surface detail, and surface flags. If any wheel touches a polygon with `flags & 2` (the pit-lane corridor), `car->flags_3a |= 0x10` is set, suspending tire wear, disabling car-to-car proximity/slipstream interactions with cars on the opposite side of the pit wall, and unlocking pit-lane logic.

## Analytical Racing Lines and Track-Bank Probing (`course_lines_init.c`, `course_line_follow.c`, `course_line.h`)

`CourseLineTbl` (`g_gtmain_course_line_tbl_ptr`) indexes up to 8 `CourseLine` arrays (`lines[0..7]`): main and alternate overtaking lines (`0..2`, selected via `course_line_pick`, `course_line_toward_1`, `course_line_toward_2`, `course_line_rejoin`), the pit-in/pit-out lane (`line 3`), and the pit-box line (`line 4`).

- **Straight + circular-arc geometry (`Seg40`, `course_line_follow.c`):** Rather than dense polylines, each 40-byte waypoint segment encodes either a **straight (`type == 0`)** or a **constant-radius circular arc (`type == 1`)** with start `(x, y)`, longitudinal `pos`, signed `radius`, tangent `angle`, and measured road banking `f20`. `course_line_sample` interpolates closed racing lines (linearly on straights, angularly around arc centers on curves); `course_line_sample_open` samples open pit-lane segments with half-lap wraparound.
- **Load-time surface probing (`course_lines_init`, `course_lines_init.c`):** When a course loads, `course_lines_init` walks every racing-line segment, tracks its `TrackNode` sector, and samples the actual 3D road mesh around each waypoint to populate road banking and elevation directly from the track geometry.

## Pit-Stop State Machine (`src/GTMAIN/car_update_pit_state.c`, `car_set_drive_mode.c`, `pit_menu.c`)

`car_update_pit_state(car, cur_pos, prev_pos)` (`src/GTMAIN/car_update_pit_state.c`) manages pit entry, pit-box servicing, and exit using `CourseLineTbl->pit` (`PitTable5494c`), shifting coordinates in the first half of the lap by `+track_len` so start/finish crossings inside the pit lane stay monotonic. Switching `car->drive_mode` via `car_set_drive_mode` (`car_set_drive_mode.c`) automatically moves the car onto the corresponding line (`DRIVE_PIT_IN` / `DRIVE_PIT_OUT` → line `3`; `DRIVE_PIT_STOP` → line `4`, clearing active car-to-car collision pairs; `DRIVE_RACE` → `course_line_pick(6)`):

1. **Pit-lane entry (`default` → `DRIVE_PIT_IN = 2`):** Entering the pit corridor (`flags_3a & 0x10`) and crossing entry marker `entries[1].f14` (or `entries[0].f14` for AI cars needing tires, `flags_3a & 8`) hands the car to AI pit control (`DRIVE_PIT_IN`).
2. **Entry speed check & abort (`DRIVE_PIT_IN = 2`):**
   - Immediately aborts to `DRIVE_PIT_OUT (4)` if the race lap limit (`g_gtmain_race_lap_limit`) is already satisfied (`notice 8`) or tire wear is disabled (`g_gtmain_tire_temp_max == 0`, `notice 9`).
   - At `entries[box].f14 - 0x140000` (`20 m` before the car's pit box), checks forward speed against `0x1E8FB` (`125,179` Q12 m/s ≈ **`110.0 km/h`**). Cars at or below `110 km/h` enter `DRIVE_PIT_STOP (3)`; cars entering too fast abort straight to `DRIVE_PIT_OUT (4)` with `notice 7`.
3. **Pit-box stop & 5-second service (`DRIVE_PIT_STOP = 3`):**
   - Crossing `entries[box].f14` resets dynamic state (`car_reset`) and starts a **`5.0`-second** jack/service timer (`timer_0c = 5 * frame_rate`, driving `pit_jack_lift_height` in `pit_jack_lift_height.c`, or `timer_0c = 1` when `g_gtmain_pit_menu_stage_flag != 0`).
   - Fresh tires are mounted with `1.0 s` remaining (`timer_0c == frame_rate` → `car_reset_tires`).
   - **Regional tire-wear guard (`#if defined(VERSION_US) || defined(VERSION_EU)`):** Outside Japan, `car_update_pit_state` checks all four `Wheel5494c` entries for `wear != g_gtmain_tire_temp_cold_min` (the fresh cold-start temperature). If all four tires are unworn, the car skips the stop and continues to `DRIVE_PIT_OUT (4)`. Japan pits unconditionally.
4. **Pit exit (`DRIVE_PIT_OUT = 4` → `DRIVE_RACE = 0`):** Hands control back to the player (or marks finished if `car->f7a8 != 0`) upon crossing the pit-exit waypoint (`entries[count - 2].f14` for players, `entries[count - 1].f14` for AI), or immediately if a player exits the pit corridor early (`(flags_3a & 0x10) == 0`).
5. **Pit menu (`pit_menu.c`, `pit_menu_open.c`):** Opens the pre-race/practice pit menu screens (`g_gtmain_pit_screen_desc` or `g_gtmain_tune_file_screen_desc`), pauses CD-XA audio (`xa_stop(1)`), and runs `race_menu_run_loop` (`race_menu_run_loop_eu` in Europe).

*Boundary:* 3D course polygon rendering is documented in [mesh-rendering.md](mesh-rendering.md), and on-disc `COURSE.DAT` archive packing is summarized in [formats.md](../formats.md).
