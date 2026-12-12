# iHanoip

Experimental Darwin 27 / XNU porting research and implementation project targeting
the Motorola Moto G60 (XT2135-2, codename hanoip).

## Project status

This is an early, host-testable development foundation. It contains portable C
components, a C++ device-profile abstraction, an Objective-C metadata shim,
Python validators, shell automation, and LLVM IR generation checks. These are
not a complete XNU kernel, do not access physical hardware, and do not make the
phone boot iOS.

## Languages and responsibilities

- **C** — low-level portable kernel, boot metadata, and driver foundations.
- **C++17** — higher-level framework and device-profile abstractions.
- **Objective-C** — early Apple-runtime-facing API shape; current shim is
  runtime-independent metadata and is syntax-checked only.
- **Python 3** — device-profile validation and host tooling.
- **POSIX shell** — repeatable host checks and build orchestration.
- **LLVM/Clang** — compiler toolchain and generated LLVM IR validation.
- **Make** — host build coordination.
- **JSON / make fragments** — device and product configuration.

## Source components

- `boot/` — boot handoff metadata and validation
- `kernel/core/` — portable kernel foundation and memory utilities
- `drivers/` — driver interfaces and hardware-specific foundations
- `device/motorola/hanoip/` — Moto G60 board and product profile
- `gpu/` — portable GPU API foundation
- `iokit/` — future driver-service integration
- `frameworks/foundation/cpp/` — C++ device-profile API
- `frameworks/foundation/objc/` — Objective-C metadata API
- `app-store/` — compatibility requirements and limitations
- `tools/python/` — host-side metadata validators
- `tools/shell/` — host-side automation
- `tests/` — portable C tests

## Target hardware

The active device profile is `device/motorola/hanoip/product.json`.
The target GPU is Adreno 618. Hardware detection, command submission,
acceleration, and an XNU hardware backend are not implemented.

## Development principles

- Preserve the stock Android installation during early development.
- Prefer read-only hardware discovery and host-side tests.
- Keep proprietary Apple firmware, system images, and private signing material out of this repository.
- Keep device-specific values evidence-based; unknown boot parameters remain unset.
- Do not claim hardware support until it has been implemented and tested.

## Build and test

Requirements: Python 3, Make, a C compiler, a C++17 compiler, and Clang.

Run:

    make

This validates metadata, builds and runs C and C++ host tests, syntax-checks the
Objective-C shim, emits LLVM IR from a C driver component, and builds the GPU
API skeleton. It does not build XNU, provide Apple's iOS frameworks or
proprietary services, boot the phone, or enable GPU acceleration.
