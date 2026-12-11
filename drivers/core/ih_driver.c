#include "ih_driver.h"
#include <stdbool.h>
#include <string.h>
static ih_driver_descriptor_t g_drivers[IH_DRIVER_REGISTRY_CAPACITY];
static size_t g_count;
static bool valid_name(const char *name)
{
    size_t i;
    if (name == NULL || name[0] == '\0') return false;
    for (i = 0; i <= IH_DRIVER_NAME_MAX; ++i) {
        if (name[i] == '\0') return true;
    }
    return false;
}
void ih_driver_registry_reset(void)
{
    memset(g_drivers, 0, sizeof(g_drivers));
    g_count = 0;
}
const ih_driver_descriptor_t *ih_driver_find(const char *name)
{
    size_t i;
    if (!valid_name(name)) return NULL;
    for (i = 0; i < g_count; ++i)
        if (strcmp(g_drivers[i].name, name) == 0) return &g_drivers[i];
    return NULL;
}
ih_driver_status_t ih_driver_register(const ih_driver_descriptor_t *descriptor)
{
    size_t length;
    if (descriptor == NULL || !valid_name(descriptor->name))
        return IH_DRIVER_INVALID_ARGUMENT;
    if (ih_driver_find(descriptor->name) != NULL) return IH_DRIVER_DUPLICATE;
    if (g_count >= IH_DRIVER_REGISTRY_CAPACITY) return IH_DRIVER_FULL;
    length = strlen(descriptor->name);
    memcpy(g_drivers[g_count].name, descriptor->name, length + 1u);
    g_drivers[g_count].class_id = descriptor->class_id;
    g_drivers[g_count].version = descriptor->version;
    ++g_count;
    return IH_DRIVER_OK;
}
size_t ih_driver_count(void) { return g_count; }
