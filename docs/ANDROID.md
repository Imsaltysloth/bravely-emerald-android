# Android port (arm64) - status and design

Target: AYN Odin 3 (Snapdragon 8 Elite, Android 15). The Snapdragon 8 Gen 3 / 8 Elite generation has no
32-bit support, so the game is a real 64-bit port (docs/PORT64.md), not the 32-bit Deck build.

**Status: builds and packages, NOT yet run on a device.** Everything below was built and checked on a
Linux workstation; nothing has been executed on Android hardware yet. Expect to debug the first launch.

## What was built

| Piece | Where | Notes |
|---|---|---|
| Game library `libmain.so` | `CMakeLists.txt` (`-DANDROID_PORT=ON`) | NDK clang, arm64, `-fPIC`. Game data (ROM-derived) is compiled into it, as in the Deck build. |
| Low-address loader | `android/launcher/launcher.c`, `android/java/.../MainActivity.java` | Loads `libmain.so` into a reserved range below 4 GB with `android_dlopen_ext(ANDROID_DLEXT_RESERVED_ADDRESS)`. |
| Script address patching | `asm/macros/ptr.inc` (`ptr32`), `src/platform/port64_patch.c` | Script bytecode holds 4-byte addresses. A 64-bit shared library cannot link those, so each is written at startup from a table (about 27k entries). Needs the library to be below 4 GB, hence the loader. |
| OpenGL | gl4es (`android/setup_deps.sh`, patch `android/gl4es-es3-core.patch`) | The renderer uses fixed-function desktop GL 2.1 plus GLSL 1.20 shaders. gl4es translates them to OpenGL ES 2.0 on a context created by SDL. `deck_video.c` starts it. |
| Activity / SDL | SDL 2.30.8 Java classes + `MainActivity` | Landscape, fullscreen. |
| Files | `src/platform/android/android_platform.c` | First start copies `assets/app0/*` from the APK to the app's external files folder, `chdir`s there, redirects stderr to logcat. Saves live in `userdata/` there. |
| APK | `android/build.sh` | aapt2 + javac + R8 + apksigner (no Gradle). Signed with a throwaway debug key. |

## Build

    NDK=/opt/android/ndk/26.3.11579264 ANDROID_EXT=$HOME/ext android/setup_deps.sh   # once: SDL2, gl4es, R8
    # host tools and ROM-derived assets first (docs/BUILD.md, tools/fetch_assets.sh)
    ANDROID_EXT=$HOME/ext android/build.sh        # -> build-android/BravelyEmerald-arm64.apk

## Legal note

`libmain.so` contains graphics, audio and data converted from your own Pokemon Emerald ROM. The APK is
therefore for your own device only. Do not share or publish it, and never commit it. The repository only
holds source.

## What was tested (on Linux x86-64, not Android)

- The same 64-bit game code, with the new script patching, plays: intro, Littleroot, battle, save, load.
- Every malloc forced to a high address (`MALLOC_MMAP_THRESHOLD_=0`): no crash, so 32-bit truncation of heap pointers is not hit in those paths.
- `-DLINUX64=ON -DGL4ES_TEST=ON`: runs through gl4es instead of the system OpenGL. All shaders link and the battle and overworld scenes render. The Linux test cannot get a real OpenGL ES context (SDL gives desktop GL there), so GLES-only behaviour is unverified. Known issue found with it: gl4es did not detect depth textures on a context without `GL_OES_depth_texture` in its list, which turns the depth-based effects (tilt-shift, ambient occlusion) off or wrong. `gl4es-es3-core.patch` makes it accept depth textures on ES 3.x contexts, which is what Adreno returns.

## Not done / known risks

- No on-device run. Likely first problems: the low-address reservation (`launcher.c` logs the reason to logcat, tag `BravelyEmerald`), gl4es on the Adreno driver, performance (software-translated fixed-function GL; the 3D voxel mode is heavy).
- No touch controls. The Odin 3's built-in gamepad works through SDL's game controller API.
- Only arm64-v8a.
- The 1000 or so pointer-to-integer casts in the game code have not been audited; testing relies on the low-4 GB layout.

## Performance and power options

The game simulates at a fixed 60 Hz, and its render modes are 30 or 60 fps (Options, World tab, "Target framerate"). There is no 120 fps mode.
Optional file `Android/data/org.bravely.emerald/files/performance.txt` (read at start-up):

    refresh=60     panel refresh rate while playing (default 60; 0 leaves the panel alone)
    scale=1.0      render size as a fraction of the screen, 0.5 to 1.0 (0.667 = 720p on a 1080p panel)
    sustained=1    Android sustained-performance mode (default on)

## Autosave (Android)

The game saves by itself while you are idle in the overworld, and when the app is sent to the background.
Setting in `performance.txt`: `autosave=3` (minutes between saves; `autosave=0` turns the timed save off).
It saves only when it is safe: not in a battle, menu, text box or script, not mid-step, not in the Battle Pyramid,
Battle Pike, Trainer Hill or a link room. It never replaces a different existing save (only a manual save can),
and it keeps the previous file as `pokeemerald.sav.bak` next to the save.

## Music during fast forward

Options > General > "FF MUSIC SPEED": NORMAL (default) keeps the music at its usual speed while fast forward is on, FAST lets it speed up with the game (the old behaviour). It works by running the game's sound engine at 60 steps per real second instead of once per game frame. Jingles (item fanfares and similar) therefore take their normal length even while fast forwarding; choose FAST if you would rather skip through them.

## Extra buttons (triggers, stick clicks, back buttons)

Options > Button remapping now offers L2, R2, L3, R3 and BACK 1-4 as well as the face and shoulder buttons.
BACK 1-4 are SDL's paddle buttons, and any raw gamepad buttons that SDL's mapping ignores (many handhelds report
their back buttons that way) fill the BACK slots in order. debug.log lists them at start-up ("[INPUT] pad ...") and logs
a line when one is pressed, which is how to tell which BACK number a physical button got.
