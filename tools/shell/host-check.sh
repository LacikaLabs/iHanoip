#!/usr/bin/env sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
cd "$ROOT"
python3 tools/python/check_device.py
python3 tools/python/validate_hanoip_product.py
make test
make cpp-test
make objc-check
make llvm-ir
printf '%s\n' "Host checks completed. No device was accessed."
