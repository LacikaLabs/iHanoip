# Touchscreen driver foundation

This module implements the input-side contact state machine for a multitouch
controller. It validates contact IDs, phases and coordinate bounds, tracks
active contacts, and forwards accepted events to a platform input backend.

## Moto G60 target status

The exact touchscreen controller, bus address, interrupt wiring, firmware,
and coordinate transform have not yet been verified for this XT2135-2 unit.
The target descriptor therefore reports `hardware_detected = false`.
No I2C/SPI transactions, GPIO changes, interrupt configuration, or device
register writes are performed by this module.

## Integration path

1. Read the matching hanoip device tree and identify the touchscreen node,
   compatible string, bus, interrupt and reset resources.
2. Confirm the controller and firmware requirements for the exact hardware.
3. Implement a bus-specific backend with bounded reads and validated packets.
4. Translate controller packets into `ih_touch_event_t` and connect the
   report callback to the kernel input subsystem.
5. Test multi-touch, orientation, edge coordinates and suspend/resume before
   enabling the driver on hardware.

The host-side state machine is independent of the controller protocol.
