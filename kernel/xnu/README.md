# Upstream XNU build integration

iHanoip uses Apple's XNU build system directly. The integration scripts do not
copy XNU into this repository, rewrite upstream files, download mutable source,
or claim that a generic ARM64 kernel is bootable on the Moto G60.

## Source requirement

Use an exact, signed-off/tagged Darwin 27 XNU source release whose Git tag is
`xnu-13432.*`. The older `xnu-12377.*` checkout is Darwin 25 and is rejected.

## Validate a checkout

```sh
bash kernel/xnu/check-source.sh "$HOME/src/xnu-13432.x"
```

The checker requires a Git checkout with an identifiable Apple XNU origin
and an exact Darwin 27 release tag. It is read-only.

## Build upstream ARM64 development kernel

```sh
export XNU_SOURCE_DIR="$HOME/src/xnu-13432.x"
export SDKROOT="/path/to/compatible/Apple.sdk"
XNU_SOURCE_DIR="$HOME/src/xnu-13432.x" SDKROOT="$SDKROOT" JOBS=4 bash kernel/xnu/build.sh
```

The SDK must be a real, compatible Apple SDK supplied by the developer.
A successful upstream build proves only that this XNU configuration compiled.
It does not provide hanoip platform support, a device boot image, Apple signing,
or working Moto G60 drivers.

## Scope boundary

The first milestone is an upstream ARM64 XNU build. The next milestones require
separate work: platform expert (PE) support, boot protocol/entry integration,
memory and interrupt controllers, timer, UART/debug, and then individual
hanoip device drivers. No phone is accessed by these scripts.
