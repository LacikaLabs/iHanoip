# Adreno 618 hardware profile — Moto G60 (hanoip)

This directory records the first read-only runtime inspection of the Moto G60
Adreno 618. The profile is evidence metadata for development; it is **not** a
working GPU driver, live probe, register map, or permission to access hardware.

## Runtime observations

Collected from the user's Magisk-rooted Moto G60 on 2026-12-11:

- KGSL model: `Adreno618v1`
- Platform device: `5000000.qcom,kgsl-3d0`
- Device-tree compatible: `qcom,kgsl-3d0`, `qcom,kgsl-3d`
- Device-tree status: `ok`
- Bound platform driver: `kgsl-3d`
- GPU device node: `/dev/kgsl-3d0`
- GMU compatible: `qcom,gpu-gmu`
- IOMMU compatible: `qcom,kgsl-smmu-v2`
- Frequency table: 180, 267, 355, 430, 565, 650, and 800 MHz
- Four GPU resource names: `kgsl_3d0_reg_memory`, `cx_dbgc`,
  `cx_misc`, and `qfprom_memory`

The sampled current frequency was 180 MHz. This is a point-in-time value, not
a fixed operating frequency.

## Interpretation and limitations

The GPU, GMU, IOMMU, KGSL binding, and frequency interface are observed on the
running Android device. The device-tree `reg`, `interrupts`, `clocks`, and
supply properties were captured as raw big-endian cells. Their parent cell
formats and provider phandles must be resolved before converting them into
XNU resource descriptors. In particular, do not treat raw interrupt cells as
a complete interrupt configuration without resolving the interrupt parent
and its binding.

No GPU register is accessed by this project. No command submission, firmware
loading, GMU initialization, IOMMU programming, power sequencing, clock control,
memory allocation, or display integration is implemented.

## Planned implementation order

1. Resolve address/size cell counts and all clock, regulator, power-domain,
   IOMMU, and interrupt provider phandles from the active device tree.
2. Define a validated, immutable hardware-resource descriptor and host tests.
3. Implement an XNU platform/provider layer with explicit resource ownership,
   power/clock dependencies, and safe teardown.
4. Investigate GMU firmware and command submission requirements from lawful,
   public source and non-proprietary interfaces.
5. Add memory management and IOMMU integration before any GPU command path.
6. Only later investigate userspace graphics APIs. Metal is an API/runtime
   stack, not a synonym for an Adreno kernel driver.

The current C profile deliberately reports
`command_submission_available = false` and
`xnu_backend_implemented = false`.

## Safety

All device inspection so far is read-only. Keep stock Android intact. Do not
write GPU sysfs controls, map or poke guessed MMIO addresses, alter clocks or
regulators, load experimental modules, or flash images as part of discovery.
