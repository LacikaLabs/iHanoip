#include "ih_adreno618.h"

ih_adreno_profile_t ih_adreno618_get_target_profile(void)
{
    ih_adreno_profile_t profile = {
        .marketing_name = "Qualcomm Adreno 618",
        .compatible = "qcom,kgsl-3d0",
        .platform_device = "5000000.qcom,kgsl-3d0",
        .gpu_model = "Adreno618v1",
        .gmu_compatible = "qcom,gpu-gmu",
        .iommu_compatible = "qcom,kgsl-smmu-v2",
        .resource_names = {
            "kgsl_3d0_reg_memory",
            "cx_dbgc",
            "cx_misc",
            "qfprom_memory"
        },
        .minimum_frequency_hz = 180000000u,
        .maximum_frequency_hz = 800000000u,
        .hardware_detected = true,
        .device_tree_node_enabled = true,
        .kgsl_driver_bound = true,
        .gmu_present = true,
        .iommu_present = true,
        .command_submission_available = false,
        .xnu_backend_implemented = false
    };

    return profile;
}
