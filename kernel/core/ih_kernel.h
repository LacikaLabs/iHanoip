#ifndef IH_KERNEL_H
#define IH_KERNEL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IH_KERNEL_STATUS_OK = 0,
    IH_KERNEL_STATUS_NOT_READY = 1,
    IH_KERNEL_STATUS_UNSUPPORTED = 2,
    IH_KERNEL_STATUS_INVALID_ARGUMENT = 3
} ih_kernel_status_t;

/* Foundation API only; this does not initialize or boot hardware. */
ih_kernel_status_t ih_kernel_get_status(void);
const char *ih_kernel_version(void);

#ifdef __cplusplus
}
#endif

#endif
