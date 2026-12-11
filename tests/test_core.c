#include "../kernel/core/ih_memory.h"
#include "../boot/ih_boot.h"
#include "../drivers/core/ih_driver.h"
#include "../drivers/gpu/adreno/a618/ih_adreno618.h"
#include "../drivers/display/ih_display.h"
#include "../drivers/input/touch/ih_touch.h"
#include "../drivers/network/wifi/ih_wifi.h"
#include "../drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990.h"
#include "../drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990_xnu.h"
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

static ih_wifi_status_t mock_wifi_scan(void *context)
{
    ++*(unsigned *)context;
    return IH_WIFI_OK;
}

static ih_wifi_status_t mock_wifi_connect(void *context, const ih_wifi_ssid_t *ssid,
                                          ih_wifi_security_t security,
                                          const uint8_t *credential, size_t length)
{
    ++*(unsigned *)context;
    assert(ssid->length == 4u);
    assert(security == IH_WIFI_SECURITY_WPA2_PERSONAL);
    assert(credential != NULL && length == 8u);
    return IH_WIFI_OK;
}

static ih_wifi_status_t mock_wifi_disconnect(void *context)
{
    ++*(unsigned *)context;
    return IH_WIFI_OK;
}

typedef struct {
    unsigned power_on;
    unsigned firmware_start;
    unsigned transport_start;
    unsigned transport_stop;
    unsigned power_off;
} ih_wcn3990_xnu_mock_t;

static ih_wcn3990_xnu_status_t mock_wcn3990_power_on(void *context)
{
    ++((ih_wcn3990_xnu_mock_t *)context)->power_on;
    return IH_WCN3990_XNU_OK;
}

static ih_wcn3990_xnu_status_t mock_wcn3990_firmware_start(void *context)
{
    ++((ih_wcn3990_xnu_mock_t *)context)->firmware_start;
    return IH_WCN3990_XNU_OK;
}

static ih_wcn3990_xnu_status_t mock_wcn3990_transport_start(void *context)
{
    ++((ih_wcn3990_xnu_mock_t *)context)->transport_start;
    return IH_WCN3990_XNU_OK;
}

static void mock_wcn3990_transport_stop(void *context)
{
    ++((ih_wcn3990_xnu_mock_t *)context)->transport_stop;
}

static void mock_wcn3990_power_off(void *context)
{
    ++((ih_wcn3990_xnu_mock_t *)context)->power_off;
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
    ih_wifi_device_t wifi;
    ih_wifi_target_info_t wifi_info;
    ih_wcn3990_profile_t wifi_chip;
    ih_wifi_backend_t wifi_backend;
    ih_wifi_scan_result_t scan_result;
    ih_wifi_ssid_t ssid = { { 'T', 'e', 's', 't' }, 4u };
    const uint8_t credential[8] = { 't','e','s','t','p','a','s','s' };
    unsigned wifi_calls = 0u;
    ih_wcn3990_xnu_device_t xnu_wifi;
    ih_wcn3990_xnu_ops_t xnu_ops;
    ih_wcn3990_xnu_mock_t xnu_mock = { 0u, 0u, 0u, 0u, 0u };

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
    assert(strcmp(gpu.gpu_model, "Adreno618v1") == 0);
    assert(strcmp(gpu.compatible, "qcom,kgsl-3d0") == 0);
    assert(strcmp(gpu.platform_device, "5000000.qcom,kgsl-3d0") == 0);
    assert(strcmp(gpu.gmu_compatible, "qcom,gpu-gmu") == 0);
    assert(strcmp(gpu.iommu_compatible, "qcom,kgsl-smmu-v2") == 0);
    assert(strcmp(gpu.resource_names[0], "kgsl_3d0_reg_memory") == 0);
    assert(strcmp(gpu.resource_names[3], "qfprom_memory") == 0);
    assert(gpu.minimum_frequency_hz == 180000000u);
    assert(gpu.maximum_frequency_hz == 800000000u);
    assert(gpu.hardware_detected && gpu.device_tree_node_enabled);
    assert(gpu.kgsl_driver_bound && gpu.gmu_present && gpu.iommu_present);
    assert(!gpu.command_submission_available && !gpu.xnu_backend_implemented);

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

    wifi_info = ih_wifi_get_target_info();
    wifi_chip = ih_wcn3990_get_profile();
    assert(strcmp(wifi_info.chipset_name, "Qualcomm WCN3990 (device-tree identified)") == 0);
    assert(!wifi_info.hardware_detected && !wifi_info.firmware_available);
    assert(strcmp(wifi_chip.chipset, "Qualcomm WCN3990") == 0);
    assert(strcmp(wifi_chip.wlan_stack, "QCA CLD3") == 0);
    assert(strcmp(wifi_chip.platform_layer, "Qualcomm ICNSS") == 0);
    assert(!wifi_chip.runtime_verified && !wifi_chip.xnu_backend_implemented);
    assert(ih_wifi_init(&wifi) == IH_WIFI_OK);
    wifi_backend.context = &wifi_calls;
    wifi_backend.start_scan = mock_wifi_scan;
    wifi_backend.connect = mock_wifi_connect;
    wifi_backend.disconnect = mock_wifi_disconnect;
    assert(ih_wifi_begin_scan(&wifi, &wifi_backend) == IH_WIFI_OK);
    memset(&scan_result, 0, sizeof(scan_result));
    scan_result.ssid = ssid;
    scan_result.signal_dbm = -45;
    scan_result.channel = 6u;
    scan_result.security = IH_WIFI_SECURITY_WPA2_PERSONAL;
    assert(ih_wifi_add_scan_result(&wifi, &scan_result) == IH_WIFI_OK);
    assert(wifi.result_count == 1u);
    assert(ih_wifi_finish_scan(&wifi) == IH_WIFI_OK);
    assert(ih_wifi_connect(&wifi, &wifi_backend, &ssid, IH_WIFI_SECURITY_WPA2_PERSONAL,
                           credential, sizeof(credential)) == IH_WIFI_OK);
    assert(ih_wifi_mark_connected(&wifi) == IH_WIFI_OK);
    assert(ih_wifi_disconnect(&wifi, &wifi_backend) == IH_WIFI_OK);
    assert(wifi.state == IH_WIFI_STATE_IDLE);
    assert(wifi_calls == 3u);

    xnu_ops.context = &xnu_mock;
    xnu_ops.power_on = mock_wcn3990_power_on;
    xnu_ops.firmware_start = mock_wcn3990_firmware_start;
    xnu_ops.transport_start = mock_wcn3990_transport_start;
    xnu_ops.transport_stop = mock_wcn3990_transport_stop;
    xnu_ops.power_off = mock_wcn3990_power_off;
    assert(ih_wcn3990_xnu_init(&xnu_wifi, &xnu_ops) == IH_WCN3990_XNU_OK);
    assert(ih_wcn3990_xnu_probe(&xnu_wifi) == IH_WCN3990_XNU_OK);
    assert(ih_wcn3990_xnu_start(&xnu_wifi) == IH_WCN3990_XNU_OK);
    assert(xnu_wifi.state == IH_WCN3990_XNU_RUNNING);
    assert(ih_wcn3990_xnu_stop(&xnu_wifi) == IH_WCN3990_XNU_OK);
    assert(xnu_wifi.state == IH_WCN3990_XNU_DISCOVERED);
    assert(xnu_mock.power_on == 1u);
    assert(xnu_mock.firmware_start == 1u);
    assert(xnu_mock.transport_start == 1u);
    assert(xnu_mock.transport_stop == 1u);
    assert(xnu_mock.power_off == 1u);

    puts("iHanoip core tests: PASS");
    return 0;
}
