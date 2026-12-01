# Build Identities

Gran Turismo ships as three regional PlayStation releases — Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`) — each carrying five executables (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND`) on a single MODE2/2352 CD-ROM data track with ISO 9660 volume ID `GRAN_TURISMO`.

Every executable on disc is wrapped in the self-extracting `PSLZ` backward LZ77 packer ([formats.md](formats.md#self-extracting-executable-wrapper-pslz)) and matched in its unpacked PS-X EXE form at load address `0x80010000`. All checksums below are SHA-256.

## Retail Disc Images (MODE2/2352)

| Build | Region | Serial | Display | ISO Files | `.bin` Size | `.bin` SHA-256 | `.cue` SHA-256 |
| --- | --- | --- | --- | ---: | ---: | --- | --- |
| `japan` | NTSC-J | `SCPS-10045` | NTSC 60 Hz | 22 | `544,495,056` B | `65aad165c52762d12e7747dfb0905d8005a85ac67fb468847d6ca6d8b4ee3f1c` | `cf64c6297b330cbb628890d60e8bbd13e8f87affc022a16cd8b157b7726de7d4` |
| `usa` | NTSC-U/C | `SCUS-94194` | NTSC 60 Hz | 26 | `693,668,304` B | `816beabc9e8f694510fb3bbb6ea80a68546dc1273fc5d9f3da6f7600d66c2206` | `5819dc053bd61fa3b6e79026955ff91e58509599cab0197515de55f2c71dc63b` |
| `europe` | PAL (En/Fr/De/Es/It) | `SCES-00984` | PAL 50 Hz | 26 | `690,241,440` B | `b742901316226f059543589747668616a9279ab408f515c382e934c7f8c540fc` | `156e9232dd4256728e1f1d901a524d4598d81783ced5d01bb8c5db85fa74e566` |

## Unpacked Executables (Matched & Relinked Images)

Unpacked file sizes include the 2,048-byte (`0x800`) PS-X EXE header. Every executable enters at `0x80010000` (`src/start.c`).

| Build | Program | Disc File | Unpacked Size | Unpacked SHA-256 |
| --- | --- | --- | ---: | --- |
| `japan` | `BOOT` | `SCPS_100.45` | `145,408` B | `f55df9ca94c8d1e14fe1e32d6c0cb2cc3f7c71309992a66e682a717489c57ea5` |
| `japan` | `GTOS` | `GTOS.EXE` | `522,240` B | `c1ce5959a3538910addaf49fd1ab283c4e1b5b6489021ac12f0d4c2463a904fb` |
| `japan` | `GTMENU` | `GTMENU.EXE` | `393,216` B | `95845a088cfdee00691b4b311a3ba6ad4a2b4cca7139293c9af4e32ef7f9c505` |
| `japan` | `GTMAIN` | `GTMAIN.EXE` | `636,928` B | `8a7f3a90fa13d1afb4a040d5fdb3c2e49dfb54a507189e17b2f0f6e0d4800c8c` |
| `japan` | `GTEND` | `GTEND.EXE` | `139,264` B | `50a50f66f0e0759cfb20d9b08c05af3463013117b70bca225d8655e9467aa6be` |
| `usa` | `BOOT_US` | `SCUS_941.94` | `165,888` B | `8e6da08572a4d24eb9b030bf5e086c54d38a0ec2bf7fad0e5dbf1b3eeaf2a416` |
| `usa` | `GTOS_US` | `GTOS.EXE` | `417,792` B | `0dad20d8091002d532b3ea645dfcad4f6da5cd6105cc49cca1fba17a923bcbe1` |
| `usa` | `GTMENU_US` | `GTMENU.EXE` | `450,560` B | `f6be1c68f1d59b93d2f8e53e067585e857c8d3a2a2d03fe604ebad270c5be2ee` |
| `usa` | `GTMAIN_US` | `GTMAIN.EXE` | `673,792` B | `ee33d00e13422ef3daed201d2e17e9e635e71b3181827932841b696da4b3e535` |
| `usa` | `GTEND_US` | `GTEND.EXE` | `208,896` B | `8f92fb7c17ace4e3024f9abdd5a1b72dd7da22a47f98206c18a777494351e3df` |
| `europe` | `BOOT_EU` | `SCES_009.84` | `167,936` B | `1a901301c1fdd136834d2844d978c363f14f17d6f3e090c1b1595c76c666f1ed` |
| `europe` | `GTOS_EU` | `GTOS.EXE` | `419,840` B | `47b1424db54e552dc0a669b8b2f58825c2ce2c13cef537e6ae88a84d25cec085` |
| `europe` | `GTMENU_EU` | `GTMENU.EXE` | `450,560` B | `6d3e773655eb5912098ef18b5aa0622f33a025ebd0e5a654fd31d011c1cf9406` |
| `europe` | `GTMAIN_EU` | `GTMAIN.EXE` | `671,744` B | `ca964e95a1dda8e4f8826919b572da28c0d76078a333d378d3c5a646ab29267e` |
| `europe` | `GTEND_EU` | `GTEND.EXE` | `208,896` B | `e53b289eb1e413bcb886f9eaafc40ab8b3a939dca1bc0d9c0db8a4c2e80506f6` |

## Packed Executables on Disc (`PSLZ`)

Each packed file below unpacks to the matching image above, and repacks to the identical SHA-256 below using the verified `PSLZ` encoder parameters ([findings.md](findings.md#self-extracting-pslz-executable-packer)).

| Build | Program | Disc File | Packed Size | Packed SHA-256 |
| --- | --- | --- | ---: | --- |
| `japan` | `BOOT` | `SCPS_100.45` | `120,832` B | `ed71e02b4841c06d7c72c9bb873bbb3e2b3d175cf5a59aece3cdd75423c7e981` |
| `japan` | `GTOS` | `GTOS.EXE` | `389,120` B | `309a1e4d2675923bac99779632f03d3e12fa19d2447cc353dca5b6d1ba3f767e` |
| `japan` | `GTMENU` | `GTMENU.EXE` | `221,184` B | `55250f8554d1011f1fb6d40f98133546aba6abad0670a8db34a9c8240a097056` |
| `japan` | `GTMAIN` | `GTMAIN.EXE` | `348,160` B | `dc6bb7e1a329c599164134511c6e7c15dcef9f7deed113c3d08226b6feac0fe9` |
| `japan` | `GTEND` | `GTEND.EXE` | `81,920` B | `3faaacd52d6b0a5a18fa68aca21fecb8d6215e393931030bec687cfe54857aab` |
| `usa` | `BOOT_US` | `SCUS_941.94` | `141,312` B | `1d92d1c0e8e2984623f87c17d320da472cb6ef208777ecb54f4e56622717f708` |
| `usa` | `GTOS_US` | `GTOS.EXE` | `223,232` B | `99f253a196a96e66ae3173f5163ed2c94950e71637d75d96b0054116cd396a78` |
| `usa` | `GTMENU_US` | `GTMENU.EXE` | `253,952` B | `e4fb4fe9d7a2a82d98b23bd3d94217f11534505e515a3ba48c45216139473bfd` |
| `usa` | `GTMAIN_US` | `GTMAIN.EXE` | `346,112` B | `feaf9f526376802ef80261b6ee2f2ba101bab47f432eefa80a78978758539e49` |
| `usa` | `GTEND_US` | `GTEND.EXE` | `108,544` B | `c72e5e48c65a2927443b243e2992720d4506d6c3cb63a2aa70753cfd239c0b1d` |
| `europe` | `BOOT_EU` | `SCES_009.84` | `143,360` B | `03cc00923855b3c7b3bf0d83cb13b413a2d2560d26ebf06cf358df49a1fc5412` |
| `europe` | `GTOS_EU` | `GTOS.EXE` | `225,280` B | `200991e0e9e40d1951280aace74c07e842fc9f9c63cb2b596d677954ebeadb0e` |
| `europe` | `GTMENU_EU` | `GTMENU.EXE` | `253,952` B | `0e46b50def733eaa813c4a9c608747f39583e5d6f0f69deb08e36defc120294e` |
| `europe` | `GTMAIN_EU` | `GTMAIN.EXE` | `346,112` B | `13bb7a7313b2b9e97969944bef1c08dc3044505743685e7b3204dc5dbf31a1ad` |
| `europe` | `GTEND_EU` | `GTEND.EXE` | `108,544` B | `ffae02a66a2675cdf019795ce70164329bb91f6e6dc5ed8170c27dd50d21df11` |

## Runtime Library Archives

| Archive | Release | Used By | SHA-256 |
| --- | --- | --- | --- |
| `LIBAPI.LIB` | `4.1` | `japan` | `1b4bd32150318374aac66b3e4f91b86e446d80d1e96faa2314c2a8740da8b177` |
| `LIBAPI.LIB` | `4.2` | `usa`, `europe` | `88294cd8eb6f0b623e8847628e375250411da5b36d67bca178b0d274d76928c5` |
| `LIBC.LIB` | `3.7` | `japan` | `e6d55abe3c18e9d8ff370de441c84f33ecf5561d0295c80cab2f9b35a69e50b6` |
| `LIBC.LIB` | `4.2` | `usa`, `europe` | `3bd3df2540c680f3d77c60d0776be4823b6cc5900b86f738cac3356db76d99ee` |
| `LIBCARD.A` | `3.7-unix` (NEWS ECOFF) | `japan` | `346ab99e8ee3d8edfed1fc87f23723419fdf5f97f9b07a651ba8ac49b182e033` |
| `LIBCARD.LIB` | `4.2` | `usa`, `europe` | `586bfe57469f7ee4c6e797e5354f7476c5b8064ad4c55d06efeb94b3d9b917a8` |
| `LIBCD.A` | `3.7-unix` (NEWS ECOFF) | `japan` | `bf610269cc0492230d596815a312d6d4f3583cf19909816610ea2c01515a2490` |
| `LIBCD.LIB` | `4.2` | `usa`, `europe` | `0d0c3383803020424fc3e93117dca78394f2ec7e64df9612dc0c98e681cfe19c` |
| `LIBETC.A` | `3.7-unix` (NEWS ECOFF) | `japan` | `dd7cee27a9482003c7349a5fd2fdf43521878711b358c950ba6175621434521e` |
| `LIBETC.LIB` | `4.2` | `usa`, `europe` | `20831ac772600989a7b8449529743bfb96dcffc0d15a7c43ce4071b97c8670b1` |
| `LIBGPU.LIB` | `4.2` (`P00`/`P01`) | `japan` (except `GTEND`), `usa`, `europe` | `fa3bcaa78424be2b736be440f9ac26f5aa7dfc5344e7c0087ae5f5ff5c6a6eff` |
| `LIBGTE.LIB` | `3.7` | `japan` | `9b7f5910c475a5af1ef03e4a2cd2daa4f241955f0c8ad961841530c9f518e461` |
| `LIBGTE.LIB` | `4.2` | `usa`, `europe` | `b5e381e3eb8c5367ae527783e1cdb277eed39fc3bde8ee0a6f7fbcdd0500e53b` |
| `LIBPAD.LIB` | `4.2-patches` | `usa`, `europe` | `eb41454b3678fdeee1065ff2c892882cdeadd1d04c9d8ad0c7a7c8ba41012fc4` |
| `LIBPRESS.A` | `3.7-unix` (NEWS ECOFF) | `japan` | `cf06c00d2d3ac4819de7bdf799489da940b56e8bdcfbad273b41aa559be54ff8` |
| `LIBPRESS.LIB` | `4.2` | `usa`, `europe` | `318ecc3ce69cebdc934434335f7ad77f1763999b00270b8c1ea9f1f7dec792b4` |
| `LIBSND.LIB` | `3.7` (`VM_VIB` only) | `GTEND` (all 3 builds) | `b3d8794a9bdad6af423032bbaeded4d32a919b9141cae264ed4506af60ea521b` |
| `LIBSPU.LIB` | `4.2` | `japan`, `usa`, `europe` | `e5d0cbaf1de8b21850a1952ec5f8506617c64ff9552a09deee48567981fd9dbb` |

Exceptions with no matching retail SDK archive:
- **Custom 4-entry `LIBGPU:SYS` (`src/lib/gpu/sys.c`):** Linked in 14 of 15 executables (all except Japan `GTEND`, which links 3.7 Unix `sys.c` v1.129 with a 64-entry queue in `src/lib/gpu/sys_37.c`, `ext_37.c`, and `prim_37.c`).
- **Pre-4.2 Japanese `LIBPAD` (`src/lib/libpad/padmain.c`, `padcmd.c`, `padif.c`, `padentry.c`, `padportd.c`, `padseqd.c`, `waitrc2.c`):** Linked in all 5 Japanese executables (stamp `0x1a0c7350` / `0x1041ac0a`).
