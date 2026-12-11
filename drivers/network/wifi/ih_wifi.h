#ifndef IH_WIFI_H
#define IH_WIFI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IH_WIFI_ABI_VERSION 1u
#define IH_WIFI_SSID_MAX 32u
#define IH_WIFI_PSK_MAX 63u
#define IH_WIFI_MAX_SCAN_RESULTS 32u

typedef enum {
    IH_WIFI_OK = 0,
    IH_WIFI_INVALID_ARGUMENT,
    IH_WIFI_INVALID_STATE,
    IH_WIFI_INVALID_DATA,
    IH_WIFI_BACKEND_UNAVAILABLE,
    IH_WIFI_BACKEND_ERROR
} ih_wifi_status_t;

typedef enum {
    IH_WIFI_SECURITY_OPEN = 0,
    IH_WIFI_SECURITY_WPA2_PERSONAL = 1,
    IH_WIFI_SECURITY_WPA3_PERSONAL = 2,
    IH_WIFI_SECURITY_UNKNOWN = 255
} ih_wifi_security_t;

typedef enum {
    IH_WIFI_STATE_OFF = 0,
    IH_WIFI_STATE_IDLE,
    IH_WIFI_STATE_SCANNING,
    IH_WIFI_STATE_CONNECTING,
    IH_WIFI_STATE_CONNECTED,
    IH_WIFI_STATE_ERROR
} ih_wifi_state_t;

typedef struct {
    uint8_t bytes[IH_WIFI_SSID_MAX];
    uint8_t length;
} ih_wifi_ssid_t;

typedef struct {
    uint8_t bytes[6];
} ih_wifi_bssid_t;

typedef struct {
    ih_wifi_ssid_t ssid;
    ih_wifi_bssid_t bssid;
    int16_t signal_dbm;
    uint8_t channel;
    ih_wifi_security_t security;
} ih_wifi_scan_result_t;

typedef struct {
    const char *chipset_name;
    bool hardware_detected;
    bool firmware_available;
} ih_wifi_target_info_t;

typedef struct {
    void *context;
    ih_wifi_status_t (*start_scan)(void *context);
    ih_wifi_status_t (*connect)(void *context, const ih_wifi_ssid_t *ssid,
                                ih_wifi_security_t security,
                                const uint8_t *credential, size_t credential_length);
    ih_wifi_status_t (*disconnect)(void *context);
} ih_wifi_backend_t;

typedef struct {
    ih_wifi_state_t state;
    uint32_t scan_generation;
    uint8_t result_count;
    ih_wifi_scan_result_t results[IH_WIFI_MAX_SCAN_RESULTS];
    bool initialized;
} ih_wifi_device_t;

ih_wifi_target_info_t ih_wifi_get_target_info(void);
ih_wifi_status_t ih_wifi_init(ih_wifi_device_t *device);
ih_wifi_status_t ih_wifi_begin_scan(ih_wifi_device_t *device,
                                    const ih_wifi_backend_t *backend);
ih_wifi_status_t ih_wifi_add_scan_result(ih_wifi_device_t *device,
                                         const ih_wifi_scan_result_t *result);
ih_wifi_status_t ih_wifi_finish_scan(ih_wifi_device_t *device);
ih_wifi_status_t ih_wifi_connect(ih_wifi_device_t *device,
                                 const ih_wifi_backend_t *backend,
                                 const ih_wifi_ssid_t *ssid,
                                 ih_wifi_security_t security,
                                 const uint8_t *credential,
                                 size_t credential_length);
ih_wifi_status_t ih_wifi_mark_connected(ih_wifi_device_t *device);
ih_wifi_status_t ih_wifi_disconnect(ih_wifi_device_t *device,
                                    const ih_wifi_backend_t *backend);

#ifdef __cplusplus
}
#endif

#endif
