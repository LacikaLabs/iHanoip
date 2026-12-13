/*
 * iHanoip store observer boundary.
 *
 * This file intentionally does not hook or replace private Apple APIs, alter
 * account state, inject storefront values, or bypass authentication. A future
 * platform adapter may report observations obtained through authorized APIs.
 */
#include "../include/ih_apple_id.h"
#include "../include/ih_storefront.h"

bool ih_store_observer_accept_account_state(
    const ih_apple_account_t *account)
{
    return account != 0 && account->state_from_authorized_provider;
}

bool ih_store_observer_accept_storefront(
    const ih_storefront_t *storefront)
{
    return ih_storefront_is_valid(storefront);
}
