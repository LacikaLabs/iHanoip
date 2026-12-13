#include "../include/ih_app_store_catalog.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool is_unreserved(unsigned char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '-' || c == '_' ||
           c == '.' || c == '~';
}

static bool append_encoded(char *out, size_t cap, size_t *used,
                            const char *input)
{
    static const char hex[] = "0123456789ABCDEF";
    const unsigned char *p = (const unsigned char *)input;
    while (*p != '\0') {
        char encoded[3];
        size_t count = 1U;
        if (is_unreserved(*p)) {
            encoded[0] = (char)*p;
        } else {
            encoded[0] = '%';
            encoded[1] = hex[*p >> 4];
            encoded[2] = hex[*p & 0x0fU];
            count = 3U;
        }
        if (*used + count >= cap) return false;
        memcpy(out + *used, encoded, count);
        *used += count;
        ++p;
    }
    out[*used] = '\0';
    return true;
}

ih_catalog_result_t ih_app_store_catalog_build_search_url(
    const char *term, const ih_storefront_t *storefront,
    char *output, size_t output_capacity)
{
    size_t length, used;
    int written;
    if (term == NULL || storefront == NULL || output == NULL ||
        output_capacity == 0U || !ih_storefront_is_valid(storefront))
        return IH_CATALOG_RESULT_INVALID_ARGUMENT;
    length = strlen(term);
    if (length == 0U || length > IH_APP_STORE_CATALOG_TERM_MAX)
        return IH_CATALOG_RESULT_INVALID_ARGUMENT;
    written = snprintf(output, output_capacity,
        "https://itunes.apple.com/search?term=");
    if (written < 0 || (size_t)written >= output_capacity)
        return IH_CATALOG_RESULT_BUFFER_TOO_SMALL;
    used = (size_t)written;
    if (!append_encoded(output, output_capacity, &used, term)) {
        output[0] = '\0';
        return IH_CATALOG_RESULT_BUFFER_TOO_SMALL;
    }
    written = snprintf(output + used, output_capacity - used,
        "&country=%s&entity=software&limit=50", storefront->country_code);
    if (written < 0 || (size_t)written >= output_capacity - used) {
        output[0] = '\0';
        return IH_CATALOG_RESULT_BUFFER_TOO_SMALL;
    }
    return IH_CATALOG_RESULT_OK;
}
