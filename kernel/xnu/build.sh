#!/usr/bin/env bash
# Invoke Apple's own XNU makefiles. No source download, patching, flashing,
# or device access is performed by this script.
set -euo pipefail

ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd -P)
CHECK="$ROOT/kernel/xnu/check-source.sh"

if [[ -z "${XNU_SOURCE_DIR:-}" ]]; then
  echo "ERROR: set XNU_SOURCE_DIR to a local Darwin 27 XNU checkout." >&2
  echo "Example: XNU_SOURCE_DIR=$HOME/src/xnu-13432.x ./kernel/xnu/build.sh" >&2
  exit 2
fi

bash "$CHECK" "$XNU_SOURCE_DIR"

if [[ -z "${SDKROOT:-}" || ! -d "$SDKROOT" ]]; then
  echo "ERROR: SDKROOT must point to a compatible Apple SDK directory." >&2
  echo "The XNU build needs Apple's SDK headers; this script will not invent or substitute them." >&2
  exit 2
fi

if ! command -v make >/dev/null 2>&1; then
  echo "ERROR: make is required." >&2
  exit 1
fi

jobs=${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)}
case "$jobs" in
  ''|*[!0-9]*|0) echo "ERROR: JOBS must be a positive integer." >&2; exit 2 ;;
esac

echo "Starting upstream XNU build: ARCH_CONFIGS=arm64 KERNEL_CONFIGS=DEVELOPMENT"
echo "This is a generic ARM64 development build, not a Moto G60 bootable kernel."
exec make -C "$XNU_SOURCE_DIR" \
  SDKROOT="$SDKROOT" \
  ARCH_CONFIGS=arm64 \
  KERNEL_CONFIGS=DEVELOPMENT \
  -j"$jobs"
