# Names

Gran Turismo's fifteen retail executables are stripped PlayStation binaries that carry no symbol table for the game's own code or data. Every identifier in this repository falls into one of three categories:

1. **Sony Runtime Library names,** preserved directly from Sony's object archives (`3.7`, `3.7-unix` NEWS ECOFF, `4.1`, `4.2`, and `4.2-patches`) and official kit headers (`DRAWENV`, `POLY_FT4`, `CdlModeStream`, `SpuWrite`, `PadInitDirect`, and static library symbols such as `Result`, `Com`, `dma_callbacks`).
2. **Evidence-backed strings and structures** carried inside the retail binaries themselves — for example `"@(#)GT-ZIP"`, `"@(#)GTENV"`, `"PSLZ"`, `"GTOS"` / `"GTos"`, file names (`"gtos.exe"`, `"gtmenu.exe"`, `"gtmain.exe"`, `"gtend.exe"`, `"system.dat"`), and Sony library `$Id:` strings (`sys.c,v 1.135`, `bios.c,v 1.80`, `intr.c,v 1.74`).
3. **Descriptive names chosen here.** Routines, globals, and structures understood from their implementation carry descriptive names reflecting their observed behaviour without claiming to be Polyphony Digital's original spelling. Every game routine and data symbol across the fifteen executables carries a descriptive name (using program suffixes only where two executables share an address in a common link namespace).

## Linker Order and `COMMON` Symbols

Unlike SN Systems' `PSYLINK` (whose 512-bucket additive hash directly constrains global names), Gran Turismo's binaries follow GNU `ld`'s MIPS ECOFF layout:

- Each uninitialized global (`COMMON`) is placed in the 16-byte-aligned `COMMON` block of the first object file that declares it.
- Within a single object file's `COMMON` block, symbols are emitted in the walk order of BFD's 32-bit `unsigned long` hash table (4,051 buckets).

Across all fifteen relinked executables, every `COMMON` symbol lies at its exact original address (for example `BOOT`: `51`/`40`/`40` exact; `GTEND`: `75`/`64`/`64` exact). Where a common's placement depends on the BFD hash bucket rather than source declaration order alone, no original author spelling is invented to explain it; any retained placeholder or ordering constraint is recorded explicitly rather than disguised as an author name.

## Runtime Library Provenance

Modules under `src/lib/` take their exported and static symbol names from the exact Sony archive release each build links ([build-identities.md](build-identities.md)):

- **North America & Europe:** Runtime Library `4.2` plus `4.2-patches` `LIBPAD.LIB` (and `3.7` `LIBSND:VM_VIB` in `GTEND`).
- **Japan:** Runtime Library `3.7` (`LIBC`, `LIBGTE`, `GTEND` `LIBSND:VM_VIB`), `3.7-unix` NEWS ECOFF (`LIBCARD`, `LIBCD`, `LIBETC`, `LIBPRESS`), `4.1` (`LIBAPI`), and `4.2` (`LIBSPU`, `LIBGPU:P00`/`P01`).
- **Unarchived library exceptions:** Japan's pre-4.2 `LIBPAD` (`src/lib/libpad/`) and the custom 4-entry-queue `LIBGPU:SYS` (`src/lib/gpu/sys.c`, `$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $`) keep Sony's public API spellings and static names from the adjacent `4.1`/`4.2` library objects; internal helper names or types absent from kit headers are descriptive.

## Conventions of the Descriptive Names

Descriptive names across the tree follow four rules:

- **Records and headers:** `PascalCase` structs reflecting the game's domain (`GtosSpuState`, `RaceCtrl`, `CourseLineTbl`, `MenuList`, `MenuCommand`, `OtPool`, `MemoryCardState`, `TextureSprite`); shared headers live in `include/` and program-local headers beside their units under `src/<PROGRAM>/`.
- **Constants and macros:** `UPPER_SNAKE_CASE` (`GTOS_STATE_MAGIC`, `GTOS_STATE_FRAME_RATE`, `GTE_RTPT`, `ADD_PRIM`, `FMUL`).
- **No speculative domain jargon:** Unknown struct fields keep offset names (`unk_2b`, `f6bc`, `pad_04`) until callers prove their meaning. External archive containers whose interior schemas are not yet documented field by field remain identified by their ISO 9660 filenames and verified magic tags.
- **Single-tree regional consistency:** A routine present across Japan, North America, and Europe keeps one name across all three builds even when its virtual address shifts between regions.
