# Dealership Purchases, Tuning Parts, Settings, and Memory Card

Simulation Mode's economy, 20-category tuning database, 120-slot car setting files, PlayStation Memory Card I/O, and on-screen naming keyboards span `GTMENU.EXE`, `GTOS.EXE`, and `GTMAIN.EXE`.

## Yen-Denominated Economy and Regional Display Split

Internally across all three regions, every car price, part price, race prize, car wash (`5,000`), and credit transaction is denominated in **Japanese Yen**:

- **Storage and 64-bit Arithmetic:** The player's balance (`credits_get` / `get_player_credits_us`) is stored in `GtosSpuState` divided by `100`, capped at `2,000,000,000` stored units (`200,000,000,000` Yen). Every purchase or sale multiplies the stored value by `100` in 64-bit `long long` arithmetic, adds/subtracts the exact Yen price, and divides back by `100` (`__divdi3(money, 100)`) before storing.
- **Regional Display Scaling (`font_print_amount`, `src/GTMENU/font_print_amount.c`):** Japan formats `amount` directly (`"%Ld"`), whereas North America and Europe (`#if defined(VERSION_US) || defined(VERSION_EU)`) divide by `100` (`amount / 100`) purely at print time—turning ¥5,000 into `50` Cr and ¥1,000,000 into `10,000` Cr without altering the underlying price tables.

## Car Purchase and Used-Car Resale

- **Buying a Car (`carinfo_buy_car`, `src/GTMENU/carinfo_buy.c`):** Reads the active `CarOffer80016AC4` (`carinfo_item`). Uses `car->price` when nonzero (used cars and special offers) or falls back to `car->spec->price` (`+0x184` in the car spec record). Returns `2` if `money < price`, or `3` without deducting funds if `garage_add_car(car, color)` fails (e.g. garage full). If no car is currently selected (`garage_get_current_car() < 0`), auto-selects the newly appended final slot and returns `1`; otherwise returns `0`.
- **Selling a Car (`used_sell_car`, `src/GTMENU/used_sell_car.c`):** Looks up the garage slot's base value via `garage_get_car_price` (`src/GTMENU/garage_car_price.c`). Pays **50%** (`value >> 1`) by default, plus a **10% manufacturer loyalty bonus** (`value / 10`, totaling **60%**) when selling the car at its own manufacturer's used-car dealer (`car_matches_maker(car, g_gtmenu_used_sell_dealer_id)`). Clamps the resulting balance to `200,000,000,000` Yen (`2,000,000,000` stored units), removes the car, and clears the active selection to `-1`.

## Tuning Part Database, Valuation, and Installation Rules

Car and tuning part data live in `CARINF.DAT` (`include/part_table.h`): a 16-byte header followed by up to 40 `DbEnt` table offsets, where each table stores its record count at `+0x0E`, row stride at `+0x14`, and 1-based rows starting at `+0x18`.

### 20 Tuning Categories and Regional Record Stride (`src/GTMENU/part_type.h`, `car_parts_value.c`)

`car_fitted_parts_value(CarParts *car)` (`src/GTMENU/car_parts_value.c`) sums the fitted aftermarket value across **20 part categories** (`PartType` enum `0x0F`–`0x23`, skipping `0x13`):

| Table ID | `PartType` | `CarParts` Slot | JP Stride Tail | US/EU Stride Tail | Permanent (`check_upgrade`) |
| ---: | --- | --- | --- | --- | --- |
| `0x0F` | `PART_ENGINE_BALANCE` | `part_04` | `tail[2]` | `tail[2]` | Yes |
| `0x10` | `PART_BRAKES` | `part_06` | `tail[3]` | `tail[3]` | No |
| `0x11` | `PART_BRAKE_CONTROLLER` | `part_08` | `tail[2]` | `tail[2]` | No |
| `0x12` | `PART_CLUTCH` | `part_0a` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x14` | `PART_ROM_TUNING` | `part_0e` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x15` | `PART_DISPLACEMENT_INCREASE` | `part_10` | `tail[2]` | `tail[2]` | Yes |
| `0x16` | `PART_FLYWHEEL` | `part_12` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x17` | `PART_TRANSMISSION` | `part_14` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x18` | `PART_INTERCOOLER` | `part_16` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x19` | `PART_WEIGHT_REDUCTION` | `part_18` | `tail[3]` | `tail[3]` | Yes (staged 1 -> 2 -> 3) |
| `0x1A` | `PART_MUFFLER` | `part_1a` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x1B` | `PART_NA_TUNING` | `part_1c` | `tail[3]` | `tail[3]` | No (excludes `0x23`) |
| `0x1C` | `PART_PORT_POLISH` | `part_1e` | `tail[2]` | `tail[2]` | Yes |
| `0x1D` | `PART_DRIVE_SHAFT` | `part_20` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x1E` | `PART_RACING_MODIFICATION` | `part_22` | `tail[3]` | `tail[3]` | Yes (clears `0x19`) |
| `0x1F` | `PART_FRONT_STABILIZER` | `part_24` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x20` | `PART_REAR_STABILIZER` | `part_26` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x21` | `PART_SUSPENSION` | `part_28` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x22` | `PART_TIRES` | `part_2a` | `tail[3]` | `tail[2]` (`-4` B) | No |
| `0x23` | `PART_TURBINE` | `part_2c` | `tail[3]` | `tail[2]` (`-4` B) | No (excludes `0x1B`) |

Twelve of the twenty categories shrink by 4 bytes per row in North America and Europe (`PART_TAIL_VAR`: `int tail[2]` vs Japan's `int tail[3]`).

### Filtering, Dyno Preview, Mutual Exclusions, and Regional Rules

`prepare_shop_part_preview` (`src/GTMENU/prepare_shop_part_preview.c`), `buy_part` (`src/GTMENU/buy_part.c`), and `part_install_purchased` (`src/GTMENU/part_install.c`) enforce part eligibility and ownership:

- **Real-Time Before/After Dyno Simulation:** `prepare_shop_part_preview` maps 45 shop item IDs (`0x01`–`0x31`) into `(part_type, stage)`, searches the category table for a matching `(car_id, stage)` row with `price != 0` (plus `flag != 0xFF` for Brake Controller `0x11` and ROM Tuning `0x14`), copies the 96-byte (`0x60`) garage record into `car_before` and `car_after`, applies the candidate part via `set_part_settings`, and runs `build_tuned_car_spec` + `compute_car_dyno_and_gears` on both. On the confirmation screen (`confirm_draw`, `src/GTMENU/confirm_draw.c`), North America and Europe convert metric PS to HP using `v * 1000 / 1014`.
- **Mutually Exclusive Categories (`0x1B` vs `0x23`):** Selecting `PART_NA_TUNING` (`0x1b`, `part_1c`) explicitly zeroes `car_after.part_2c = 0` (`PART_TURBINE`), and selecting `PART_TURBINE` (`0x23`, `part_2c`) explicitly zeroes `car_after.part_1c = 0` (`PART_NA_TUNING`).
- **Global Owned-Parts Bitset (`car_part_slot_ptr`, `src/GTMENU/car_part_slot_ptr.c`):** Purchased parts set bit `id & 7` of byte `id >> 3` inside a per-category bitfield in `g_gtmenu_owned_parts_bitfield` (byte offsets `0x0000`–`0x03D2` stored in `k_gtmenu_part_owned_bit_tables`), preventing duplicate purchases of removable parts.
- **Weight Reduction Staging and Japan-Only Racing Modification Gate (`src/GTMENU/part_install.c`):**
  - Weight Reduction (`0x19`) must be bought sequentially: Stage 2 requires Stage 1 (`-2` -> `buy_part` code `4`), Stage 3 requires Stage 2 (`-3` -> code `5`), and any stage is refused after Racing Modification (`-5` -> code `7`).
  - **Regional gameplay change (`#if !defined(VERSION_US) && !defined(VERSION_EU)`):** In **Japan**, purchasing Racing Modification (`0x1e`) checks `part_weight_stage(car[0x0c] - 1) < 3` and refuses with `-4` (opening `NEED-LIGHTWEIGHT.HTM`) unless Weight Reduction Stage 3 is installed. **North America and Europe delete that prerequisite**, letting players buy Racing Modification directly. In all regions, installing Racing Modification packs the livery color into the top 4 bits of `car[0]` (`(car[0] & 0xFFF) | (color << 12)`) and clears the Weight Reduction slot `car[0x0c] = 0`.

## Car Setting Storage (`SettingData`) and EDC Checksums

Saved car tuning setups use `struct SettingData` (`include/setting.h`):

- **Layout (`0x3864` = `14,436` bytes, 2 Memory Card blocks):**
  - `+0x0000` (`0x200` B): Memory Card `SC` header and icon block.
  - `+0x0200` (`120 × 116` = `13,920` B): `entries[120]` (`SETTING_SLOTS = 120`), each a `struct SettingEntry` containing `char name[18]` (up to 17 characters + NUL), `char data[96]` (the 96-byte car setting snapshot), and `short used` (`1` = occupied, `0` = empty).
  - `+0x3860` (`4` B): `int edc`, computed and verified over the preceding `0x3860` bytes by `setting_update_edc` (`src/GTOS/setting_update_edc.c`) and `setting_verify_edc` (`src/GTOS/setting_verify_edc.c`).
- **Slot Management:** `setting_store_slot` (`src/GTOS/setting_store_slot.c`) copies the 96-byte setup and name into `entries[slot]` and sets `used = 1`; deleting a slot (`setting_delete_slot`, `src/GTOS/setting_delete_slot.c`; `mc_setting_delete`, `src/GTMAIN/mc_setting_delete.c`) compacts all subsequent entries down by one index.
- **Shared Checksum (`calc_edc`, `src/GTOS/calc_edc.c` / `compute_edc_checksum`, `src/GTMAIN/edc_checksum.c`):** The same 32-bit checksum protects `GtosSpuState`, game saves (`0x6BA4` bytes in `src/GTOS/game_data_unpack.c`), `SettingData` (`0x3860` bytes), and replays: upper 16 bits = rolling `sum = (sum + b) ^ (b << 8)` seeded at `0xAAAA`; lower 16 bits = MSB-first CRC-16 (`0x11021`) seeded at `0x3770`.

## PlayStation Memory Card File Layer (`bu%d%d:%s`)

`GTMENU` (`src/GTMENU/mc_driver.c`), `GTMAIN` (`src/GTMAIN/mc_driver.c`), and `GTOS` (`src/GTOS/memory_card_state.h`, `mc_setup_west.c`, `mc_game_data_setup.c`, `mc_setting_setup.c`) share an identical asynchronous BIOS/LIBCARD state machine:

- **Device Paths:** `mc_format_path_gtmenu` formats `"bu%d%d:%s"` from the active channel `(chan >> 4) & 1` (Memory Card port 0/1) and `chan & 3` (multitap sub-slot 0..3).
- **Regional Filenames and Block Sizes:**

| Save Type | `mode` | Blocks | Japan (`SCPS-10045`) | USA (`SCUS-94194`) | Europe (`SCES-00984`) |
| --- | ---: | ---: | --- | --- | --- |
| Game Data | `0` | `5` | `BISCPS-10045GT` | `BASCUS-94194GT` | `BESCES-00984GT` |
| Car Settings | `2` | `2` | `BISCPS-10045CS` | `BASCUS-94194CS` | `BESCES-00984CS` |
| Replay / Ghost | `1` | `1+` | `BISCPS-10045RT` | `BASCUS-94194RT` | `BESCES-00984RT` |

- **Header Titles & Directory Frames:** Western save titles are stored as EUC-JP full-width ASCII (`ＧＴ　ｇａｍｅ　ｄａｔａ`, `ＧＴ　ｓｅｔｔｉｎｇ　ｄａｔａ`, `ＧＴ　ｒｅｐｌａｙ　ｄａｔａ` in `src/GTOS/mc_setup_west.c`) and converted to Shift-JIS via `jis_to_sjis` (`src/GTMAIN/glyph_cache_kanji.c`). Raw directory inspection reads sectors `1..15` as `McDirFrame` (`include/mc_dir_frame.h`: `state = 0x51` for a file's first block, `size`, linked `next` block ending at `-1`, and `name[22]`).
- **Async State Machine (`mc_step_state` / `mc_poll_state_gtmain`):** Polls hardware (`0x0F`) and software (`0xF0`) BIOS `EvSpIOE`/`EvSpERROR`/`EvSpTIMOUT`/`EvSpNEW` events across 11 states (`0` idle -> `_card_info`, `1` info, `2` `_card_clear` on newly inserted card, `3` `_card_load`, `4` `erase`, `5` `format`, `6` async `read` in 128-byte sectors `a3 << 7` with `O_NOWAIT | O_RDONLY` = `0x8001`, `7` `rename`, `8` async `write` with `0x8002`, `9` `_card_read`, `10` `_card_write`), auto-closing the file descriptor upon read/write completion.

## On-Screen Naming Keyboards (Japan vs West)

Both `GTOS` (`src/GTOS/keyboard_grid_char.c`, `keyboard_input_update.c`, `keyboard_draw.c`, `keyboard_draw_west.c`) and `GTMAIN` (`include/keyboard.h`, `src/GTMAIN/keyboard_input.c`, `name_entry.c`) implement the same `KbState` ASCII naming grid across all three regions:

- **95-Character Printable ASCII Grid:** `keyboard_grid_char(col, row)` computes `(row << 4) + col + 32` across 6 rows (`0..5`, 16 columns on rows `0..4` and 15 columns on row `5`, spanning `0x20` space through `0x7E` `~`), followed by row `6` (`KEYBOARD_DONE_ROW`, `"END"`).
- **Two Editing Modes (`KbState.width`):**
  - **Pixel-bounded variable text (`width != 0`):** Used for car setting names (`max_len = 17`, `width = 256`), replay titles (`max_len = 31`, `width = 256`), and race/license/drag record names (`max_len = 11`, `width = 128`). Enforces both character limit and rendered proportional pixel width (`font_string_width`), supports L1/R1 (`0x400`/`0x800`) caret movement, Square (`0x8000`) backspace, Circle/Cross (`0x6000`) insert, Triangle (`0x1000`) cancel (`-2`), and Start (`0x08`) confirm (`0`).
  - **Fixed-slot entry (`width == 0`):** Draws individual character boxes (`keyboard_draw_field_fixed`), disables Triangle cancel, and auto-jumps the cursor to `(col = 7, row = 6)` (`END`) once `len >= max_len`.
- **Regional Differences:** Japan's `keyboard_draw` (`src/GTOS/keyboard_draw.c`) reads the `"END"` button label from compiled-in `.data` (`k_gtmain_ui_end_label`), whereas North America and Europe split into `keyboard_draw_us` / `keyboard_draw_eu` (`src/GTOS/keyboard_draw_west.c`) loading localized labels from `MESSAGES.DAT` (`g_gtos_us_osk_end_key_str` in US, `g_gtos_eu_osk_end_key_str` in EU). Separately, Japanese `GTMENU` renders 12×12 and 16×16 Kanji strings in `draw_kanji_text` (`src/GTMENU/draw_kanji_text.c`) by masking EUC-JP to JIS (`code & 0x7F7F`), converting via `jis_to_sjis`, and drawing each glyph twice (`y` and `y + 1`) to eliminate interlaced flicker.
