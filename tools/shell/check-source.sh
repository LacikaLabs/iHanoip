#!/usr/bin/env sh
set -eu

ROOT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)"
printf '%s\n' "iHanoip source tree: $ROOT_DIR"

if command -v python3 >/dev/null 2>&1; then
    python3 "$ROOT_DIR/tools/python/check_device.py"
else
    echo "python3 is required for device-profile validation" >&2
    exit 1
fi
