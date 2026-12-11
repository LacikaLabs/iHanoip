#ifndef IH_DISPLAY_H
#define IH_DISPLAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IH_DISPLAY_DRIVER_ABI 1u
#define IH_DISPLAY_MAX_DIMENSION 16384u

typedef enum {
    IH_DISPLAY_OK = 0,
    IH_DISPLAY_INVALID_ARGUMENT,
    IH_DISPLAY_UNSUPPORTED_FORMAT,
    IH_DISPLAY_INVALID_MODE,
    IH_DISPLAY_OVERFLOW,
    IH_DISPLAY_BACKEND_UNAVAILABLE,
    IH_DISPLAY_BACKEND_ERROR
} ih_display_status_t;

typedef enum {
    IH_PIXEL_FORMAT_RGBX8888 = 1,
    IH_PIXEL_FORMAT_BGRX8888 = 2,
    IH_PIXEL_FORMAT_RGB565 = 3
} ih_pixel_format_t;

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t refresh_hz;
    uint32_t stride_bytes;
    ih_pixel_format_t pixel_format;
} ih_display_mode_t;

typedef struct {
    const char *name;
    uint32_t width;
    uint32_t height;
    uint32_t physical_width_mm;
    uint32_t physical_height_mm;
    bool hardware_detected;
} ih_display_panel_info_t;

typedef struct {
    void *context;
    ih_display_status_t (*set_mode)(void *context, const ih_display_mode_t *mode);
    ih_display_status_t (*present)(void *context, const void *pixels,
                                   size_t byte_count, uint32_t stride_bytes);
} ih_display_backend_t;

/* Describes the target only; dimensions remain unknown until verified. */
ih_display_panel_info_t ih_display_get_target_panel(void);
ih_display_status_t ih_display_mode_validate(const ih_display_mode_t *mode);
ih_display_status_t ih_display_framebuffer_size(const ih_display_mode_t *mode,
                                                size_t *size_out);
ih_display_status_t ih_display_configure(const ih_display_backend_t *backend,
                                         const ih_display_mode_t *mode);
ih_display_status_t ih_display_present(const ih_display_backend_t *backend,
                                       const ih_display_mode_t *mode,
                                       const void *pixels, size_t byte_count);

#ifdef __cplusplus
}
#endif

#endif
