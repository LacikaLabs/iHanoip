# Board configuration for Motorola Moto G60 (hanoip).
# Values are based on currently observed device properties; unknown boot
# parameters are intentionally omitted rather than copied from another phone.

TARGET_BOARD_PLATFORM := sm6150
TARGET_BOOTLOADER_BOARD_NAME := hanoip
TARGET_SOC := sm7150
TARGET_DEVICE_DIR := device/motorola/hanoip

# Display and GPU identity are hardware observations.
BOARD_DISPLAY_WIDTH := 1080
BOARD_DISPLAY_HEIGHT := 2460
TARGET_GPU := Adreno 618

# Boot-image format, framebuffer base, and memory layout remain TBD until
# verified from the exact XT2135-2 device and the project's boot implementation.
