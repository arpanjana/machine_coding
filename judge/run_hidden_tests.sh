#!/usr/bin/env bash
# Hidden-test judge.
#
#   judge/run_hidden_tests.sh <solution.cpp> <tests.cpp> [timeout_seconds]
#
# The solution file is compiled together with a tests file that is kept outside
# this repository. Your own main() is renamed so it does not clash with the
# judge's main, so you can keep a main() for your own experiments.
#
# Two builds are made:
#   asan : AddressSanitizer + UndefinedBehaviorSanitizer (leaks, use-after-free, UB)
#   tsan : ThreadSanitizer (data races)
# Every test runs in its own process with a timeout, so a crash or a deadlock
# in one test is reported for that test alone.
set -u

if [ $# -lt 2 ]; then
    echo "usage: $0 <solution.cpp> <tests.cpp> [timeout_seconds]" >&2
    exit 2
fi

SOLUTION=$(realpath "$1")
TESTS=$(realpath "$2")
TIMEOUT=${3:-10}
JUDGE_DIR=$(cd "$(dirname "$0")" && pwd)
BUILD=$(mktemp -d "${TMPDIR:-/tmp}/judge.XXXXXX")

cat > "$BUILD/wrapper.cpp" <<EOF
#define main judge_user_main_renamed
#include "$SOLUTION"
#undef main
#include "$JUDGE_DIR/mini_test.hpp"
#include "$TESTS"
#include "$JUDGE_DIR/judge_main.cpp"
EOF

CXXFLAGS="-std=c++17 -g -O1 -pthread -Wall -Wextra"

build() {  # $1 = name, $2 = sanitizer flags
    if ! g++ $CXXFLAGS $2 "$BUILD/wrapper.cpp" -o "$BUILD/judge_$1" 2> "$BUILD/compile_$1.log"; then
        echo "COMPILE ERROR ($1 build):"
        sed "s#$BUILD/wrapper.cpp#wrapper#g" "$BUILD/compile_$1.log" | head -40
        exit 3
    fi
}

echo "Compiling..."
build asan "-fsanitize=address,undefined -fno-omit-frame-pointer"
build tsan "-fsanitize=thread"

export ASAN_OPTIONS="detect_leaks=1:abort_on_error=0"
export UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1"
export TSAN_OPTIONS="halt_on_error=0:exitcode=66"

pass=0; total=0
while IFS=$'\t' read -r idx name desc; do
    total=$((total + 1))
    verdict="PASS"; detail=""
    for kind in asan tsan; do
        log="$BUILD/run_${kind}_${idx}.log"
        timeout "$TIMEOUT" "$BUILD/judge_$kind" --run "$idx" > "$log" 2>&1
        rc=$?
        if [ $rc -eq 124 ]; then
            verdict="TIMEOUT"; detail="took more than ${TIMEOUT}s ($kind build): possible deadlock or infinite loop"
        elif grep -q "WARNING: ThreadSanitizer" "$log"; then
            verdict="DATA RACE"; detail=$(grep -m1 -A6 "WARNING: ThreadSanitizer" "$log" | tr '\n' ' ')
        elif grep -q "ERROR: AddressSanitizer\|ERROR: LeakSanitizer\|runtime error:" "$log"; then
            verdict="MEMORY/UB ERROR"; detail=$(grep -m1 "ERROR: AddressSanitizer\|ERROR: LeakSanitizer\|runtime error:" "$log")
        elif grep -q "^FAIL:" "$log"; then
            verdict="WRONG ANSWER"; detail=$(grep -m1 "^FAIL:" "$log" | sed 's/^FAIL: //')
        elif [ $rc -ne 0 ]; then
            verdict="CRASH"; detail="exit code $rc ($kind build): $(tail -3 "$log" | tr '\n' ' ')"
        fi
        [ "$verdict" != "PASS" ] && break
    done
    if [ "$verdict" = "PASS" ]; then
        pass=$((pass + 1))
        printf '  [PASS] #%s %s\n' "$idx" "$name"
    else
        printf '  [%s] #%s %s\n         what it tests: %s\n         detail: %s\n' \
            "$verdict" "$idx" "$name" "$desc" "$detail"
    fi
done < <("$BUILD/judge_asan" --list)

echo
echo "Result: $pass / $total tests passed"
echo "(logs in $BUILD)"
[ "$pass" -eq "$total" ]
