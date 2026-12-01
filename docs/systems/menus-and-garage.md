# Shell Menus, Dealerships, and the Binary HTML UI Engine

Gran Turismo splits its user interface across two standalone executables: `GTOS.EXE` owns the top-level title screen, opening movie, Arcade Mode shell, options, replays, and memory-card management, while `GTMENU.EXE` runs Gran Turismo (Simulation) Mode—dealerships, garage management, tuning shops, license tests, car wash, machine tests, and event entry—on top of a custom pre-tokenized binary HTML page engine.

## Top-Level Shell and Regional Boot Flow (`GTOS.EXE`)

`gtos_main_loop` (`src/GTOS/shell_main_loop.c`) orchestrates transitions between the title screen (`title_screen_run`, `src/GTOS/title_screen_run.c`), Arcade Mode (`arcade_mode_run`), Simulation Mode, replay theater (`replay_screen`), and options (`option_screen_run`), launching the next executable through `exec_program` (`src/GTOS/exec_program.c`: slot `0`/`2` = `gtmain.exe`, `1` = `gtmenu.exe`, `3` = `gtend.exe`, plus `4` = `gtos.exe` in North America and Europe).

- **Startup Auto-Load and European Language Select (`src/GTOS/language_select.c`, `src/GTOS/language_select_update_eu.c`):** On first boot in North America and Europe (`REGION_MODE == 6` sentinel in `GtosSpuState`), `GTOS` enters `language_select(skip_language)`:
  - **North America (`VERSION_US`):** Sets `REGION_MODE = 0` and passes `skip_language = 1`, running only the automatic memory-card load screen (`auto_load_update` / `auto_load_draw`).
  - **Europe (`VERSION_EU`):** Sets `REGION_MODE = 1` and passes `skip_language = 0`, presenting both auto-load and a 5-language selector (`language_select_update`, cycling indices `1..5` with D-pad Up/Down for English, French, German, Spanish, and Italian).
- **Title-Screen Attract Timeout (`src/GTOS/title_screen_run.c`):** Japan runs a 15-second timeout (`15 * 60` frames) before launching an attract demo replay (`start_demo`). North America (`30 * 60`) and Europe (`30 * 50`, scaled for 50 Hz PAL) wait 30 seconds, run `start_demo()`, and then loop into `play_opening_movie()`.
- **Shared Shell Records:**
  - **`MenuList` (`src/GTOS/menu_list.h`, `g_gtos_machine_select_list`):** Holds item `count`, active `selected`, dimensions `width`/`height`, string pointer `items`, state `flags`, and 12-frame directional slide-animation state (`previous`, `direction` using `MENU_SLIDE_LEFT`/`RIGHT`/`UP`/`DOWN`, `timer`).
  - **`MenuCommand` (`src/GTOS/menu_command.h`, `g_gtos_menu_cmd`):** Carries `command`, `mode`, `selection`, per-player `maker[2]`, `model[2]`, `setting[2]` (Racing / Drift), `gear[2]` (AT / MT), and `course` across shell-to-race handoffs.
  - **`TextureSprite` (`include/texture_sprite.h`):** Pairs a GPU `tpage` and texture handle with sprite dimensions.
  - **`Options` (`src/GTOS/options.h`):** Stores `view_volume`, `course_map`, `view_position`, `chase_view`, `vibration`, `music`, `effect`, `laps`, `handicap`, and `tire_damage` (Western builds insert two extra bytes before `vibration`).

## Pre-Tokenized Binary HTML Page Engine (`GTMENU.EXE`)

Rather than hard-coding layout coordinates for hundreds of Simulation Mode screens, Polyphony authored Gran Turismo Mode as **652 `.htm` page files** compiled offline into a compact binary bytecode and registered in `g_gtmenu_html_page_table[652]` (`src/GTMENU/page_table_lookup.c`, identical across Japan, North America, and Europe). Pages span the world map (`map.htm`), home (`home.htm`), memory-card screens (`loadsave.htm`, `load.htm`, `save.htm`, `trade.htm`), garage (`GARAGE.HTM`, `GARAGE-CAR.HTM`), car wash (`WASH.HTM`), machine tests (`TEST.HTM`, `TEST-400.HTM`, `TEST-1000.HTM`, `TEST-MAX.HTM`), dealerships (`TOYOTA.HTM`..`CHEVROLET.HTM` with `-NEW`, `-NEW2`, `-SPECIAL`, `-USED-BUY`, `-USED-SELL`), manufacturer tuning shops (`NISMO.HTM`, `STI-*`, `RALLYART-*`), and confirmation/error dialogs (including `"REGURATION.HTM"` in `src/GTMENU/confirm_draw.c`).

### Bytecode Parser and DOM (`src/GTMENU/load_menu_page.c`)

`load_menu_page(char *name)` loads the named page resource via `load_menu_resource_by_name`, skips its 16-byte header (`p += 0x10`), and interprets tag tokens until a `0x00` terminator. Bit 7 (`0x80`) marks closing tags (`</...>`), while bits `0..6` (`c & 0x7F`) dispatch 23 HTML tag parsers plus inline text:

| Opcode | Handler | Role |
| ---: | --- | --- |
| `0x01` | `parse_tag_anchor` (`parse_tag_anchor.c`) | `<A>` link anchor (`href`, `name`) |
| `0x05` | `parse_tag_area` (`parse_tag_area.c`) | `<AREA>` clickable imagemap hotspot (`RECT` / `CIRCLE`) |
| `0x09`, `0x1B` | `parse_tag_basefont`, `parse_tag_font` | Base and inline font sizing/styling |
| `0x0D` | `parse_tag_body` (`parse_tag_body.c`) | `<BODY>` background image (`set_page_background_image`) or 24-bit `bgcolor` / text / link colors |
| `0x0E`, `0x27`, `0x35` | `parse_tag_br`, `parse_tag_hr`, `parse_tag_paragraph` | Line breaks, horizontal rules, paragraphs |
| `0x17`, `0x1C`, `0x1E` | `parse_tag_div`, `parse_tag_heading`, `parse_tag_frameset` | Block alignment, headings, frameset layout |
| `0x18`, `0x33`, `0x3A`, `0x49` | `parse_tag_dl`, `parse_tag_ol`, `parse_tag_list_item`, `parse_tag_ul` | Definition, ordered, and unordered lists |
| `0x29` | `parse_tag_img` (`parse_tag_img.c`) | `<IMG>` sprite/image element with alignment flags (`0x08`..`0x80`) and optional `usemap` tag |
| `0x2F` | `parse_tag_map` | `<MAP>` imagemap group container |
| `0x40`, `0x41`, `0x44`, `0x46`, `0x0F` | `parse_tag_table` (`parse_tag_table.c`), `parse_tag_td`, `parse_tag_th`, `parse_tag_tr`, `parse_tag_caption` | Tables with `border`, `cellpad`, `cellspace`, up to 20 column/row `dims[20]`, and per-cell `bg_color` |
| `0x42` | `read_page_string` (`read_page_string.c`) -> `append_page_text` | Length-prefixed inline text run |

Parsed elements form a singly linked `PageNode` list (`src/GTMENU/page_node.h`) carrying typed nodes (`PAGE_NODE_TEXT = 0x8000`, `PAGE_NODE_IMAGE = 0x8001`, `PAGE_NODE_TABLE = 0x8004`, `PAGE_NODE_BOX = 0x8005`, `PAGE_NODE_SPACED_BREAK = 0x803D`). While inside a table cell (`PAGE_PARSE_IN_CELL = 0x200`), parsed nodes append into the active `PageCell` (`src/GTMENU/page_table.h`) rather than the top-level document list.

### Clickable Link-Area Hit Testing (`src/GTMENU/link_area.c`, `parse_tag_area.c`, `page_link_hit_test.c`)

`<MAP>` / `<AREA>` tags populate `struct LinkAreaGroup` and `struct LinkArea` records (`src/GTMENU/link_area.h`):

- **`parse_tag_area` (`src/GTMENU/parse_tag_area.c`):** Reads shape `AREA_RECT` (`1`: `left, top, right, bottom`) or `AREA_CIRCLE` (`2`: `cx, cy, radius`).
  - **PAL vertical centering (`#ifdef VERSION_EU`):** Shifts both Y coordinates down by `+16` pixels (`coords.s[1] += 16; coords.s[3] += 16;`) to center the 480-line NTSC layout within the 512-line PAL display.
  - **Back-page hook:** An `href` beginning with `"BP"` registers the page's Triangle/Cancel destination via `set_back_page(href)` instead of creating a clickable hotspot.
  - **Dynamic widget bindings:** Special `href` identifiers register interactive list rectangles (`LIST_MODE1`, `LIST_MODE2`) for dealership car lists, garage lists, and tuning-part selectors.
- **`page_link_hit_test` (`src/GTMENU/page_link_hit_test.c`) & `link_area_hit` (`src/GTMENU/link_area.c`):** Tests text anchor rectangles (`g_gtmenu_page_link_rects`) first, then walks `LinkAreaGroup` lists (`g_gtmenu_link_group_list`), adding each group's packed `(x | (y << 16))` origin before evaluating axis-aligned box inclusion (`AREA_RECT`) or squared-distance test `dx*dx + dy*dy <= radius*radius` (`AREA_CIRCLE`).

### Cursor Navigation, Glide, and Interlaced VRAM Save/Restore

`GTMENU` renders its static HTML page into high-resolution interlaced VRAM and moves a floating pointer over it without redrawing the page every frame:

1. **Directional Scoring (`cursor_navigate_dir_gtmenu`, `src/GTMENU/cursor_navigate.c`):** Maps the 8 D-pad directions to 4.12 fixed-point unit vectors in `k_gtmenu_nav_dir_vectors[10][2]` (`4096` cardinal, `±2896` diagonal). For every candidate hotspot outside the cursor's current rectangle, it computes unit vector `(nx, ny)` toward the target's center, projects onto the pressed direction (`dot = dir · n`), filters to the forward half-plane (`dot >= 0`), and picks the maximum `score = ((0x1000000 / dist) * (dot^2 >> 12)) >> 12`. If no hotspot lies ahead, it nudges the cursor 16 pixels along `dir`.
2. **Exponential Glide (`cursor_update_glide`, `src/GTMENU/cursor_glide.c`):** Steps `(g_gtmenu_cursor_cur_x, g_gtmenu_cursor_cur_y)` toward `(g_gtmenu_cursor_target_x, g_gtmenu_cursor_target_y)` each frame using `nx = (oldx * 2 + dstx) / 3` (closing 1/3 of the remaining distance per frame) and snaps to the destination once integer division stalls.
3. **Per-Field Interlaced Background Save/Restore (`draw_cursor`, `src/GTMENU/draw_cursor.c`; `cursor_save_bg`, `cursor_save_bg.c`; `cursor_restore_bg`, `cursor_restore_bg.c`):**
   - Reads bit 31 of `GPU_STATUS_ADDR` (`(status >> 31) ^ 1`) to identify the active even/odd interlaced field, keeping separate `saved_x[2]` and `saved_y[2]` coordinates per field.
   - Emits **17 individual `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets** (`i = 0; i < 34; i += 2`, `y = (y & -2) + i + field`) directly into the ordering table so only the active field's scanlines are saved and restored—preventing interlaced comb artifacts while moving the cursor. In non-interlaced mode (`field < 0`), it emits a single `32×32` `MoveImage` packet.

## Garage 1-Based Car ID Packing (`src/GTMENU/garage_unpack_ids.c`, `garage_pack_ids.c`, `main.c`)

Inside persistent `GtosSpuState` / Memory Card save data, garage entries store **1-based** car IDs (reserving `0` for an empty slot). In `GTMENU`'s `main()` (`src/GTMENU/main.c`):

- On entry (when `game_day_get() != 0`), `garage_unpack_car_ids()` (`src/GTMENU/garage_unpack_ids.c`) decrements every owned garage car's leading `unsigned short` ID so `GTMENU` indexes 0-based runtime tables directly, and clamps credits to `2,000,000,000` stored units.
- On exit—immediately before saving `GtosSpuState` to SPU RAM and chain-loading `gtos.exe` or `gtmain.exe`—`garage_pack_car_ids()` (`src/GTMENU/garage_pack_ids.c`) increments every garage car's ID back to 1-based storage format.

## 3D Showroom Car Turntable and Car Wash (`src/GTMENU/car_preview_set_viewport.c`, `car_preview_draw.c`, `carwash_event.c`)

Dealership car previews (`carinfo_event.c`), garage inspection, and the car wash (`carwash_event.c`) share `GTMENU`'s real-time 3D turntable renderer:

- **Scratchpad 3D Context & Procedural Turntable (`car_preview_draw`, `src/GTMENU/car_preview_draw.c`):** Places its active `ScratchCtx` directly in the PlayStation's 1 KiB Scratchpad RAM at `0x1F800000`. It builds the camera frustum at yaw `g_gtmenu_showroom_car_yaw + 2048` and pitch `g_gtmenu_showroom_cam_pitch` (default `-96`), draws `draw_car_body_3d`, `draw_car_wheels_3d`, and `car_shadow_render` using the selected color slot's CLUT/TPage (`g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx]`), then sets up a static camera (`yaw = 0`) and projects a **64-slice semi-transparent Gouraud circular turntable disc** (`i = 64..4096` in steps of 64, radius `2867/4096`, center `#404040` fading to `#000000` with `emit_tpage_prim(ot_disc, 544)`) via inline GTE `LZCS`/`LZCR` normalization and `RTPS` (`c2 0x180001`).
- **Car Wash (`carwash_command`, `src/GTMENU/carwash_command.c`; `carwash_event`, `src/GTMENU/carwash_event.c`):** Charges `5,000` internal Yen (`50` Cr in US/EU), clears `car->dirty = 0`, accelerates turntable spin (`carwash_spin`) from `5` to `400` for `carwash_frames = 225` frames, triggers water/wash sound effect `menu_play_sfx(7)` every 22 frames, and linearly steps `g_gtmenu_carwash_dirt_level` downward via `car_preview_set_dirt` to restore the car's specular shine.

## Related Pages

- `GTMENU` ordering tables: [`OtPool`](../../src/GTMENU/ot_pool.h) splits two GPU ordering tables into matching priority slices linked by `OtNode`.
- Dealership purchases, tuning parts, `SettingData`, Memory Card I/O, and on-screen keyboards: [purchases-and-parts.md](purchases-and-parts.md).
- Controller polling, DualShock actuators, and auto-repeat: [input-and-controller.md](input-and-controller.md).
