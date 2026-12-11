#include "ih_adreno618.h"
ih_adreno_profile_t ih_adreno618_get_target_profile(void)
{
    ih_adreno_profile_t profile = {
        "Qualcomm Adreno 618",
        "Adreno 6xx",
        false,
        false
    };
    return profile;
}
