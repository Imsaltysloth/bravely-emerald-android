# 64-bit / Android port: status

Goal: run Bravely Emerald natively on 64-bit-only Android handhelds (target: AYN Odin 3, Snapdragon 8 Elite,
1080p 120 Hz). The existing builds are 32-bit because the game data uses 4-byte pointers.

## Build mode
`cmake -S . -B build64 -G Ninja -DLINUX64=ON && ninja -C build64`
Needs `libsdl2-dev libsdl2-image-dev libgl-dev`. Non-PIE link, so code and data stay in the low 4 GB
(lets 4-byte `.int symbol` script pointers work for now; Android cannot do this, see below).

## First measurements (compile only, nothing run yet)
- 636 of 1387 build steps compile; only two source files fail:
  - `src/save.c`: `SaveBlock1` no longer fits its flash slot (pointer fields grew), so the save format changes.
  - `src/tileset_anims.c`: 32 pointer-to-integer casts inside constant initialisers.
- About 1000 distinct pointer/integer cast warnings in the game code. Worst files: battle_script_commands.c (132),
  battle_interface.c (110), contest_ai.c (100), battle_ai_script_commands.c (81), battle_bg.c (77).
- Not yet linked, so data-layout problems are not measured: asm data tables (map headers, events, songs) are
  assembled with 4-byte pointers while the C structs that read them now expect 8.

## Known hard parts
1. Asm data vs C structs: every pointer field in asm-emitted tables (mapjson output, song data, scripts tables)
   must become 8 bytes with matching alignment padding.
2. Script bytecode embeds 4-byte addresses (`.int`, read by `ScriptReadWord`). On Android code/data cannot be
   forced below 4 GB, so these need an indirection (index or table) instead.
3. Save format: structs holding pointers change size.
4. Graphics: fixed-function OpenGL must go through gl4es (or equivalent) on Android's OpenGL ES.
