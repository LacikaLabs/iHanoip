# Qualcomm WCN3990 Wi-Fi target

## Identification result

The hanoip source stack points to the **Qualcomm WCN3990 connectivity family**.
This is a source-tree identification, not a live silicon probe of this individual
XT2135-2 handset.

Evidence used:

- The SM6150/SDM Magpie device-tree source defines a Bluetooth node named
  `bt_wcn3990` with `compatible = "qca,wcn3990"`.
- The same SM6150 common board configuration selects
  `BOARD_WLAN_DEVICE := qcwcn` and `WIFI_DRIVER_DEFAULT := qca_cld3`.
- Its kernel configuration enables `CONFIG_QCA_CLD_WLAN=m` and
  `CONFIG_ICNSS=y`.
- The device-tree ICNSS node provides WLAN MSA memory, Copy Engine interrupts,
  power supplies and WLAN SMP2P crash notifications.
- The common tree includes `WCNSS_qcom_cfg.ini` for WLAN configuration.

Together, these point to a Qualcomm WCN3990-class combo connectivity device
using the Qualcomm CLD3 WLAN software stack and ICNSS platform integration.
The WCN3990 identity is strongly supported by the matching SoC tree, but should
still be checked against the running XT2135-2 device before enabling hardware.

## Driver architecture

- Chip family: Qualcomm WCN3990
- WLAN software stack in the Android reference tree: QCA CLD3
- Linux module alias: `qca_cld3_wlan.ko` (the common build aliases it as
  `wlan.ko`)
- Platform support: ICNSS
- Firmware/calibration: device-vendor supplied; exact runtime files and versions
  are not yet inventoried for this build.
- iHanoip native XNU backend: not implemented.

The Linux QCA CLD3 driver is not an XNU driver and cannot be dropped into XNU
unchanged. The next implementation work is an IOKit/DriverKit-style transport
and power-management design, followed by firmware loading, QMI/ICNSS-equivalent
subsystem coordination, Copy Engine/DMA handling, interrupts, and integration
with the network stack. No bus type, register map, firmware filename, or power
sequence is assumed until confirmed from the matching device tree and runtime
inventory.

## Runtime verification still needed

Compare the device's read-only WLAN-related properties, loaded modules,
sysfs device identifiers and firmware inventory with this source-tree profile.
Do not write to partitions or replace stock firmware during identification.


## XNU lifecycle foundation

The WCN3990 directory now contains a portable C lifecycle contract in
`qualcomm/wcn3990/ih_wcn3990_xnu.h` and its implementation in
`qualcomm/wcn3990/ih_wcn3990_xnu.c`. It models discovery, power-up,
firmware-start, transport-start, shutdown and rollback through injected
platform callbacks. The host test suite exercises the successful lifecycle.

This is an initial XNU integration seam, **not yet a loadable IOKit driver**.
The callbacks are not connected to Moto G60 hardware. IOKit provider matching,
device-tree resource parsing, the verified WCN3990 transport, firmware
coordination, DMA/Copy Engine handling, interrupts, and network-stack attachment
remain unimplemented. The profile therefore continues to report
`xnu_backend_implemented = false`.


## Initial XNU IOKit provider shell

The `qualcomm/wcn3990/xnu/` directory now contains
`IHWCN3990IOService.hpp/.cpp`, an XNU C++ `IOService` subclass. Its start
path checks whether the matched provider publishes at least one memory range
and an interrupt source, using IOKit provider APIs. It does not map memory,
read or write registers, enable power, request firmware, or start transport.

The exact ICNSS device-tree compatible string and the meaning/order of its
memory and interrupt resources still need confirmation from the XT2135-2
device tree. Therefore no matching personality/Info.plist is enabled yet.
This avoids attaching a generic driver to the wrong service or assuming that
resource index zero is a particular hardware block.

The IOKit C++ source is intentionally excluded from the portable host Makefile;
it requires the matching XNU kernel headers and build environment. It has not
yet been compiled against the target XNU tree or tested on hardware.
