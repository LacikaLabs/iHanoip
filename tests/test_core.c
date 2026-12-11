#include "../kernel/core/ih_memory.h"
#include "../boot/ih_boot.h"
#include "../drivers/core/ih_driver.h"
#include "../drivers/gpu/adreno/a618/ih_adreno618.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    ih_memory_range_t a = { 0x1000u, 0x1000u };
    ih_memory_range_t b = { 0x1800u, 0x100u };
    ih_memory_range_t c = { UINT64_MAX - 3u, 8u };
    ih_boot_handoff_t handoff = { IH_BOOT_MAGIC, IH_BOOT_HANDOFF_VERSION, 0x8000u, 2u, 0u };
    ih_driver_descriptor_t driver = { "display", 1u, 1u };
    ih_adreno_profile_t gpu;
    assert(ih_memory_range_is_valid(a));
    assert(ih_memory_ranges_overlap(a, b));
    assert(!ih_memory_range_is_valid(c));
    assert(ih_boot_handoff_is_valid(&handoff));
    handoff.magic = 0;
    assert(!ih_boot_handoff_is_valid(&handoff));
    ih_driver_registry_reset();
    assert(ih_driver_register(&driver) == IH_DRIVER_OK);
    assert(ih_driver_register(&driver) == IH_DRIVER_DUPLICATE);
    assert(ih_driver_count() == 1u);
    assert(ih_driver_find("display") != NULL);
    assert(ih_driver_find("audio") == NULL);
    gpu = ih_adreno618_get_target_profile();
    assert(strcmp(gpu.marketing_name, "Qualcomm Adreno 618") == 0);
    assert(!gpu.hardware_detected);
    puts("iHanoip core tests: PASS");
    return 0;
}
