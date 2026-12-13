/*
 * Objective-C integration boundary for a future authorized platform adapter.
 *
 * No private-method replacement, SAP/Mescal emulation, signature fabrication,
 * token substitution, or authentication bypass is implemented here.
 */
#include "../include/ih_mescal.h"

/* Until an authorized Apple signing provider is available, fail closed. */
ih_mescal_status_t ih_mescal_get_status(void)
{
    return IH_MESCAL_UNAVAILABLE;
}

bool ih_mescal_can_request_authorized_signature(void)
{
    return false;
}
