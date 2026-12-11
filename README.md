# iHanoip

Genuine Darwin 27 / XNU-based iOS 27 porting project targeting the
Motorola Moto G60 (XT2135-2, codename hanoip).

## Project status

This repository is an early development foundation. Its initial source files
provide interfaces, metadata, and host-side checks. They do not constitute a
bootable iOS build or a working Moto G60 port.

## Main components

- `boot/` — boot architecture documentation and future interfaces
- `kernel/` — kernel-facing interfaces and future XNU integration
- `drivers/` — hardware driver organization
- `gpu/` — portable GPU API foundation
- `iokit/` — future driver-service abstractions
- `frameworks/` — future Foundation, graphics, and Metal compatibility work
- `app-store/` — compatibility requirements and limitations
- `tools/` — host-side validation and development helpers

## Target hardware

See [device/hanoip/device.json](device/hanoip/device.json) for the current
device profile. The target GPU is Adreno 618; no functioning GPU driver is
claimed.

## Development principles

- Preserve the stock Android installation during early development.
- Prefer read-only hardware discovery and host-side tests.
- Keep proprietary Apple firmware and system images out of this repository.
- Separate kernel, drivers, GPU backend, frameworks, and service compatibility.
- Do not claim hardware support until it has been implemented and tested.

## Build

With a C compiler and LLVM-compatible archiver installed, run:

    make

This builds only the portable GPU API skeleton and validates the device JSON.
It does not build XNU, boot the phone, or enable GPU acceleration.
