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

Together, these point to a Qualcomm WCN3990-class connectivity device using
the Qualcomm CLD3 WLAN software stack and ICNSS platform integration. The
WCN3990 identity is strongly supported by the matching SoC tree, but should
not be treated as a complete live silicon identification.

## Driver architecture

- Chip family: Qualcomm WCN3990-class target (source-tree evidence)
- WLAN software stack in the Android reference tree: QCA CLD3
- Linux module file: `/vendor/lib/modules/qca_cld3_wlan.ko`
- Loaded module name observed at runtime: `wlan`
- Platform integration: Qualcomm ICNSS
- Firmware/calibration: device-vendor supplied; runtime inventory is incomplete.
- iHanoip native XNU hardware backend: not implemented.

The Linux QCA CLD3 driver is not an XNU driver and cannot be dropped into XNU
unchanged. The XNU-side C++ implementation is separated into provider,
device coordination, memory-resource validation, interrupt-resource
validation, firmware lifecycle, and transport lifecycle components. Actual
board-specific hardware operations still require confirmed device-tree and
runtime details.

No bus protocol, register map, firmware filename, DMA layout, interrupt number,
or power sequence is assumed until confirmed. The future backend must account
for ICNSS/QMI subsystem coordination, WLAN MSA, SMMU/IOMMU, Copy Engine/DMA
handling, interrupts, power resources, and network-stack attachment.

## Runtime verification: Moto G60 read-only inspection

Magisk-rooted read-only inspection on a Moto G60 reported
`ro.product.device=hanoip` and `ro.board.platform=sm6150`. It confirmed:

- `/sys/devices/platform/soc/18800000.qcom,icnss/of_node/compatible`
  returns `qcom,icnss`.
- `/sys/bus/platform/drivers/icnss/` contains the platform device
  `18800000.qcom,icnss`.
- `/sys/class/net/wlan0/device` resolves to
  `/sys/devices/platform/soc/18800000.qcom,icnss`.
- `/sys/class/net/wlan0/device/driver` resolves to
  `/sys/bus/platform/drivers/icnss`. This directly confirms that the
  Android WLAN network interface is associated with the ICNSS platform device.
- `/proc/modules` lists a loaded module named `wlan`.
- `/vendor/lib/modules/qca_cld3_wlan.ko` exists (reported size
  13,043,065 bytes). The inspection did not prove that the loaded module was
  loaded from this exact file.
- The ICNSS device-tree node reports `reg-names` entries
  `membase`, `smmu_iova_base`, and `smmu_iova_ipa`.
- The ICNSS node exposes an `interrupts` property. Its raw cells were
  inspected, but the interrupt-controller binding and parent cell format have
  not yet been decoded; no IRQ numbers or handler assignments are inferred.
- The ICNSS parent node reports one address cell and one size cell. The
  property was read as raw bytes; values have not been decoded into physical
  addresses.
- The SLIMbus child path `62e40000.slim:wcn3990` reports compatible
  `qcom,btfmslim_slave`. This is a Bluetooth-related function and does not
  establish the WLAN transport.

### Firmware partition observations

- `/vendor/firmware_mnt` is mounted from `/dev/block/sdf18` as read-only.
- WLAN-related board-data filenames such as `bdwlan.102`,
  `bdwlan.104`, and other `bdwlan.*` files were found under
  `/vendor/firmware_mnt/image`.
- These are candidate board-data/calibration files. The inspection did not
  identify which file is selected by the running driver, nor verify a firmware
  image/version.
- An earlier search under `/vendor/firmware` returned no matching files;
  that directory is distinct from the mounted `/vendor/firmware_mnt`.
- No proprietary firmware or calibration files are copied into this repository.

Interpretation and limits:

- Runtime ICNSS presence and the WLAN interface's ICNSS association are
  confirmed.
- The raw `reg` and `interrupts` properties have not been decoded against
  the handset's complete device-tree cell and interrupt-controller metadata.
  Numeric output from `od -tx4` on this little-endian device is byte-swapped
  relative to the big-endian device-tree cells and must not be interpreted
  directly as physical addresses or IRQ numbers.
- The attempted sysfs lookup of
  `/sys/bus/platform/devices/18800000.qcom,icnss/driver/module` returned
  no such file. This does not establish that the driver is absent; the driver
  association itself is visible through the device's `driver` symlink.
- This inspection does not independently identify the WLAN silicon revision,
  exact firmware selected at runtime, WLAN bus/transport, MMIO layout, or
  DMA/interrupt resources.
- Therefore `runtime_verified` for the complete WCN3990 WLAN hardware profile
  remains false. Further read-only inspection and correct device-tree decoding
  are required.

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
unchanged in the XT2135-2 product DTB/overlays. Verify the handset DTB before
enabling the hardware backend.
