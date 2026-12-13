#include "../include/ih_apple_id.h"

void ih_apple_account_init(ih_apple_account_t *account)
{
    if (account == 0) {
        return;
    }
    account->state = IH_ACCOUNT_STATE_UNKNOWN;
    account->state_from_authorized_provider = false;
}

bool ih_apple_account_apply_provider_state(
    ih_apple_account_t *account,
    ih_account_state_t state,
    bool authorized_provider)
{
    if (account == 0 || !authorized_provider ||
        state < IH_ACCOUNT_STATE_SIGNED_OUT ||
        state > IH_ACCOUNT_STATE_SERVICE_UNAVAILABLE) {
        return false;
    }

    account->state = state;
    account->state_from_authorized_provider = true;
    return true;
}
