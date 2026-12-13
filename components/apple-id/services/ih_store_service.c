#include "../include/ih_store_service.h"

ih_store_result_t ih_store_service_check_access(
    const ih_apple_account_t *account,
    const ih_storefront_t *storefront)
{
    if (account == 0 || !ih_storefront_is_valid(storefront)) {
        return IH_STORE_RESULT_INVALID_ARGUMENT;
    }
    if (account->state != IH_ACCOUNT_STATE_SIGNED_IN ||
        !account->state_from_authorized_provider) {
        return IH_STORE_RESULT_AUTH_REQUIRED;
    }
    return IH_STORE_RESULT_SERVICE_UNAVAILABLE;
}
