#ifndef IH_ADRENO618_H
#define IH_ADRENO618_H

#include <stdbool.h>
#include <stdint.h>

#define IH_ADRENO618_RESOURCE_COUNT 4u

typedef struct {
    const char *marketing_name;
    const char *compatible;
    const char *platform_device;
    const char *gpu_model;
    const char *gmu_compatible;
    const char *iommu_compatible;
    const char *resource_names[IH_ADRENO618_RESOURCE_COUNT];
    uint32_t minimum_frequency_hz;
    uint32_t maximum_frequency_hz;
    bool hardware_detected;
    bool device_tree_node_enabled;
    bool kgsl_driver_bound;
    bool gmu_present;
    bool iommu_present;
    bool command_submission_available;
    bool xnu_backend_implemented;
} ih_adreno_profile_t;

/*
 * Returns a compile-time record of read-only Moto G60 inspection results.
 * This is not a live probe and does not access or initialize GPU hardware.
 */
ih_adreno_profile_t ih_adreno618_get_target_profile(void);

#endif
