#include "../include/ih_storefront.h"

static bool is_ascii_letter(char value)
{
    return (value >= 'A' && value <= 'Z') ||
           (value >= 'a' && value <= 'z');
}

static char to_upper_ascii(char value)
{
    if (value >= 'a' && value <= 'z') {
        return (char)(value - ('a' - 'A'));
    }
    return value;
}

void ih_storefront_init(ih_storefront_t *storefront)
{
    if (storefront == 0) {
        return;
    }
    storefront->country_code[0] = '\0';
    storefront->country_code[1] = '\0';
    storefront->country_code[2] = '\0';
    storefront->is_set = false;
}

bool ih_storefront_set_country_code(ih_storefront_t *storefront,
                                    const char country_code[2])
{
    if (storefront == 0 || country_code == 0 ||
        !is_ascii_letter(country_code[0]) ||
        !is_ascii_letter(country_code[1])) {
        return false;
    }

    storefront->country_code[0] = to_upper_ascii(country_code[0]);
    storefront->country_code[1] = to_upper_ascii(country_code[1]);
    storefront->country_code[2] = '\0';
    storefront->is_set = true;
    return true;
}

bool ih_storefront_is_valid(const ih_storefront_t *storefront)
{
    return storefront != 0 && storefront->is_set &&
           is_ascii_letter(storefront->country_code[0]) &&
           is_ascii_letter(storefront->country_code[1]) &&
           storefront->country_code[2] == '\0';
}
