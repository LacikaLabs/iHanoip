# iHanoip

Experimental Darwin 27 / XNU porting research and implementation project targeting
the Motorola Moto G60 (XT2135-2, codename hanoip).

## Project status

This is an early, host-testable development foundation. It contains portable C
components, a C++ device-profile abstraction, Objective-C integration shims,
Python validators, shell automation, and LLVM IR generation checks. These are
not a complete XNU kernel, do not access physical hardware, and do not make the
phone boot iOS.

## Languages and responsibilities

- **C** — low-level portable kernel, boot metadata, driver foundations, and
  Apple-service compatibility boundaries.
- **C++17** — higher-level framework and device-profile abstractions.
- **Objective-C** — early Apple-runtime-facing integration boundaries; these
  are syntax-checked only and do not implement private Apple APIs.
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
- `components/apple-id/` — account-state, storefront metadata, and
  fail-closed Apple service compatibility interfaces
- `app-store/` — App Store compatibility status and limitations
- `tools/python/` — host-side metadata validators
- `tools/shell/` — host-side automation
- `tests/` — portable C tests

## Apple account and App Store status

The Apple ID component is only a local compatibility foundation. It validates
account state supplied by an authorized provider, validates storefront
metadata, and reports Apple signing/store services as unavailable when no
authorized provider is connected. It does not browse the catalog, authenticate
an Apple ID, purchase, download, or install apps. No App Store compatibility
is claimed. See [components/apple-id/README.md](components/apple-id/README.md).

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

To run only the Apple account and Store compatibility tests:

    make app-store-test

The full build validates metadata, builds and runs C and C++ host tests,
syntax-checks Objective-C shims, tests the Apple account/storefront state
foundation, emits LLVM IR from a C driver component, and builds the GPU API
skeleton. It does not build XNU, provide Apple's iOS frameworks or proprietary
services, boot the phone, enable GPU acceleration, or install App Store apps.
