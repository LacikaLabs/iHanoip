#ifndef IH_MESCAL_H
#define IH_MESCAL_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IH_MESCAL_UNAVAILABLE = 0,
    IH_MESCAL_AVAILABLE = 1
} ih_mescal_status_t;

/* Capability reporting only. This API never creates or substitutes signatures. */
ih_mescal_status_t ih_mescal_get_status(void);
bool ih_mescal_can_request_authorized_signature(void);

#ifdef __cplusplus
}
#endif

#endif
