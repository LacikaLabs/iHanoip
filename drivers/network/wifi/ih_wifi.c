#include "ih_wifi.h"

#include <string.h>

ih_wifi_target_info_t ih_wifi_get_target_info(void)
{
    ih_wifi_target_info_t info = {
        "Moto G60 Wi-Fi chipset (identification pending)",
        false,
        false
    };
    return info;
}

ih_wifi_status_t ih_wifi_init(ih_wifi_device_t *device)
{
    if (device == NULL)
        return IH_WIFI_INVALID_ARGUMENT;
    memset(device, 0, sizeof(*device));
    device->state = IH_WIFI_STATE_IDLE;
    device->initialized = true;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_begin_scan(ih_wifi_device_t *device,
                                    const ih_wifi_backend_t *backend)
{
    ih_wifi_status_t status;
    if (device == NULL || !device->initialized)
        return IH_WIFI_INVALID_STATE;
    if (device->state != IH_WIFI_STATE_IDLE &&
        device->state != IH_WIFI_STATE_CONNECTED)
        return IH_WIFI_INVALID_STATE;
    if (backend == NULL || backend->start_scan == NULL)
        return IH_WIFI_BACKEND_UNAVAILABLE;

    status = backend->start_scan(backend->context);
    if (status != IH_WIFI_OK)
        return IH_WIFI_BACKEND_ERROR;

    device->result_count = 0u;
    ++device->scan_generation;
    device->state = IH_WIFI_STATE_SCANNING;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_add_scan_result(ih_wifi_device_t *device,
                                         const ih_wifi_scan_result_t *result)
{
    if (device == NULL || result == NULL)
        return IH_WIFI_INVALID_ARGUMENT;
    if (!device->initialized || device->state != IH_WIFI_STATE_SCANNING)
        return IH_WIFI_INVALID_STATE;
    if (result->ssid.length > IH_WIFI_SSID_MAX ||
        result->channel == 0u || result->channel > 233u ||
        result->signal_dbm > 0 || result->signal_dbm < -127 ||
        result->security == IH_WIFI_SECURITY_UNKNOWN)
        return IH_WIFI_INVALID_DATA;
    if (device->result_count >= IH_WIFI_MAX_SCAN_RESULTS)
        return IH_WIFI_INVALID_STATE;

    device->results[device->result_count++] = *result;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_finish_scan(ih_wifi_device_t *device)
{
    if (device == NULL || !device->initialized)
        return IH_WIFI_INVALID_STATE;
    if (device->state != IH_WIFI_STATE_SCANNING)
        return IH_WIFI_INVALID_STATE;
    device->state = IH_WIFI_STATE_IDLE;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_connect(ih_wifi_device_t *device,
                                 const ih_wifi_backend_t *backend,
                                 const ih_wifi_ssid_t *ssid,
                                 ih_wifi_security_t security,
                                 const uint8_t *credential,
                                 size_t credential_length)
{
    ih_wifi_status_t status;
    if (device == NULL || ssid == NULL)
        return IH_WIFI_INVALID_ARGUMENT;
    if (!device->initialized ||
        (device->state != IH_WIFI_STATE_IDLE &&
         device->state != IH_WIFI_STATE_CONNECTED))
        return IH_WIFI_INVALID_STATE;
    if (ssid->length == 0u || ssid->length > IH_WIFI_SSID_MAX)
        return IH_WIFI_INVALID_DATA;
    if (security != IH_WIFI_SECURITY_OPEN &&
        security != IH_WIFI_SECURITY_WPA2_PERSONAL &&
        security != IH_WIFI_SECURITY_WPA3_PERSONAL)
        return IH_WIFI_INVALID_DATA;
    if (security == IH_WIFI_SECURITY_OPEN) {
        if (credential_length != 0u || credential != NULL)
            return IH_WIFI_INVALID_DATA;
    } else if (credential == NULL || credential_length < 8u ||
               credential_length > IH_WIFI_PSK_MAX) {
        return IH_WIFI_INVALID_DATA;
    }
    if (backend == NULL || backend->connect == NULL)
        return IH_WIFI_BACKEND_UNAVAILABLE;

    status = backend->connect(backend->context, ssid, security,
                              credential, credential_length);
    if (status != IH_WIFI_OK)
        return IH_WIFI_BACKEND_ERROR;
    device->state = IH_WIFI_STATE_CONNECTING;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_mark_connected(ih_wifi_device_t *device)
{
    if (device == NULL || !device->initialized ||
        device->state != IH_WIFI_STATE_CONNECTING)
        return IH_WIFI_INVALID_STATE;
    device->state = IH_WIFI_STATE_CONNECTED;
    return IH_WIFI_OK;
}

ih_wifi_status_t ih_wifi_disconnect(ih_wifi_device_t *device,
                                    const ih_wifi_backend_t *backend)
{
    ih_wifi_status_t status;
    if (device == NULL || !device->initialized ||
        (device->state != IH_WIFI_STATE_CONNECTED &&
         device->state != IH_WIFI_STATE_CONNECTING))
        return IH_WIFI_INVALID_STATE;
    if (backend == NULL || backend->disconnect == NULL)
        return IH_WIFI_BACKEND_UNAVAILABLE;

    status = backend->disconnect(backend->context);
    if (status != IH_WIFI_OK)
        return IH_WIFI_BACKEND_ERROR;
    device->state = IH_WIFI_STATE_IDLE;
    return IH_WIFI_OK;
}
