#ifndef IH_WCN3990_XNU_H
#define IH_WCN3990_XNU_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Portable lifecycle contract for the future XNU/IOKit WCN3990 provider.
 * No register map, bus operations, firmware names, or power sequence are
 * assumed here; those require confirmation from the matching device sources.
 */

typedef enum {
    IH_WCN3990_XNU_OK = 0,
    IH_WCN3990_XNU_INVALID_ARGUMENT,
    IH_WCN3990_XNU_INVALID_STATE,
    IH_WCN3990_XNU_OPERATION_FAILED
} ih_wcn3990_xnu_status_t;

typedef enum {
    IH_WCN3990_XNU_OFF = 0,
    IH_WCN3990_XNU_DISCOVERED,
    IH_WCN3990_XNU_POWERED,
    IH_WCN3990_XNU_FIRMWARE_READY,
    IH_WCN3990_XNU_RUNNING,
    IH_WCN3990_XNU_FAILED
} ih_wcn3990_xnu_state_t;

typedef struct {
    void *context;
    ih_wcn3990_xnu_status_t (*power_on)(void *context);
    ih_wcn3990_xnu_status_t (*firmware_start)(void *context);
    ih_wcn3990_xnu_status_t (*transport_start)(void *context);
    void (*transport_stop)(void *context);
    void (*power_off)(void *context);
} ih_wcn3990_xnu_ops_t;

typedef struct {
    ih_wcn3990_xnu_state_t state;
    ih_wcn3990_xnu_ops_t ops;
    bool transport_active;
    bool power_active;
} ih_wcn3990_xnu_device_t;

/* Initialize a software instance; this does not touch physical hardware. */
ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_init(ih_wcn3990_xnu_device_t *device,
                    const ih_wcn3990_xnu_ops_t *ops);

/* Mark the target discovered after a future IOKit match/resource check. */
ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_probe(ih_wcn3990_xnu_device_t *device);

/* Run power, firmware and transport stages through supplied platform hooks. */
ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_start(ih_wcn3990_xnu_device_t *device);

/* Stop transport and power down using only successfully-started stages. */
ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_stop(ih_wcn3990_xnu_device_t *device);

#ifdef __cplusplus
}
#endif

#endif
