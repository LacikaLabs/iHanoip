#ifndef IH_BOOT_H
#define IH_BOOT_H
#include <stdbool.h>
#include <stdint.h>
#define IH_BOOT_HANDOFF_VERSION 1u
#define IH_BOOT_MAGIC 0x4948414Eu /* "IHAN" */
typedef struct {
    uint32_t magic;
    uint32_t version;
    uint64_t memory_map_address;
    uint32_t memory_map_entries;
    uint32_t reserved;
} ih_boot_handoff_t;
/* Validates metadata only; it does not read physical memory or boot a device. */
bool ih_boot_handoff_is_valid(const ih_boot_handoff_t *handoff);
#endif
