#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 1 ]]; then
    echo "Usage: $0 /path/to/xnu-12377.121.6" >&2
    exit 2
fi

XNU_ROOT="$(cd "$1" && pwd)"
REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CXX="${CXX:-clang++}"

if [[ ! -f "$XNU_ROOT/iokit/IOKit/IOService.h" ]]; then
    echo "ERROR: $XNU_ROOT is not an XNU source root (missing iokit/IOKit/IOService.h)" >&2
    exit 2
fi

SOURCES=(
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990IOService.cpp"
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Device.cpp"
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Memory.cpp"
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Interrupts.cpp"
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Firmware.cpp"
    "$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Transport.cpp"
)

INCLUDES=(
    "-I$XNU_ROOT/iokit"
    "-I$XNU_ROOT/bsd"
    "-I$XNU_ROOT/osfmk"
    "-I$XNU_ROOT/libkern"
    "-I$XNU_ROOT/pexpert"
    "-I$XNU_ROOT/EXTERNAL_HEADERS"
)

# Optional colon-separated paths for generated/exported headers from an
# existing XNU build tree, e.g. XNU_EXTRA_INCLUDE_DIRS=/path/one:/path/two.
if [[ -n "${XNU_EXTRA_INCLUDE_DIRS:-}" ]]; then
    IFS=: read -r -a EXTRA_INCLUDES <<< "$XNU_EXTRA_INCLUDE_DIRS"
    for include_dir in "${EXTRA_INCLUDES[@]}"; do
        [[ -d "$include_dir" ]] && INCLUDES+=("-I$include_dir")
    done
fi

echo "Checking WCN3990 IOKit C++ sources against:"
echo "  $XNU_ROOT"
# This is a Linux-hosted header/syntax smoke test, not a target XNU kernel build.
# XNU's bsd/sys/cdefs.h can shadow glibc's sys/cdefs.h when Linux libc headers
# are pulled in transitively. Define glibc's exception annotation macros so
# those host declarations remain parseable; this does not emulate kernel APIs.
"$CXX" -std=gnu++11 -fno-exceptions -fno-rtti -fsyntax-only \
    -D__THROW= -D__THROWNL= \
    -DKERNEL -DKERNEL_PRIVATE -DXNU_KERNEL_PRIVATE=1 \
    -Wall -Wextra \
    "${INCLUDES[@]}" \
    -I"$REPO_ROOT/drivers/network/wifi/qualcomm/wcn3990/xnu" \
    "${SOURCES[@]}"

echo "WCN3990 IOKit C++ syntax check: PASS"
