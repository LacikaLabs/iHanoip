#include "../include/ih_apple_id.h"

typedef enum {
    IH_AUTH_RESULT_OK = 0,
    IH_AUTH_RESULT_INVALID_ARGUMENT,
    IH_AUTH_RESULT_PROVIDER_UNAVAILABLE
} ih_auth_result_t;

/* Credentials are deliberately not accepted or stored by this foundation. */
ih_auth_result_t ih_auth_service_query(ih_apple_account_t *account)
{
    if (account == 0) {
        return IH_AUTH_RESULT_INVALID_ARGUMENT;
    }
    account->state = IH_ACCOUNT_STATE_SERVICE_UNAVAILABLE;
    account->state_from_authorized_provider = false;
    return IH_AUTH_RESULT_PROVIDER_UNAVAILABLE;
}
