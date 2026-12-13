#include "../include/ih_app_store_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    ih_storefront_t storefront;
    char url[IH_APP_STORE_CATALOG_URL_CAPACITY];
    ih_storefront_init(&storefront);
    assert(ih_app_store_catalog_build_search_url(
        "Pages & Numbers", &storefront, url, sizeof(url)) ==
        IH_CATALOG_RESULT_INVALID_ARGUMENT);
    assert(ih_storefront_set_country_code(&storefront, "sk"));
    assert(ih_app_store_catalog_build_search_url(
        "Pages & Numbers", &storefront, url, sizeof(url)) ==
        IH_CATALOG_RESULT_OK);
    assert(strcmp(url,
        "https://itunes.apple.com/search?term=Pages%20%26%20Numbers"
        "&country=SK&entity=software&limit=50") == 0);
    assert(ih_app_store_catalog_build_search_url(
        "", &storefront, url, sizeof(url)) ==
        IH_CATALOG_RESULT_INVALID_ARGUMENT);
    assert(ih_app_store_catalog_build_search_url(
        "Pages", &storefront, url, 12U) ==
        IH_CATALOG_RESULT_BUFFER_TOO_SMALL);
    puts("iHanoip Apple public catalog request tests: PASS");
    return 0;
}
