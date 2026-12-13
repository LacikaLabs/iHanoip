#ifndef IH_STOREFRONT_H
#define IH_STOREFRONT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char country_code[3];
    bool is_set;
} ih_storefront_t;

void ih_storefront_init(ih_storefront_t *storefront);
bool ih_storefront_set_country_code(ih_storefront_t *storefront,
                                    const char country_code[2]);
bool ih_storefront_is_valid(const ih_storefront_t *storefront);

#ifdef __cplusplus
}
#endif

#endif
