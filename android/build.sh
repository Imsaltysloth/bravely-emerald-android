#!/bin/bash
# Builds the Android APK (arm64). Needs: the Android SDK + NDK, android/setup_deps.sh already run,
# the host tools (make -f make_tools.mk; make -f vita/assets.mk -j8) and the assets from
# tools/fetch_assets.sh (they come from YOUR Pokemon Emerald ROM; the APK that results contains
# game data and is for your own device only: do not share it).
# usage: android/build.sh   (env: ANDROID_HOME, NDK, ANDROID_EXT)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
export ANDROID_HOME="${ANDROID_HOME:-/opt/android}"
export NDK="${NDK:-$ANDROID_HOME/ndk/26.3.11579264}"
export ANDROID_EXT="${ANDROID_EXT:-$HOME/ext}"
BT="$ANDROID_HOME/build-tools/34.0.0"
JAR="$ANDROID_HOME/platforms/android-34/android.jar"
B="$ROOT/build-android"
SDLJAVA="$ANDROID_EXT/SDL/android-project/app/src/main/java"
TOOLBIN="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin"

cmake -G Ninja -S "$ROOT" -B "$B" -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 -DCMAKE_BUILD_TYPE=Release \
      -DANDROID_PORT=ON -DANDROID_EXT="$ANDROID_EXT"
cmake --build "$B"

A="$B/apk"; rm -rf "$A"; mkdir -p "$A/stage/lib/arm64-v8a" "$A/stage/assets" "$A/classes" "$A/res"
# native libraries (stripped)
for l in "$B/libmain.so" "$B/liblauncher.so" "$ANDROID_EXT/sdl-install/lib/libSDL2.so"; do
    "$TOOLBIN/llvm-strip" --strip-unneeded -o "$A/stage/lib/arm64-v8a/$(basename "$l")" "$l"
done
# game files: app0/ plus the index the first start copies from
for d in voxel ui ui2 followers; do
    [ -d "$ROOT/assets/$d" ] && { mkdir -p "$A/stage/assets/app0"; cp -r "$ROOT/assets/$d" "$A/stage/assets/app0/$d"; }
done
cp "$ROOT/android/settings_seed.txt" "$A/stage/assets/settings_seed.txt"
( cd "$A/stage/assets" && { echo settings_seed.txt; find app0 -type f | sort; } > assets_index.txt )
# icon
python3 "$ROOT/android/make_icon.py" "$A/res"
"$BT/aapt2" compile --dir "$A/res" -o "$A/res.zip"
"$BT/aapt2" link -o "$A/base.apk" -I "$JAR" --manifest "$ROOT/android/AndroidManifest.xml" \
      --min-sdk-version 29 --target-sdk-version 34 "$A/res.zip"
# Java: SDL's activity classes plus ours
javac --release 8 -g -nowarn -cp "$JAR" -d "$A/classes" \
      "$SDLJAVA"/org/libsdl/app/*.java "$ROOT"/android/java/org/bravely/emerald/*.java 2>&1 | grep -v "^Note:\|warning" || true
# (the d8 in build-tools 34 crashes on JDK 21 with inner classes; the newer R8 jar from setup_deps.sh works)
java -cp "$ANDROID_EXT/r8.jar" com.android.tools.r8.D8 --release --min-api 29 --lib "$JAR" --output "$A/stage" $(find "$A/classes" -name '*.class')
cp "$A/base.apk" "$A/unsigned.apk"
( cd "$A/stage" && zip -qr "$A/unsigned.apk" classes.dex lib assets )
"$BT/zipalign" -f -p 4 "$A/unsigned.apk" "$A/aligned.apk"
KS="$ROOT/android/debug.keystore"
[ -f "$KS" ] || keytool -genkeypair -keystore "$KS" -storepass android -keypass android -alias debug \
      -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Bravely Emerald test build" >/dev/null 2>&1
"$BT/apksigner" sign --ks "$KS" --ks-pass pass:android --out "$B/BravelyEmerald-arm64.apk" "$A/aligned.apk"
ls -la "$B/BravelyEmerald-arm64.apk"
