#ifndef IH_TOUCH_H
#define IH_TOUCH_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IH_TOUCH_ABI_VERSION 1u
#define IH_TOUCH_MAX_CONTACTS 10u

typedef enum {
    IH_TOUCH_OK = 0,
    IH_TOUCH_INVALID_ARGUMENT,
    IH_TOUCH_INVALID_CONFIG,
    IH_TOUCH_INVALID_CONTACT,
    IH_TOUCH_CONTACT_ALREADY_ACTIVE,
    IH_TOUCH_CONTACT_NOT_ACTIVE,
    IH_TOUCH_BACKEND_UNAVAILABLE,
    IH_TOUCH_BACKEND_ERROR
} ih_touch_status_t;

typedef enum {
    IH_TOUCH_DOWN = 1,
    IH_TOUCH_MOVE = 2,
    IH_TOUCH_UP = 3
} ih_touch_phase_t;

typedef struct {
    uint32_t max_x;
    uint32_t max_y;
    uint8_t max_contacts;
} ih_touch_config_t;

typedef struct {
    uint8_t id;
    uint32_t x;
    uint32_t y;
    uint16_t pressure;
    ih_touch_phase_t phase;
} ih_touch_event_t;

typedef struct {
    bool active;
    uint32_t x;
    uint32_t y;
    uint16_t pressure;
} ih_touch_contact_state_t;

typedef struct {
    ih_touch_config_t config;
    ih_touch_contact_state_t contacts[IH_TOUCH_MAX_CONTACTS];
    bool initialized;
} ih_touch_device_t;

typedef struct {
    const char *controller_name;
    bool hardware_detected;
    bool multitouch_supported;
} ih_touch_target_info_t;

typedef ih_touch_status_t (*ih_touch_report_fn)(void *context,
                                                const ih_touch_event_t *event);

ih_touch_target_info_t ih_touch_get_target_info(void);
ih_touch_status_t ih_touch_init(ih_touch_device_t *device,
                                const ih_touch_config_t *config);
ih_touch_status_t ih_touch_process(ih_touch_device_t *device,
                                   const ih_touch_event_t *event,
                                   ih_touch_report_fn report,
                                   void *context);
void ih_touch_reset(ih_touch_device_t *device);

#ifdef __cplusplus
}
#endif

#endif
