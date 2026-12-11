#include "ih_wcn3990.h"

ih_wcn3990_profile_t ih_wcn3990_get_profile(void)
{
    ih_wcn3990_profile_t profile = {
        "Qualcomm WCN3990",
        "QCA CLD3",
        "Qualcomm ICNSS",
        "qca_cld3_wlan.ko",
        true,
        false,
        false
    };
    return profile;
}
