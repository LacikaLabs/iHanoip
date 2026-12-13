#include "../include/ih_apple_id.h"
#include "../include/ih_account.h"
#include "../include/ih_storefront.h"
#include "../include/ih_mescal.h"
#include "../include/ih_store_service.h"
#include "../include/ih_auth_service.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    ih_apple_account_t account;
    ih_storefront_t storefront;
    const char country[2] = { 's', 'k' };
    const char invalid_country[2] = { 'S', '1' };

    ih_apple_account_init(&account);
    ih_storefront_init(&storefront);
    assert(account.state == IH_ACCOUNT_STATE_UNKNOWN);
    assert(!ih_account_is_authenticated(&account));
    assert(!ih_account_can_use_store(&account));
    assert(ih_store_service_check_access(&account, &storefront) ==
           IH_STORE_RESULT_INVALID_ARGUMENT);

    assert(!ih_apple_account_apply_provider_state(
        &account, IH_ACCOUNT_STATE_SIGNED_IN, false));
    assert(ih_apple_account_apply_provider_state(
        &account, IH_ACCOUNT_STATE_SIGNED_OUT, true));
    assert(!ih_account_is_authenticated(&account));

    assert(!ih_storefront_set_country_code(&storefront, invalid_country));
    assert(ih_storefront_set_country_code(&storefront, country));
    assert(ih_storefront_is_valid(&storefront));
    assert(strcmp(storefront.country_code, "SK") == 0);
    assert(ih_store_service_check_access(&account, &storefront) ==
           IH_STORE_RESULT_AUTH_REQUIRED);

    assert(ih_apple_account_apply_provider_state(
        &account, IH_ACCOUNT_STATE_SIGNED_IN, true));
    assert(ih_account_is_authenticated(&account));
    assert(ih_account_can_use_store(&account));
    assert(ih_store_service_check_access(&account, &storefront) ==
           IH_STORE_RESULT_SERVICE_UNAVAILABLE);

    assert(ih_mescal_get_status() == IH_MESCAL_UNAVAILABLE);
    assert(!ih_mescal_can_request_authorized_signature());
    assert(ih_auth_service_query(&account) ==
           IH_AUTH_RESULT_PROVIDER_UNAVAILABLE);
    assert(account.state == IH_ACCOUNT_STATE_SERVICE_UNAVAILABLE);
    assert(!ih_account_is_authenticated(&account));
    puts("iHanoip Apple ID compatibility tests: PASS");
    return 0;
}
