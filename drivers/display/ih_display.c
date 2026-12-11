#include "ih_display.h"

#include <limits.h>

static uint32_t bytes_per_pixel(ih_pixel_format_t format)
{
    switch (format) {
    case IH_PIXEL_FORMAT_RGBX8888:
    case IH_PIXEL_FORMAT_BGRX8888:
        return 4u;
    case IH_PIXEL_FORMAT_RGB565:
        return 2u;
    default:
        return 0u;
    }
}

ih_display_panel_info_t ih_display_get_target_panel(void)
{
    ih_display_panel_info_t panel = {
        "Moto G60 internal display (panel identification pending)",
        0u, 0u, 0u, 0u, false
    };
    return panel;
}

ih_display_status_t ih_display_mode_validate(const ih_display_mode_t *mode)
{
    uint32_t pixel_bytes;
    uint64_t minimum_stride;

    if (mode == NULL)
        return IH_DISPLAY_INVALID_ARGUMENT;
    if (mode->width == 0u || mode->height == 0u ||
        mode->width > IH_DISPLAY_MAX_DIMENSION ||
        mode->height > IH_DISPLAY_MAX_DIMENSION ||
        mode->refresh_hz == 0u)
        return IH_DISPLAY_INVALID_MODE;

    pixel_bytes = bytes_per_pixel(mode->pixel_format);
    if (pixel_bytes == 0u)
        return IH_DISPLAY_UNSUPPORTED_FORMAT;

    minimum_stride = (uint64_t)mode->width * pixel_bytes;
    if (minimum_stride > UINT32_MAX ||
        mode->stride_bytes < (uint32_t)minimum_stride)
        return IH_DISPLAY_INVALID_MODE;

    return IH_DISPLAY_OK;
}

ih_display_status_t ih_display_framebuffer_size(const ih_display_mode_t *mode,
                                                size_t *size_out)
{
    ih_display_status_t status;

    if (size_out == NULL)
        return IH_DISPLAY_INVALID_ARGUMENT;
    *size_out = 0u;
    status = ih_display_mode_validate(mode);
    if (status != IH_DISPLAY_OK)
        return status;
    if ((size_t)mode->height > SIZE_MAX / (size_t)mode->stride_bytes)
        return IH_DISPLAY_OVERFLOW;

    *size_out = (size_t)mode->height * (size_t)mode->stride_bytes;
    return IH_DISPLAY_OK;
}

ih_display_status_t ih_display_configure(const ih_display_backend_t *backend,
                                         const ih_display_mode_t *mode)
{
    ih_display_status_t status = ih_display_mode_validate(mode);
    if (status != IH_DISPLAY_OK)
        return status;
    if (backend == NULL || backend->set_mode == NULL)
        return IH_DISPLAY_BACKEND_UNAVAILABLE;
    return backend->set_mode(backend->context, mode);
}

ih_display_status_t ih_display_present(const ih_display_backend_t *backend,
                                       const ih_display_mode_t *mode,
                                       const void *pixels, size_t byte_count)
{
    size_t required_size;
    ih_display_status_t status;

    if (pixels == NULL)
        return IH_DISPLAY_INVALID_ARGUMENT;
    status = ih_display_framebuffer_size(mode, &required_size);
    if (status != IH_DISPLAY_OK)
        return status;
    if (byte_count < required_size)
        return IH_DISPLAY_INVALID_ARGUMENT;
    if (backend == NULL || backend->present == NULL)
        return IH_DISPLAY_BACKEND_UNAVAILABLE;

    return backend->present(backend->context, pixels, required_size,
                            mode->stride_bytes);
}
