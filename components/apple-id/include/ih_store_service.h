#ifndef IH_STORE_SERVICE_H
#define IH_STORE_SERVICE_H

#include "ih_apple_id.h"
#include "ih_storefront.h"

typedef enum {
    IH_STORE_RESULT_OK = 0,
    IH_STORE_RESULT_INVALID_ARGUMENT,
    IH_STORE_RESULT_AUTH_REQUIRED,
    IH_STORE_RESULT_SERVICE_UNAVAILABLE
} ih_store_result_t;

ih_store_result_t ih_store_service_check_access(
    const ih_apple_account_t *account,
    const ih_storefront_t *storefront);

#endif
