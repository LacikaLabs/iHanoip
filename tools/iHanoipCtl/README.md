# iHanoipCtl

Cross-platform C11 utility for iHanoip development.

## Run

- PowerShell: .\ihanoip.ps1 self-test
- CMD: ihanoip.cmd self-test
- macOS / Ubuntu: ./ihanoip.sh self-test

The launchers compile on first run if a C compiler is installed.

Commands: profiles, detect, image-check FILE, self-test.

Install Android SDK Platform-Tools. Enable USB debugging and authorize the PC. The detector prints the required warning: UNLOCKED BOOTLOADER IS REQUIRED!

## Safety and scope

This initial milestone performs read-only device queries. It does not unlock, flash, erase, write partitions, reboot, or run fastboot boot. It does not create Android boot images. It recognizes Android boot-image magic and AArch64 EFI PE/COFF format only.

An EFI application and Android boot image are different formats. A compatible boot chain is required before temporary boot testing can be considered. Target profiles are experimental; version-to-Darwin mappings need verification.
