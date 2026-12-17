#!/bin/bash
# 64-bit Linux test run (headless): tools/linux64/run_test.sh <autoplay.txt> <seconds> <outdir> [VAR=value ...]
# Runs build64/dist/pokeemerald under Xvfb (software GL, dummy audio) with the autoplay script, takes in-engine
# screenshots (shot_*.png), and prints a gdb backtrace if the game crashes. Needs xvfb, gdb, mesa.
script="$(readlink -f "$1")"; secs="$2"; out="$(readlink -f "$3")"; shift 3
root="$(cd "$(dirname "$0")/../.." && pwd)"; B="${BUILD_DIR:-build64}"; dist="$root/$B/dist"; test="$root/$B/dist-test"
[ -f "$script" ] && [ -n "$secs" ] && [ -n "$out" ] || { echo "usage: $0 <script> <seconds> <outdir> [VAR=value ...]"; exit 1; }
[ -n "$KEEP_TEST" ] || { rm -rf "$test"; cp -a "$dist" "$test"; }; mkdir -p "$out"
shots="$(( (secs / 3) * 1000 )):$out/shot_mid.png,$(( (secs - 6) * 1000 )):$out/shot_end.png"
[ -n "$SHOTS" ] && shots="$(echo "$SHOTS" | sed "s#@#$out/#g")"
cd "$test" || exit 1
env SDL_AUDIODRIVER=dummy DECK_AUTOPLAY="$script" DECK_GL_DEBUG=1 DECK_SHOT="$shots" "$@" \
  timeout "$((secs + 20))" xvfb-run -a -s "-screen 0 1280x720x24" \
  gdb -q -batch -ex "handle SIGPIPE nostop noprint" -ex "run" -ex "bt 12" -ex "info registers rip" ./pokeemerald > "$out/run.log" 2>&1 &
pid=$!; sleep "$secs"; pkill -INT -f "$test/pokeemerald" 2>/dev/null; pkill -INT -x pokeemerald 2>/dev/null; wait $pid 2>/dev/null
cp "$test"/userdata/{debug.log,gl_errors.log,perf_summary.txt} "$out/" 2>/dev/null
if grep -qE "received signal SIG(SEGV|BUS|ABRT|FPE|ILL)" "$out/run.log"; then echo "CRASH:"; grep -A14 "received signal SIG" "$out/run.log" | grep -v "^\[New\|^\[Thread"; else echo "no crash in ${secs}s"; fi
ls "$out"/*.png 2>/dev/null
