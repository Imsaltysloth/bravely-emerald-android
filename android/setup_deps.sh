#!/bin/bash
# Builds the Android dependencies (SDL2, gl4es) into $ANDROID_EXT (default ~/ext).
# Needs the Android NDK ($NDK) and cmake + ninja.
set -euo pipefail
EXT="${ANDROID_EXT:-$HOME/ext}"
NDK="${NDK:?set NDK to the Android NDK folder}"
mkdir -p "$EXT"; cd "$EXT"
[ -d SDL ]   || git clone -q --depth 1 --branch release-2.30.8 https://github.com/libsdl-org/SDL.git SDL
[ -d gl4es ] || git clone -q --depth 1 https://github.com/ptitSeb/gl4es.git gl4es
[ -f r8.jar ] || curl -sSL -o r8.jar https://dl.google.com/dl/android/maven2/com/android/tools/r8/8.5.35/r8-8.5.35.jar
TC="-DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 -DCMAKE_BUILD_TYPE=Release"
cmake -G Ninja -S SDL -B build-sdl $TC -DSDL_STATIC=OFF -DSDL_SHARED=ON -DSDL_TEST=OFF
cmake --build build-sdl && cmake --install build-sdl --prefix sdl-install
# gl4es: one static library; the GLES context comes from SDL (NOEGL), started from deck_video.c
cmake -G Ninja -S gl4es -B build-gl4es $TC -DANDROID=ON -DNOX11=ON -DNOEGL=ON -DSTATICLIB=ON \
      -DNO_LOADER=ON -DNO_INIT_CONSTRUCTOR=ON -DUSE_ANDROID_LOG=ON -DCMAKE_POSITION_INDEPENDENT_CODE=ON
cmake --build build-gl4es
ls gl4es/lib/libGL.a sdl-install/lib/libSDL2.so
