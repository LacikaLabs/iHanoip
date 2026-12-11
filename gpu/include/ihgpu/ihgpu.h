#ifndef IHGPU_H
#define IHGPU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IHGPU_API_VERSION 1u

typedef enum {
    IHGPU_STATUS_OK = 0,
    IHGPU_STATUS_NOT_INITIALIZED = 1,
    IHGPU_STATUS_UNSUPPORTED = 2,
    IHGPU_STATUS_INVALID_ARGUMENT = 3
} ihgpu_status_t;

typedef struct {
    uint32_t api_version;
    uint32_t vendor_id;
    uint32_t device_id;
    char name[64];
} ihgpu_device_info_t;

/* Portable API skeleton. It does not access or initialize the physical GPU. */
ihgpu_status_t ihgpu_query_device(ihgpu_device_info_t *out_info);

#ifdef __cplusplus
}
#endif

#endif
