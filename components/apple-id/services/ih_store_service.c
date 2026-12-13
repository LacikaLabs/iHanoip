#include "../include/ih_storefront.h"
#include "../include/ih_apple_id.h"

typedef enum {
    IH_STORE_RESULT_OK = 0,
    IH_STORE_RESULT_INVALID_ARGUMENT,
    IH_STORE_RESULT_AUTH_REQUIRED,
    IH_STORE_RESULT_SERVICE_UNAVAILABLE
} ih_store_result_t;

/*
 * No Apple catalog or install transport is connected yet. These functions
 * expose the current capability boundary rather than returning mock listings.
 */
ih_store_result_t ih_store_service_check_access(
    const ih_apple_account_t *account,
    const ih_storefront_t *storefront)
{
    if (account == 0 || storefront == 0) {
        return IH_STORE_RESULT_INVALID_ARGUMENT;
    }
    if (account->state != IH_ACCOUNT_STATE_SIGNED_IN ||
        !account->state_from_authorized_provider) {
        return IH_STORE_RESULT_AUTH_REQUIRED;
    }
    return IH_STORE_RESULT_SERVICE_UNAVAILABLE;
}
