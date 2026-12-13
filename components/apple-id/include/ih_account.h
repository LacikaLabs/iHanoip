#ifndef IH_ACCOUNT_H
#define IH_ACCOUNT_H

#include "ih_apple_id.h"

#ifdef __cplusplus
extern "C" {
#endif

bool ih_account_is_authenticated(const ih_apple_account_t *account);
bool ih_account_can_use_store(const ih_apple_account_t *account);

#ifdef __cplusplus
}
#endif

#endif
