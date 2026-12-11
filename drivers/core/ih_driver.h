#ifndef IH_DRIVER_H
#define IH_DRIVER_H
#include <stddef.h>
#include <stdint.h>
#define IH_DRIVER_NAME_MAX 31u
#define IH_DRIVER_REGISTRY_CAPACITY 16u
typedef enum {
    IH_DRIVER_OK = 0, IH_DRIVER_INVALID_ARGUMENT = 1,
    IH_DRIVER_FULL = 2, IH_DRIVER_DUPLICATE = 3,
    IH_DRIVER_NOT_FOUND = 4
} ih_driver_status_t;
typedef struct {
    char name[IH_DRIVER_NAME_MAX + 1u];
    uint32_t class_id;
    uint32_t version;
} ih_driver_descriptor_t;
void ih_driver_registry_reset(void);
ih_driver_status_t ih_driver_register(const ih_driver_descriptor_t *descriptor);
const ih_driver_descriptor_t *ih_driver_find(const char *name);
size_t ih_driver_count(void);
#endif
