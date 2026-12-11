# Wi-Fi driver foundation

This module defines a bounded Wi-Fi control API, scan-result representation,
and connection state machine. Credentials are passed to the backend for the
duration of a connect request and are not copied into the device state or
scan-result table.

## Moto G60 hardware status

The exact WLAN chipset, bus interface, firmware files, calibration data and
regulatory configuration have not been verified for this XT2135-2 target.
The target descriptor therefore reports hardware and firmware as unavailable.
This module does not scan radio channels or connect to networks by itself.

## Hardware integration

1. Identify the WLAN device from the matching hanoip device tree and a
   read-only inventory of the running stock system.
2. Verify the supported bus, firmware and calibration dependencies.
3. Implement a chipset-specific backend that conforms to this API.
4. Connect scan results and association state to the operating-system network
   stack, including regulatory-domain and security handling.
5. Test on hardware only after firmware provenance and regulatory behavior
   are understood.

No chipset register addresses, firmware paths or calibration values are
assumed by this generic layer.
