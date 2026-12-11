#ifndef IH_WCN3990_H
#define IH_WCN3990_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *chipset;
    const char *wlan_stack;
    const char *platform_layer;
    const char *linux_module;
    bool source_tree_identified;
    bool runtime_verified;
    bool xnu_backend_implemented;
} ih_wcn3990_profile_t;

/* Describes the source-tree target; it does not probe physical hardware. */
ih_wcn3990_profile_t ih_wcn3990_get_profile(void);

#ifdef __cplusplus
}
#endif

#endif
