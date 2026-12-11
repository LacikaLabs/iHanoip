# Display driver foundation

The initial display layer provides validated display-mode and framebuffer
metadata plus a backend interface. It does not access MMIO, panel registers,
GPIO, clocks, regulators, DSI, or DMA directly.

## Moto G60 target

The target is the Moto G60 (hanoip). The exact panel model, DSI lane/timing
configuration, controller resources, and framebuffer handoff have not yet been
verified from the device tree or a read-only device inventory. Accordingly,
the target panel descriptor intentionally reports unknown dimensions and
`hardware_detected = false`.

## Next hardware integration

1. Identify the exact panel compatible string and display timing from the
   matching hanoip device tree.
2. Map verified display-controller and DSI resources through a platform
   backend supplied by the kernel/boot environment.
3. Add a read-only probe and host-side tests for parsed panel metadata.
4. Only after the backend and power sequencing are reviewed should mode
   setting or scanout be attempted on hardware.

The generic API rejects invalid dimensions, unsupported pixel formats,
undersized strides, and framebuffer-size overflow. It never writes device
registers or storage.
