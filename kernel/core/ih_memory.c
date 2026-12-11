#include "ih_memory.h"
#include <stdint.h>
bool ih_memory_range_is_valid(ih_memory_range_t range)
{
    return range.size != 0 && range.base <= UINT64_MAX - range.size;
}
bool ih_memory_ranges_overlap(ih_memory_range_t a, ih_memory_range_t b)
{
    if (!ih_memory_range_is_valid(a) || !ih_memory_range_is_valid(b)) return false;
    return a.base < b.base + b.size && b.base < a.base + a.size;
}
