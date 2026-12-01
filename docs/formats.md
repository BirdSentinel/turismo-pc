# Formats

Every format described here is verified directly from matched source code, headers, and retail disc images across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`). All fifteen executables are 100% matched and relinked; container schemas below reflect the verified reader implementations directly.

## Self-Extracting Executable Wrapper (`PSLZ`)

All 15 retail executables on disc are standard PS-X EXEs (`0x800`-byte header + body) wrapped in an in-place backward LZ77 self-extractor.

### Layout in the Packed Executable

| Region | Offset / Location | Size | Contents |
| --- | --- | --- | --- |
| PS-X EXE header | File `0x000`–`0x7FF` | `0x800` B | `pc0` points to the decompression stub; `t_addr = 0x80010000`; `t_size` covers compressed body + descriptor + stub; `d_addr`/`d_size` cover trailing zero padding to the 2,048-byte sector boundary. |
| Compressed body | `0x80010000`..`packed_last` | Variable | Backward LZ77 stream (padded with zeros to a 4-byte word). |
| `PSLZ` descriptor | `pc0 - 0x1C` | `0x1C` B (7 words) | Header read by the stub (layout below). |
| Unpacker stub | `pc0` | `0x170` B (92 words) | 2 words loading descriptor pointer (`lui $a0` / `ori $a0`) + 90 fixed MIPS I words. |

### Seven-Word `PSLZ` Descriptor (Little-Endian)

Verified from retail `SCPS_100.45` (`pc0 = 0x8002CAD8`, descriptor at `0x8002CABC`):

| Word | Offset | Field | Example (`SCPS_100.45`) |
| ---: | ---: | --- | --- |
| 0 | `+0x00` | Magic (`"PSLZ"`) | `0x5A4C5350` |
| 1 | `+0x04` | Unpacked last byte address | `0x80032FFF` |
| 2 | `+0x08` | Unpacked body size (`t_size`) | `0x00023000` |
| 3 | `+0x0C` | Packed stream last byte address | `0x8002CAB9` |
| 4 | `+0x10` | Relocation target for descriptor + stub (unpacked end) | `0x80033000` |
| 5 | `+0x14` | Bytes copied for descriptor + stub | `0x0000018C` |
| 6 | `+0x18` | Unpacked entry point (`pc0`) | `0x80010000` |

### Stream Encoding (Backward LZ77)

The stub copies itself (`0x18C` bytes) to the unpacked end (`word 4`), then reads backward from `word 3` while writing backward from `word 1` until `src >= dst`:
- **Flag byte:** Controls up to 8 tokens, LSB first (`bit == 0` -> literal byte; `bit == 1` -> back-reference match).
- **Literal (`0`):** Copy 1 byte downward.
- **Match (`1`):**
  - Byte 0: `length = byte0 + 3` (`3..258` bytes).
  - Byte 1: if `(byte1 & 0x80) == 0`, `distance = (byte1 & 0x7F) + 1` (`1..128`); otherwise read Byte 2 and form `distance = (((byte1 & 0x7F) << 8) | byte2) + 1` (`1..32,768`).
  - Copy `length` bytes downward from `dst + distance` into `dst`.
- After decompression finishes, the stub flushes the instruction cache via BIOS `A(0x44)` (`FlushCache`) and jumps to `word 6` (`0x80010000`).

## Compressed Asset Header (`@(#)GT-ZIP`)

Embedded boot splash images (`src/BOOT/splash_data.s`) and in-memory compressed assets use Polyphony's forward LZ77 container, read by `src/BOOT/gtzip.c` and decompressed by the hand-written MIPS assembly routine `src/BOOT/gtzip_decompress.c`.

### Header (16 Bytes)

Verified from `boot_splash_main` at `0x8001DD98` in Japan `SCPS_100.45`:

| Offset | Size | Field | Example (`boot_splash_main`) |
| ---: | ---: | --- | --- |
| `+0x00` | 12 B | Magic string (NUL-padded) | `"@(#)GT-ZIP\0\0"` |
| `+0x0C` | 4 B | Uncompressed byte length (little-endian `u32`) | `0x00025840` (`153,664` B) |
| `+0x10` | var | Forward LZ77 bitstream | Payload passed to `src/BOOT/gtzip_decompress.c` |

### Forward LZ77 Stream (`src/BOOT/gtzip_decompress.c`)

Uses the exact forward mirror of `PSLZ`'s token encoding:
- **Flag byte:** 8 tokens, LSB first (`0` = literal, `1` = match).
- **Match:** `len = byte0 + 3`; `dist = (byte1 & 0x7F) + 1` if bit 7 of `byte1` is clear, else `(((byte1 & 0x7F) << 8) | byte2) + 1`. Copies forward from `dst - dist`, using an unaligned 4-byte `lwr`/`lwl` + `swr`/`swl` fast loop when `dist >= 4` and `len >= 4`, falling back to a byte loop for short distances/tails.

### Streaming Ring-Buffer LZSS (`src/GTEND/cd_lzss_decompress.c`)

`GTEND` also implements a CD-streaming variant of the same forward LZ77 token format using a 32 KiB stack ring buffer (`unsigned char ring[16][2048]`, 16 CD sectors). It reads from a byte offset on disc (`offset >> 11` sector start, `offset & 0x7FF` intra-sector offset) and decodes directly into destination RAM without buffering the entire compressed file.

## Persistent Cross-Executable State (`GtosSpuState`)

Declared in `include/gtos_state.h` and transferred across every executable transition via SPU RAM at byte address `0x2000` (`src/BOOT/store_state.c`, `src/GTEND/gtos_state_load.c`, `src/GTEND/gtos_state_save.c`). Total size is fixed at `0xB3C0` (`46,016`) bytes on all three builds:

| Offset (JP) | Offset (US / EU) | Size | Field |
| --- | --- | ---: | --- |
| `+0x0000` | `+0x0000` | `4` B | `magic`: `0x47544F53` (`"GTOS"`) in Japan; `0x47546F73` (`"GTos"`) in USA/Europe |
| `+0x0004` | `+0x0004` | `0xB390` B (JP) / `0xB394` B (US/EU) | `data`: game progress, garage, records, options, and runtime handoff state (elapsed seconds at `+0x0040`, ending trigger flag at `+0x6BF4`, player pad bindings at `p1`/`p2`) |
| `+0xB394` | `+0xB398` | `4` B | `checksum`: upper 16 bits = rolling `sum = (sum + b) ^ (b << 8)` seeded at `0xAAAA`; lower 16 bits = CRC-16 (`0x11021`, seeded at `0x3770`) computed over bytes `0..checksum` (`src/BOOT/state_checksum.c`) |
| `+0xB398` | `+0xB39C` | `0x28` B (JP) / `0x24` B (US/EU) | `pad`: zero padding to `0xB3C0` bytes |

## Custom MDEC Bitstream Frame (`src/GTEND/mdec_decode_bitstream.c`)

`GTEND` decodes custom video frames into PlayStation MDEC RLE blocks using the GTE's `LZCS`/`LZCR` leading-zero count hardware registers (`mtc2 $30`, `mfc2 $31`):
- **Header (10 bytes, 5 `u16`s):**
  - `in_hdr[0..1]`: copied verbatim to `out[0..1]` (`out[0] << 2` gives the output byte budget padded with `0xFE00` end-of-block words).
  - `in_hdr[2..3]`: frame width and height in pixels; macroblock count is `((w + 15) >> 4) * ((h + 15) >> 4) * 6` (six 8×8 blocks per 16×16 macroblock).
  - `in_hdr[4]`: compressed byte length of the split DC coefficient buffer immediately following at `in_hdr + 5`.
- **DC stream:** Decompressed via the forward LZ77 helper (`src/GTEND/lzss_decompress.c`) into a stack buffer (`blocks * 2` bytes) stored planar as `blocks` high bytes followed by `blocks` low bytes.
- **AC stream:** Variable-length Huffman/escape codes following the DC payload, decoded using GTE `LZCS` into a 64-word-per-leading-zero lookup table, emitting `0xFE00` EOB markers and 16-bit escaped coefficients when `lz == 5`.

## The files

All three retail discs are single-track MODE2/2352 CD-ROMs with root volume ID `GRAN_TURISMO` and all files placed in the root directory (no subdirectories).

| File | Japan Size | USA Size | Europe Size | Role / Format Notes |
| --- | ---: | ---: | ---: | --- |
| `SYSTEM.CNF` | `68` B | `68` B | `68` B | PlayStation boot descriptor (`BOOT`, `TCB=4`, `EVENT=10`, `STACK=801fff00`). |
| `SCPS_100.45` / `SCUS_941.94` / `SCES_009.84` | `120,832` B | `141,312` B | `143,360` B | Packed `PSLZ` boot executable (`BOOT`). |
| `GTOS.EXE` | `389,120` B | `223,232` B | `225,280` B | Packed `PSLZ` system shell (`GTOS`). |
| `GTMENU.EXE` | `221,184` B | `253,952` B | `253,952` B | Packed `PSLZ` menus & dealerships (`GTMENU`). |
| `GTMAIN.EXE` | `348,160` B | `346,112` B | `346,112` B | Packed `PSLZ` race engine (`GTMAIN`). |
| `GTEND.EXE` | `81,920` B | `108,544` B | `108,544` B | Packed `PSLZ` ending & credits (`GTEND`). |
| `SYSTEM.DAT` | `14,568` B | `14,768` B | `14,832` B | `@(#)GTENV` system configuration / directory table. |
| `REPLAY.DAT` | `122,880` B | `122,880` B | `120,848` B | Built-in attract/demo replay data. |
| `CAR.DAT` | `16,046,080` B | `16,379,904` B | `16,379,904` B | Simulation car models, textures, and parameters. |
| `CARCADE.DAT` | `911,360` B | `919,552` B | `919,552` B | Arcade mode car data (identical SHA-256 on USA & Europe). |
| `CARINF.DAT` | `136,839` B | `135,319` B | `135,382` B | Car specification and catalogue metadata. |
| `COURSE.DAT` | `23,998,464` B | `23,969,792` B | `23,969,792` B | Race course geometry, textures, and track tables (identical SHA-256 on USA & Europe). |
| `BG.DAT` | `204,800` B | `204,800` B | `204,800` B | Sky/background assets (byte-identical across all 3 regions). |
| `GAMEMENU.DAT` | `281,247` B | `281,247` B | `281,247` B | In-game menu assets (byte-identical across all 3 regions). |
| `PITMENU.DAT` | `52,304` B | `42,165` B | `42,165` B | Pit-stop menu graphics (identical SHA-256 on USA & Europe). |
| `ARCADE.DAT` | `183,906` B | `241,272` B | `241,136` B | Arcade mode UI assets. |
| `ARCADE2.DAT` | `132,080` B | `197,658` B | `197,655` B | Secondary arcade UI assets. |
| `MENU_IMG.ARC` | `25,069,888` B | `121,237,504` B | `121,239,552` B | Menu and dealership image archive (nearly 5× larger in Western builds). |
| `MENU_RAW.ARC` | `521,584` B | `294,076` B | `294,076` B | Uncompressed menu resources (identical SHA-256 on USA & Europe). |
| `SOUND.DAT` | `13,469,696` B | `13,426,688` B | `13,426,688` B | SPU sound effect & engine sample banks (identical SHA-256 on USA & Europe). |
| `MUSIC.DAT` | `176,498,816` B | `182,787,328` B | `179,376,768` B | Interleaved CD-XA music streams (Form 2, `2,336`-byte payloads: `75,556` JP / `78,248` US / `76,788` EU sectors). |
| `STREAM.DAT` | `269,994,880` B | `270,006,560` B | `270,006,560` B | Mixed Form 1 / Form 2 FMV movie streams (`115,580` JP / `115,585` US & EU sectors; USA & Europe byte-identical). |
| `GAMEFONT.DAT` | — | `23,077` B | `23,077` B | Western externalized font glyphs (identical SHA-256 on USA & Europe). |
| `MESSAGES.DAT` | — | `135,168` B | `135,168` B | Western localized text strings (identical SHA-256 on USA & Europe). |
| `TITLE.DAT` | — | `326,984` B | `326,984` B | Western title screen assets (identical SHA-256 on USA & Europe). |
| `MEASURE.QA` | — | `27,648,000` B | `27,648,000` B | Outer-edge QA/padding file on Western discs (identical SHA-256 on USA & Europe). |

## Universal Archive Container (`@(#)GT-ARC`)

Used by `CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT`, verified from `src/GTMENU/cd_open_archive_header.c`, `src/GTMENU/cd_load_archive_entry.c`, `src/GTMENU/menu_img_open.c`, and `src/GTOS/carcade.h`:

### Header (16 Bytes) and Entry Table

| Offset | Size | Field | Description |
| ---: | ---: | --- | --- |
| `+0x00` | `12` B | `tag` | NUL-padded ASCII magic `"@(#)GT-ARC\0\0"`. |
| `+0x0C` | `2` B | `flags` | Bit `15` (`0x8000`) = entries are forward-LZ77 streams read via `cd_read_lz_stream`; `0` = raw sector-aligned entries read via `cd_read_sectors_sync`. |
| `+0x0E` | `2` B | `count` | Number of `ArchiveEntry` records (`header_bytes = count * 12 + 16`). |
| `+0x10` | `12 × count` | `entries[]` | Array of `{ u32 offset, u32 comp_size, u32 size }`. `offset` is relative to the archive's base LBA (`base_lba + offset / 2048` for uncompressed entries; `base_lba * 2048 + offset` byte offset for LZ entries). |

### Two-Level Nested `MENU_IMG.ARC` (North America & Europe)

In Japan (`25,069,888` B), `MENU_IMG.ARC` is a single flat `@(#)GT-ARC`. In North America (`121,237,504` B) and Europe (`121,239,552` B), `MENU_IMG.ARC` is a **nested archive of 5 localized sub-archives**: each outer `entries[lang_index].offset` gives the sector-aligned offset (`(offset >> 11) + base_lba`) of an inner `@(#)GT-ARC` header opened by a second `cd_open_archive_header` call (`src/GTMENU/menu_img_open.c`). String filenames are stored externally as a newline-delimited list inside `MENU_RAW.ARC` at `*(int *)(menu_raw + 0x1C)` (`src/GTMENU/resource_name_index.h`).

## System Environment File (`SYSTEM.DAT` / `@(#)GTENV`)

Loaded into a 16 KiB buffer (`g_system_dat_buf`) by `load_system_dat` / `system_dat_load` (`src/GTMENU/load_system_dat.c`, `src/GTMAIN/load_system_dat.c`, `src/GTEND/system_dat_load.c`). File sizes are `14,568` B (JP), `14,768` B (US), and `14,832` B (EU).

| Offset | Size | Field | Description |
| ---: | ---: | --- | --- |
| `+0x00` | `12` B | Magic & version | `"@(#)GTENV\0"` + version `u16` `0x0001`. |
| `+0x0C` | `10` B | `n0..n4` (`5 × s16`) | Record counts for the packed sub-tables (`+0x0E` `n1` = `carcode_count`, `src/GTMENU/system_dat.h`). |
| `+0x16` | `2` B | Padding | Alignment padding. |
| `+0x18` | `48` B | `p18..p44` (`12 × char *`) | Runtime pointer slots fixed up sequentially in place starting at 4-byte-aligned offset `0x48`: `p18` (`n0` byte records), `p1c` (`n0 × 16` B), `p20` (`n0` byte records), `p24` (`carcode_table`: `n1 × 6 + 32` B), `p28` (`n1` pair records), `p2c` (`n1` byte records), `p30` (`n2 × 2` B), `p34` (`n3` byte records), `p38` (`n3 × 8` B), `p3c` (`n3` byte records), `p40` (`n4 × 8` B, e.g. `STREAM.DAT` clip `(offset, sectors)` pairs), and `p44` (NUL-terminated `KEY=VALUE` environment strings queried by `crt_getenv`). |

## Car & Parts Database (`CARINF.DAT`)

Verified from `include/part_table.h`, `src/GTMENU/part_type.h`, `src/GTMENU/car_parts_value.c`, and `src/GTMENU/prepare_shop_part_preview.c`:

- **Database Header (`struct DbHdr`):** `16`-byte file header followed by up to `40` `DbEnt` directory entries (`12` bytes each, holding table byte offset at `+0x00`).
- **Sub-Table Header (`struct Tab` / `PartTableHeader`, `0x18` bytes):** `+0x0E` = `u16 count`, `+0x14` = `int stride`, followed at `+0x18` by 1-based fixed-stride rows.
- **Regional Stride Difference:** Tables `0x0F`–`0x23` (20 tuning part categories, skipping `0x13`) store `price` followed by `int tail[2]` or `int tail[3]`. Twelve categories (`0x12`, `0x14`, `0x16`, `0x17`, `0x18`, `0x1A`, `0x1D`, `0x1F`, `0x20`, `0x21`, `0x22`, `0x23`) are **4 bytes shorter per record** in North America and Europe (`int tail[2]` vs Japan's `int tail[3]`).

## Pre-Tokenized Binary HTML Pages (`*.HTM` in `MENU_IMG.ARC` / `MENU_RAW.ARC`)

Verified from `load_menu_page` (`src/GTMENU/load_menu_page.c`) and `parse_tag_*` (`src/GTMENU/parse_tag_anchor.c`..`read_page_string.c`):

- **Header:** `0x10`-byte binary header skipped before token parsing (`p += 0x10`).
- **Token Stream:** Terminated by `0x00`. Each opcode byte encodes `closing = (byte & 0x80) != 0` and `tag_id = byte & 0x7F` (23 HTML tags: `0x01` `<A>`, `0x05` `<AREA>`, `0x09` `<BASEFONT>`, `0x0D` `<BODY>`, `0x0E` `<BR>`, `0x0F` `<CAPTION>`, `0x17` `<DIV>`, `0x18` `<DL>`, `0x1B` `<FONT>`, `0x1C` `<H*>`, `0x1E` `<FRAMESET>`, `0x27` `<HR>`, `0x29` `<IMG>`, `0x2F` `<MAP>`, `0x33` `<OL>`, `0x34` skip-byte, `0x35` `<P>`, `0x3A` `<LI>`, `0x40` `<TABLE>`, `0x41` `<TD>`, `0x44` `<TH>`, `0x46` `<TR>`, `0x49` `<UL>`). Opcode `0x42` introduces a length-prefixed inline text string (`read_page_string`).
- **Tag Payloads:** Opening tags carry an 8-bit or 16-bit attribute presence bitmask followed by only the present attributes (little-endian `s16`, 24-bit RGB `read_u24_le`, or length-prefixed strings). `<AREA>` (`0x05`) encodes `u8 shape` (`1` = `AREA_RECT` with 4 `s16`s `left, top, right, bottom`; `2` = `AREA_CIRCLE` with 3 `s16`s `cx, cy, radius`), an unused `s16`, and its `href` string.

## Car Assets (`CAR.DAT`), Course Header (`COURSE.DAT`), and Movie Sectors (`STREAM.DAT`)

- **`CAR.DAT` Entry Pairs (`src/GTMENU/load_car_slots.c`, `car_file_set_base.c`):** Inside its `@(#)GT-ARC` container, each car occupies two consecutive entries: `2 * (id + car_file_base)` holds `CarTexFile` (32-byte header, two 32-byte metadata blocks `blk0`/`blk1`, raw pixel data at `+0x60`, and consecutive `0x200`-byte CLUT palettes starting at `+0x8060`, one per paint color), and `2 * (id + car_file_base) + 1` holds the 3D car body/wheel/shadow geometry. `car_file_base` is `0` for stock cars and `carcode_count` for Racing Modification bodies.
- **`COURSE.DAT` Header (`CourseData`, `src/GTMAIN/course_data.h`, `course_data.c`):** Fixed up in place by `course_set_pointers`: `+0x10` `nodes` (`TrackNodes`), `+0x14` `models` (`ModelTable`), `+0x18` `camera_events` (`CameraEventList`), `+0x1C` `gap_point_count`, `+0x20` `gap_points[8]`, `+0x40` `grid_origin[3]`, `+0x4C` `grid_angle` (`4096` = 360°), `+0x50` `grid_pos[16][3]`, and `+0x110` `objects[33]` (first 32 visibility-masked, index 32 always drawn).
- **`STREAM.DAT` Video Sectors (`MovieSectorHeader`, `src/GTOS/movie_ring_push_sector.c`):** Each Form 2 video sector contains an 8-byte XA subheader, a 32-byte `MovieSectorHeader` (`u16 magic = 0x0160`, `u16 type = 0x5349` `"IS"`, `u16 sector`, `u16 sectors`, `u32 frame`, `u32 unk_0c`, `u32 last_frame` masked with `0x3FFFFFFF`, `u32 unk_14[3]`), and `504` words (`2,016` B) of custom MDEC frame data.

## Memory Card Save, Setting, and Replay Formats

- **Directory Frame (`McDirFrame`, `include/mc_dir_frame.h`):** Sectors `1..15` describe blocks `1..15` (`state = 0x51` for a file's initial block, `int size`, `short next` chain ending at `-1`, `char name[22]`).
- **Regional Save Filenames:** Game data (5 blocks): `BISCPS-10045GT` (JP) / `BASCUS-94194GT` (US) / `BESCES-00984GT` (EU), EDC over `0x6BA4` bytes (`src/GTOS/game_data_unpack.c`). Car settings (2 blocks): `*CS`. Replays / ghosts (`1+` blocks): `*RT`.
- **Car Settings File (`struct SettingData`, `include/setting.h`):** Total `0x3864` (`14,436`) bytes: `0x200`-byte PlayStation `SC` header/icon + `120` × `116`-byte `SettingEntry` (`char name[18]`, `char data[96]`, `short used`) + `4`-byte `edc` (`calc_edc` over `0x3860` bytes, `src/GTOS/setting_update_edc.c`).
- **Replay Input Stream (`struct InputStream`, `src/GTMAIN/input_stream.h`):** Run-length encoded per-frame controller stream. Each run starts with a header byte whose bits `3..6` flag which of `{ pad_flags, buttons, steer, pedals }` follow (with `pedals` packing 4-bit throttle in the low nibble and 4-bit brake in the high nibble); bit `7` indicates a 1-to-4-byte extended repeat count shifted left by 3 and ORed with bits `0..2`.

## Scope Notes

All fifteen retail executables are 100% matched and relinked, so the container headers, directory structures, archive loaders, save/setting layouts, and decompression bitstreams above are verified directly from source. Granular sub-record schemas for individual audio banks (`SOUND.DAT`), static artwork archives (`BG.DAT`, `GAMEMENU.DAT`, `PITMENU.DAT`, `TITLE.DAT`), and externalized localization tables (`GAMEFONT.DAT`, `MESSAGES.DAT`) remain summarized at the container level above.
