#!/usr/bin/env bash
# Validate a local, genuine Apple XNU source checkout for the Darwin 27 line.
# This script never downloads, patches, or modifies the XNU checkout.
set -euo pipefail

if [[ $# -ne 1 ]]; then
  echo "Usage: $0 /path/to/xnu-checkout" >&2
  exit 2
fi

src=$(cd "$1" 2>/dev/null && pwd -P) || {
  echo "ERROR: XNU source directory does not exist: $1" >&2
  exit 1
}

required=(Makefile osfmk bsd iokit libkern config pexpert)
for item in "${required[@]}"; do
  if [[ ! -e "$src/$item" ]]; then
    echo "ERROR: not an XNU source tree; missing: $item" >&2
    exit 1
  fi
done

if ! command -v git >/dev/null 2>&1 || ! git -C "$src" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo "ERROR: source must be a Git checkout so its revision can be verified." >&2
  exit 1
fi

remote=$(git -C "$src" remote get-url origin 2>/dev/null || true)
case "$remote" in
  *apple-oss-distributions/xnu*|*apple-opensource/xnu*|*opensource-apple/xnu*)
    ;;
  *)
    echo "ERROR: origin is not a recognized Apple XNU source repository: $remote" >&2
    echo "Use the official apple-oss-distributions/xnu source or a clearly traceable fork." >&2
    exit 1
    ;;
esac

tag=$(git -C "$src" describe --tags --exact-match HEAD 2>/dev/null || true)
if [[ ! "$tag" =~ ^xnu-13432\.[0-9]+\.[0-9]+([.-].*)?$ ]]; then
  echo "ERROR: HEAD must be an exact Darwin 27 XNU release tag (xnu-13432.*)." >&2
  echo "Detected exact tag: ${tag:-none}" >&2
  echo "Do not use the older xnu-12377.* / Darwin 25 checkout." >&2
  exit 1
fi

printf 'XNU source validation: PASS\n'
printf 'Source: %s\n' "$src"
printf 'Tag: %s\n' "$tag"
printf 'Commit: %s\n' "$(git -C "$src" rev-parse HEAD)"
printf 'Architecture requested by iHanoip: arm64 (validation only)\n'
echo "NOTE: source validation is not a successful kernel build."
