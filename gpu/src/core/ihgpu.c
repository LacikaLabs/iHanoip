#include "ihgpu/ihgpu.h"

#include <stddef.h>

ihgpu_status_t ihgpu_query_device(ihgpu_device_info_t *out_info)
{
    if (out_info == NULL) {
        return IHGPU_STATUS_INVALID_ARGUMENT;
    }

    out_info->api_version = IHGPU_API_VERSION;
    out_info->vendor_id = 0;
    out_info->device_id = 0;
    out_info->name[0] = '\0';

    /* Real Adreno discovery requires a future, platform-specific backend. */
    return IHGPU_STATUS_NOT_INITIALIZED;
}
