#include "ih_wcn3990_xnu.h"

#include <stddef.h>
#include <string.h>

static void ih_wcn3990_xnu_rollback(ih_wcn3990_xnu_device_t *device)
{
    if (device->transport_active) {
        device->ops.transport_stop(device->ops.context);
        device->transport_active = false;
    }

    if (device->power_active) {
        device->ops.power_off(device->ops.context);
        device->power_active = false;
    }
}

ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_init(ih_wcn3990_xnu_device_t *device,
                    const ih_wcn3990_xnu_ops_t *ops)
{
    if (device == NULL || ops == NULL ||
        ops->power_on == NULL ||
        ops->firmware_start == NULL ||
        ops->transport_start == NULL ||
        ops->transport_stop == NULL ||
        ops->power_off == NULL) {
        return IH_WCN3990_XNU_INVALID_ARGUMENT;
    }

    memset(device, 0, sizeof(*device));
    device->ops = *ops;
    device->state = IH_WCN3990_XNU_OFF;
    return IH_WCN3990_XNU_OK;
}

ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_probe(ih_wcn3990_xnu_device_t *device)
{
    if (device == NULL) {
        return IH_WCN3990_XNU_INVALID_ARGUMENT;
    }
    if (device->state != IH_WCN3990_XNU_OFF) {
        return IH_WCN3990_XNU_INVALID_STATE;
    }

    /* Real IOKit matching and resource validation remain future work. */
    device->state = IH_WCN3990_XNU_DISCOVERED;
    return IH_WCN3990_XNU_OK;
}

ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_start(ih_wcn3990_xnu_device_t *device)
{
    ih_wcn3990_xnu_status_t status;

    if (device == NULL) {
        return IH_WCN3990_XNU_INVALID_ARGUMENT;
    }
    if (device->state != IH_WCN3990_XNU_DISCOVERED) {
        return IH_WCN3990_XNU_INVALID_STATE;
    }

    status = device->ops.power_on(device->ops.context);
    if (status != IH_WCN3990_XNU_OK) {
        device->state = IH_WCN3990_XNU_FAILED;
        return IH_WCN3990_XNU_OPERATION_FAILED;
    }
    device->power_active = true;
    device->state = IH_WCN3990_XNU_POWERED;

    status = device->ops.firmware_start(device->ops.context);
    if (status != IH_WCN3990_XNU_OK) {
        ih_wcn3990_xnu_rollback(device);
        device->state = IH_WCN3990_XNU_FAILED;
        return IH_WCN3990_XNU_OPERATION_FAILED;
    }
    device->state = IH_WCN3990_XNU_FIRMWARE_READY;

    status = device->ops.transport_start(device->ops.context);
    if (status != IH_WCN3990_XNU_OK) {
        ih_wcn3990_xnu_rollback(device);
        device->state = IH_WCN3990_XNU_FAILED;
        return IH_WCN3990_XNU_OPERATION_FAILED;
    }
    device->transport_active = true;
    device->state = IH_WCN3990_XNU_RUNNING;
    return IH_WCN3990_XNU_OK;
}

ih_wcn3990_xnu_status_t
ih_wcn3990_xnu_stop(ih_wcn3990_xnu_device_t *device)
{
    if (device == NULL) {
        return IH_WCN3990_XNU_INVALID_ARGUMENT;
    }
    if (device->state != IH_WCN3990_XNU_RUNNING &&
        device->state != IH_WCN3990_XNU_FAILED &&
        device->state != IH_WCN3990_XNU_POWERED &&
        device->state != IH_WCN3990_XNU_FIRMWARE_READY) {
        return IH_WCN3990_XNU_INVALID_STATE;
    }

    ih_wcn3990_xnu_rollback(device);
    device->state = IH_WCN3990_XNU_DISCOVERED;
    return IH_WCN3990_XNU_OK;
}
