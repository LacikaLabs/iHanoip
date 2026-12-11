#include "../kernel/core/ih_memory.h"
#include "../boot/ih_boot.h"
#include "../drivers/core/ih_driver.h"
#include "../drivers/gpu/adreno/a618/ih_adreno618.h"
#include "../drivers/display/ih_display.h"
#include "../drivers/input/touch/ih_touch.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static ih_display_status_t mock_set_mode(void *context, const ih_display_mode_t *mode)
{
    unsigned *calls = (unsigned *)context;
    assert(mode->width == 800u);
    ++*calls;
    return IH_DISPLAY_OK;
}

static ih_display_status_t mock_present(void *context, const void *pixels,
                                        size_t byte_count, uint32_t stride)
{
    unsigned *calls = (unsigned *)context;
    assert(pixels != NULL);
    assert(byte_count == 800u * 600u * 4u);
    assert(stride == 800u * 4u);
    ++*calls;
    return IH_DISPLAY_OK;
}

static ih_touch_status_t mock_touch_report(void *context, const ih_touch_event_t *event)
{
    unsigned *calls = (unsigned *)context;
    assert(event != NULL);
    ++*calls;
    return IH_TOUCH_OK;
}

int main(void)
{
    ih_memory_range_t a = { 0x1000u, 0x1000u };
    ih_memory_range_t b = { 0x1800u, 0x100u };
    ih_memory_range_t c = { UINT64_MAX - 3u, 8u };
    ih_boot_handoff_t handoff = { IH_BOOT_MAGIC, IH_BOOT_HANDOFF_VERSION, 0x8000u, 2u, 0u };
    ih_driver_descriptor_t driver = { "display", 1u, 1u };
    ih_adreno_profile_t gpu;
    ih_display_mode_t mode = { 800u, 600u, 60u, 3200u, IH_PIXEL_FORMAT_RGBX8888 };
    ih_display_mode_t bad_stride = { 800u, 600u, 60u, 100u, IH_PIXEL_FORMAT_RGBX8888 };
    ih_display_panel_info_t panel;
    ih_display_backend_t backend;
    unsigned backend_calls = 0u;
    unsigned char framebuffer[800u * 600u * 4u];
    size_t framebuffer_bytes = 0u;
    ih_touch_device_t touch;
    ih_touch_config_t touch_config = { 1079u, 2399u, 10u };
    ih_touch_target_info_t touch_info;
    ih_touch_event_t touch_event = { 0u, 120u, 240u, 50u, IH_TOUCH_DOWN };
    unsigned touch_calls = 0u;

    assert(ih_memory_range_is_valid(a));
    assert(ih_memory_ranges_overlap(a, b));
    assert(!ih_memory_range_is_valid(c));
    assert(ih_boot_handoff_is_valid(&handoff));
    handoff.magic = 0;
    assert(!ih_boot_handoff_is_valid(&handoff));
    ih_driver_registry_reset();
    assert(ih_driver_register(&driver) == IH_DRIVER_OK);
    assert(ih_driver_register(&driver) == IH_DRIVER_DUPLICATE);
    assert(ih_driver_count() == 1u);
    assert(ih_driver_find("display") != NULL);
    assert(ih_driver_find("audio") == NULL);
    gpu = ih_adreno618_get_target_profile();
    assert(strcmp(gpu.marketing_name, "Qualcomm Adreno 618") == 0);
    assert(!gpu.hardware_detected);

    panel = ih_display_get_target_panel();
    assert(!panel.hardware_detected);
    assert(panel.width == 0u && panel.height == 0u);
    assert(ih_display_mode_validate(&mode) == IH_DISPLAY_OK);
    assert(ih_display_mode_validate(&bad_stride) == IH_DISPLAY_INVALID_MODE);
    assert(ih_display_framebuffer_size(&mode, &framebuffer_bytes) == IH_DISPLAY_OK);
    assert(framebuffer_bytes == sizeof(framebuffer));
    backend.context = &backend_calls;
    backend.set_mode = mock_set_mode;
    backend.present = mock_present;
    assert(ih_display_configure(&backend, &mode) == IH_DISPLAY_OK);
    assert(ih_display_present(&backend, &mode, framebuffer, sizeof(framebuffer)) == IH_DISPLAY_OK);
    assert(backend_calls == 2u);
    assert(ih_display_present(&backend, &mode, framebuffer, 16u) == IH_DISPLAY_INVALID_ARGUMENT);

    touch_info = ih_touch_get_target_info();
    assert(!touch_info.hardware_detected);
    assert(ih_touch_init(&touch, &touch_config) == IH_TOUCH_OK);
    assert(ih_touch_process(&touch, &touch_event, mock_touch_report, &touch_calls) == IH_TOUCH_OK);
    assert(touch.contacts[0].active);
    touch_event.phase = IH_TOUCH_MOVE;
    touch_event.x = 300u;
    assert(ih_touch_process(&touch, &touch_event, mock_touch_report, &touch_calls) == IH_TOUCH_OK);
    assert(touch.contacts[0].x == 300u);
    touch_event.phase = IH_TOUCH_UP;
    assert(ih_touch_process(&touch, &touch_event, mock_touch_report, &touch_calls) == IH_TOUCH_OK);
    assert(!touch.contacts[0].active);
    assert(touch_calls == 3u);
    assert(ih_touch_process(&touch, &touch_event, mock_touch_report, &touch_calls) == IH_TOUCH_CONTACT_NOT_ACTIVE);
    touch_event.id = 10u;
    assert(ih_touch_process(&touch, &touch_event, mock_touch_report, &touch_calls) == IH_TOUCH_INVALID_CONTACT);
    puts("iHanoip core tests: PASS");
    return 0;
}
