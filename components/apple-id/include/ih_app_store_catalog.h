#ifndef IH_APP_STORE_CATALOG_H
#define IH_APP_STORE_CATALOG_H

#include <stddef.h>
#include "ih_storefront.h"

#ifdef __cplusplus
extern "C" {
#endif

#define IH_APP_STORE_CATALOG_URL_CAPACITY 2048U
#define IH_APP_STORE_CATALOG_TERM_MAX 256U

typedef enum {
    IH_CATALOG_RESULT_OK = 0,
    IH_CATALOG_RESULT_INVALID_ARGUMENT,
    IH_CATALOG_RESULT_BUFFER_TOO_SMALL
} ih_catalog_result_t;

/* Builds a request for Apple's public iTunes Search API software results.
 * This is catalog metadata, not private App Store purchasing or installation. */
ih_catalog_result_t ih_app_store_catalog_build_search_url(
    const char *term, const ih_storefront_t *storefront,
    char *output, size_t output_capacity);

#ifdef __cplusplus
}
#endif

#endif
