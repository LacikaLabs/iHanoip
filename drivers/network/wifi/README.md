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
- iHanoip native XNU hardware backend: not implemented.

The Linux QCA CLD3 driver is not an XNU driver and cannot be dropped into XNU
unchanged. The XNU-side C++ implementation is being separated into provider,
device coordination, memory-resource validation, interrupt-resource
validation, firmware lifecycle, and transport lifecycle components. The
board-specific hardware operations still require confirmation from the
XT2135-2 device tree and runtime inventory.

No bus protocol, register map, firmware filename, DMA layout, or power sequence
is assumed until confirmed. The future backend must account for ICNSS/QMI
subsystem coordination, WLAN MSA, SMMU/IOMMU, Copy Engine/DMA handling,
interrupts, power resources, and network-stack attachment.

## Runtime verification: Moto G60 read-only inspection

Magisk-rooted read-only inspection on a Moto G60 reported
`ro.product.device=hanoip` and `ro.board.platform=sm6150`. It confirmed:

- `/sys/devices/platform/soc/18800000.qcom,icnss/of_node/compatible`
  returns `qcom,icnss`.
- `/sys/bus/platform/drivers/icnss/` contains the platform device
  `18800000.qcom,icnss`, linked into the device tree.
- `/sys/class/net/wlan0/device` resolves to
  `/sys/devices/platform/soc/18800000.qcom,icnss`.
- `/sys/class/net/wlan0/device/driver` resolves to
  `/sys/bus/platform/drivers/icnss`. This directly confirms that the
  Android WLAN network interface is associated with the ICNSS platform device.
- `/proc/modules` lists a loaded module named `wlan`.
- `/vendor/lib/modules/qca_cld3_wlan.ko` exists (reported size
  13,043,065 bytes).
- The ICNSS device-tree node reports `reg-names` entries
  `membase`, `smmu_iova_base`, and `smmu_iova_ipa`.
- The ICNSS node exposes an `interrupts` property. Its raw cells were
  inspected, but the interrupt-controller binding and parent cell format have
  not yet been decoded; no IRQ numbers or handler assignments are inferred.
- The SLIMbus child path
  `62e40000.slim:wcn3990` reports compatible
  `qcom,btfmslim_slave`.

Interpretation and limits:

- Runtime ICNSS presence and the WLAN interface's ICNSS association are
  confirmed.
- The CLD3 module file is present, but the inspection does not independently
  prove that the loaded `wlan` module was loaded from that exact file.
- The SLIMbus compatible `qcom,btfmslim_slave` identifies that inspected node
  as a Bluetooth-related SLIMbus function; it is not evidence that WLAN itself
  uses that node or transport.
- The raw `reg` and `interrupts` properties have not been decoded against
  the handset's complete device-tree cell and interrupt-controller metadata.
  Their numeric dumps must not be treated as physical addresses or IRQ numbers.
- A search for WLAN/QCA-related filenames under `/vendor/firmware` to depth
  three returned no matches. This does not establish that firmware is absent:
  Android may store it in another vendor partition, firmware mount, or path.
- This inspection does not independently identify the WLAN silicon revision,
  firmware version, WLAN bus/transport, MMIO layout, or DMA/interrupt resources.
- Therefore `runtime_verified` for the complete WCN3990 WLAN hardware profile
  remains false. Further read-only inspection of device-tree metadata and
  firmware mounts is required.

No partitions, firmware, device-tree nodes, kernel modules, or hardware state
were modified during this inspection.

## Runtime verification still needed

Compare the device's read-only WLAN-related properties, loaded modules,
sysfs device identifiers and firmware inventory with this source-tree profile.
Do not write to partitions or replace stock firmware during identification.

## Portable lifecycle foundation

The WCN3990 directory also contains a portable C lifecycle contract in
`ih_wcn3990_xnu.h/.c`. It models discovery, power-up, firmware-start,
transport-start, shutdown and rollback through injected platform callbacks.
The existing host test suite exercises that C lifecycle contract.

## XNU C++ implementation

The `xnu/` directory now contains these C++ components:

| Files | Responsibility |
|---|---|
| `IHWCN3990IOService.hpp/.cpp` | IOKit provider entry point and resource discovery |
| `IHWCN3990Device.hpp/.cpp` | Coordinates discovery, power, firmware, transport and rollback |
| `IHWCN3990Memory.hpp/.cpp` | Tracks validated provider memory ranges; does not map them |
| `IHWCN3990Interrupts.hpp/.cpp` | Tracks validated interrupt resources; does not register handlers |
| `IHWCN3990Firmware.hpp/.cpp` | Calls an injected firmware-loader callback; no firmware path is guessed |
| `IHWCN3990Transport.hpp/.cpp` | Gates transport startup on validated resources and ready firmware |

The IOKit service currently discovers and validates provider resources, then
passes their counts to the C++ device coordinator. It deliberately does not
call the device power-up path. Firmware loading and transport startup require
real platform callbacks, which are not connected yet. Memory mapping,
interrupt registration, QMI/ICNSS messaging, DMA/Copy Engine operation, and
network-stack integration are not implemented.

This is source implementation, **not yet a loadable or functional Wi-Fi
driver**. There is no enabled matching personality/Info.plist. The C++ files
have not yet been compiled against the target XNU headers or tested on the
Moto G60. The portable root Makefile does not build the IOKit sources.

## Resource-profile caveat

The public SM6150 common device-tree reference describes the ICNSS node with
compatible string `qcom,icnss`, three `reg` entries named
`membase`, `smmu_iova_base`, and `smmu_iova_ipa`, and twelve Copy Engine
interrupt entries (CE0–CE11). It also describes a 1 MiB WLAN MSA allocation
and an SMMU attachment. See the [SM6150 device-tree reference](https://android.googlesource.com/kernel/msm/+/ded135efdc590ee825627ee641f0ac673f8dc2b9/arch/arm64/boot/dts/qcom/sm6150.dtsi)
and [ICNSS binding documentation](https://android.googlesource.com/kernel/msm/+/android-7.1.0_r0.2/Documentation/devicetree/bindings/cnss/icnss.txt).

These common-tree values are a reference, not proof that every resource survives
unchanged in the XT2135-2 product DTB/overlays. The current IOKit provider shell
checks the common-tree interrupt count but does not map resources or assume
that the three `reg` entries are all MMIO. Verify the handset DTB before
enabling the hardware backend.
