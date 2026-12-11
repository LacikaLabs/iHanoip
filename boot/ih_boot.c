#include "ih_boot.h"
#include <stddef.h>
bool ih_boot_handoff_is_valid(const ih_boot_handoff_t *handoff)
{
    if (handoff == NULL) return false;
    if (handoff->magic != IH_BOOT_MAGIC) return false;
    if (handoff->version != IH_BOOT_HANDOFF_VERSION) return false;
    if (handoff->memory_map_entries == 0) return false;
    if (handoff->memory_map_address == 0) return false;
    return handoff->reserved == 0;
}
