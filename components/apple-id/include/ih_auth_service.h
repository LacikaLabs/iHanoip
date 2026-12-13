#ifndef IH_AUTH_SERVICE_H
#define IH_AUTH_SERVICE_H

#include "ih_apple_id.h"

typedef enum {
    IH_AUTH_RESULT_OK = 0,
    IH_AUTH_RESULT_INVALID_ARGUMENT,
    IH_AUTH_RESULT_PROVIDER_UNAVAILABLE
} ih_auth_result_t;

/* Queries an authorized provider; never accepts or stores credentials. */
ih_auth_result_t ih_auth_service_query(ih_apple_account_t *account);

#endif
