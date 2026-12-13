#include "../include/ih_auth_service.h"

/* No authorized Apple account provider is connected in this build. */
ih_auth_result_t ih_auth_service_query(ih_apple_account_t *account)
{
    if (account == 0) {
        return IH_AUTH_RESULT_INVALID_ARGUMENT;
    }
    account->state = IH_ACCOUNT_STATE_SERVICE_UNAVAILABLE;
    account->state_from_authorized_provider = false;
    return IH_AUTH_RESULT_PROVIDER_UNAVAILABLE;
}
