# iHanoip

Genuine Darwin 27 / XNU-based iOS 27 porting project targeting the
Motorola Moto G60 (XT2135-2, codename hanoip).

## Project status

This is an early, host-testable development foundation. The repository now
contains real C implementations for memory-range validation, boot handoff
metadata validation, a small driver registry, and an Adreno 618 target profile.
These components are not an XNU kernel, do not access physical hardware, and
do not make the phone boot iOS.

## Source components

- `boot/` — boot handoff data structures and validation
- `kernel/core/` — kernel foundation and memory utilities
- `drivers/core/` — basic driver descriptor registry
- `drivers/gpu/adreno/a618/` — Adreno 618 target profile (not a hardware driver)
- `gpu/` — portable GPU API foundation
- `iokit/` — future driver-service integration
- `frameworks/` — future Foundation, graphics, and Metal compatibility work
- `app-store/` — compatibility requirements and limitations
- `tools/` — host-side validation helpers
- `tests/` — host-side core tests

## Target hardware

See [device/hanoip/device.json](device/hanoip/device.json) for the device profile.
The target GPU is Adreno 618; hardware detection, command submission, and
acceleration are not implemented.

## Development principles

- Preserve the stock Android installation during early development.
- Prefer read-only hardware discovery and host-side tests.
- Keep proprietary Apple firmware and system images out of this repository.
- Separate kernel, drivers, GPU backend, frameworks, and service compatibility.
- Do not claim hardware support until it has been implemented and tested.

## Build and test

With Python 3 and a C compiler installed, run:

    make

This validates the device profile, compiles and runs the portable core tests,
and builds the GPU API skeleton. It does not build XNU, boot the phone, or
enable GPU acceleration.
