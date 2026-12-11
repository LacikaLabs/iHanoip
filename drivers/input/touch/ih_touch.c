#include "ih_touch.h"

#include <stddef.h>
#include <string.h>

ih_touch_target_info_t ih_touch_get_target_info(void)
{
    ih_touch_target_info_t info = {
        "Moto G60 touchscreen controller (identification pending)",
        false,
        false
    };
    return info;
}

ih_touch_status_t ih_touch_init(ih_touch_device_t *device,
                                const ih_touch_config_t *config)
{
    if (device == NULL || config == NULL)
        return IH_TOUCH_INVALID_ARGUMENT;
    if (config->max_x == 0u || config->max_y == 0u ||
        config->max_contacts == 0u ||
        config->max_contacts > IH_TOUCH_MAX_CONTACTS)
        return IH_TOUCH_INVALID_CONFIG;

    memset(device, 0, sizeof(*device));
    device->config = *config;
    device->initialized = true;
    return IH_TOUCH_OK;
}

void ih_touch_reset(ih_touch_device_t *device)
{
    if (device != NULL)
        memset(device, 0, sizeof(*device));
}

ih_touch_status_t ih_touch_process(ih_touch_device_t *device,
                                   const ih_touch_event_t *event,
                                   ih_touch_report_fn report,
                                   void *context)
{
    ih_touch_contact_state_t *contact;
    ih_touch_status_t status;

    if (device == NULL || event == NULL)
        return IH_TOUCH_INVALID_ARGUMENT;
    if (!device->initialized)
        return IH_TOUCH_INVALID_CONFIG;
    if (event->id >= device->config.max_contacts)
        return IH_TOUCH_INVALID_CONTACT;
    if (event->phase != IH_TOUCH_DOWN &&
        event->phase != IH_TOUCH_MOVE &&
        event->phase != IH_TOUCH_UP)
        return IH_TOUCH_INVALID_CONTACT;
    if (event->x > device->config.max_x || event->y > device->config.max_y)
        return IH_TOUCH_INVALID_CONTACT;

    contact = &device->contacts[event->id];
    if (event->phase == IH_TOUCH_DOWN && contact->active)
        return IH_TOUCH_CONTACT_ALREADY_ACTIVE;
    if ((event->phase == IH_TOUCH_MOVE || event->phase == IH_TOUCH_UP) &&
        !contact->active)
        return IH_TOUCH_CONTACT_NOT_ACTIVE;
    if (report == NULL)
        return IH_TOUCH_BACKEND_UNAVAILABLE;

    status = report(context, event);
    if (status != IH_TOUCH_OK)
        return IH_TOUCH_BACKEND_ERROR;

    if (event->phase == IH_TOUCH_UP) {
        memset(contact, 0, sizeof(*contact));
    } else {
        contact->active = true;
        contact->x = event->x;
        contact->y = event->y;
        contact->pressure = event->pressure;
    }
    return IH_TOUCH_OK;
}
