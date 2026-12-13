#ifndef IH_APPLE_ID_H
#define IH_APPLE_ID_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IH_ACCOUNT_STATE_UNKNOWN = 0,
    IH_ACCOUNT_STATE_SIGNED_OUT,
    IH_ACCOUNT_STATE_SIGNED_IN,
    IH_ACCOUNT_STATE_SERVICE_UNAVAILABLE
} ih_account_state_t;

typedef struct {
    ih_account_state_t state;
    bool state_from_authorized_provider;
} ih_apple_account_t;

void ih_apple_account_init(ih_apple_account_t *account);
bool ih_apple_account_apply_provider_state(
    ih_apple_account_t *account,
    ih_account_state_t state,
    bool authorized_provider);

#ifdef __cplusplus
}
#endif

#endif
