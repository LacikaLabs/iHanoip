#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BIN="$ROOT/ihanoipctl"
if [ ! -x "$BIN" ]; then
  command -v cc >/dev/null 2>&1 || { echo "Install clang or GCC." >&2; exit 1; }
  cc -std=c11 -O2 -Wall -Wextra -Wpedantic -I "$ROOT/include" "$ROOT/src/main.c" -o "$BIN"
fi
exec "$BIN" "$@"
