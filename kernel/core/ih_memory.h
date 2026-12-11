#ifndef IH_MEMORY_H
#define IH_MEMORY_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint64_t base; uint64_t size; } ih_memory_range_t;
/* Rejects empty ranges and ranges whose end would overflow uint64_t. */
bool ih_memory_range_is_valid(ih_memory_range_t range);
bool ih_memory_ranges_overlap(ih_memory_range_t a, ih_memory_range_t b);
#endif
