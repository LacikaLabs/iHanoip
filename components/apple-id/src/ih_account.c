#include "../include/ih_account.h"

bool ih_account_is_authenticated(const ih_apple_account_t *account)
{
    return account != 0 &&
           account->state_from_authorized_provider &&
           account->state == IH_ACCOUNT_STATE_SIGNED_IN;
}

bool ih_account_can_use_store(const ih_apple_account_t *account)
{
    return ih_account_is_authenticated(account);
}
