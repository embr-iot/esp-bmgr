/*
 * Panel factory for the QEMU virtual ESP32 RGB display.
 *
 * dev_display_lcd's SPI path calls lcd_panel_factory_entry_t to build the
 * concrete panel. We return the memory mapped panel from
 * espressif/esp_lcd_qemu_rgb (wrapped, see below) instead and neuter the
 * (decoy) SPI panel IO. Size comes from the device's x_max/y_max in
 * board_devices.yaml.
 */

#include "esp_board_device.h"
#include "esp_log.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_dev.h"

#if __has_include(<esp_lcd_qemu_rgb.h>)
#include <stdlib.h>
#include <string.h>
#include "esp_lcd_panel_io_interface.h"
#include "esp_lcd_panel_interface.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_qemu_rgb.h"
#include "dev_display_lcd.h"

#define QEMU_LCD_DEVICE_NAME  "display_lcd"

static const char *TAG = "QEMU_GFX_SETUP_DEVICE";

/* The QEMU panel draws synchronously into the virtual frame buffer. But
 * consumers such as esp_lvgl_port expect an *asynchronous* completion: they
 * hook the panel IO's on_color_trans_done callback and only then tell LVGL the
 * flush is finished. Nothing would ever fire it for the QEMU panel, so LVGL
 * stalls after its first flush. (Tried pushing a dummy transfer through the
 * decoy SPI IO to make it fire the callback: QEMU never completes SPI master
 * transactions, so it never does.)
 *
 * So the decoy panel IO's register_event_callbacks is patched in place to
 * remember the callback (esp_lcd_panel_io_t is a public vtable struct), and
 * this wrapper panel forwards everything to the QEMU panel, then fires the
 * remembered on_color_trans_done itself. */
typedef struct {
    esp_lcd_panel_t            base;   /* must be first */
    esp_lcd_panel_handle_t     inner;
    esp_lcd_panel_io_handle_t  io;
} qemu_gfx_panel_t;

static esp_lcd_panel_io_color_trans_done_cb_t s_trans_done_cb;
static void *s_trans_done_ctx;

static esp_err_t io_register_event_callbacks(esp_lcd_panel_io_t *io, const esp_lcd_panel_io_callbacks_t *cbs, void *user_ctx)
{
    (void)io;
    s_trans_done_cb = cbs ? cbs->on_color_trans_done : NULL;
    s_trans_done_ctx = user_ctx;
    return ESP_OK;
}

static esp_err_t wrap_del(esp_lcd_panel_t *p)
{
    qemu_gfx_panel_t *w = __containerof(p, qemu_gfx_panel_t, base);
    esp_err_t ret = esp_lcd_panel_del(w->inner);
    free(w);
    return ret;
}
static esp_err_t wrap_reset(esp_lcd_panel_t *p) { return esp_lcd_panel_reset(__containerof(p, qemu_gfx_panel_t, base)->inner); }
static esp_err_t wrap_init(esp_lcd_panel_t *p) { return esp_lcd_panel_init(__containerof(p, qemu_gfx_panel_t, base)->inner); }
static esp_err_t wrap_invert(esp_lcd_panel_t *p, bool v) { return esp_lcd_panel_invert_color(__containerof(p, qemu_gfx_panel_t, base)->inner, v); }
static esp_err_t wrap_mirror(esp_lcd_panel_t *p, bool x, bool y) { return esp_lcd_panel_mirror(__containerof(p, qemu_gfx_panel_t, base)->inner, x, y); }
static esp_err_t wrap_swap(esp_lcd_panel_t *p, bool s) { return esp_lcd_panel_swap_xy(__containerof(p, qemu_gfx_panel_t, base)->inner, s); }
static esp_err_t wrap_gap(esp_lcd_panel_t *p, int x, int y) { return esp_lcd_panel_set_gap(__containerof(p, qemu_gfx_panel_t, base)->inner, x, y); }
static esp_err_t wrap_onoff(esp_lcd_panel_t *p, bool on) { return esp_lcd_panel_disp_on_off(__containerof(p, qemu_gfx_panel_t, base)->inner, on); }

static esp_err_t wrap_draw_bitmap(esp_lcd_panel_t *p, int x0, int y0, int x1, int y1, const void *data)
{
    qemu_gfx_panel_t *w = __containerof(p, qemu_gfx_panel_t, base);
    esp_err_t ret = esp_lcd_panel_draw_bitmap(w->inner, x0, y0, x1, y1, data);
    if (ret == ESP_OK && s_trans_done_cb) {
        esp_lcd_panel_io_event_data_t evt;
        memset(&evt, 0, sizeof(evt));
        s_trans_done_cb(w->io, &evt, s_trans_done_ctx);
    }
    return ret;
}

__attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(esp_lcd_panel_io_handle_t io, const esp_lcd_panel_dev_config_t *panel_dev_config, esp_lcd_panel_handle_t *ret_panel)
{
    dev_display_lcd_config_t *lcd_cfg = NULL;
    esp_err_t ret = esp_board_device_get_config(QEMU_LCD_DEVICE_NAME, (void **)&lcd_cfg);
    if (ret != ESP_OK || lcd_cfg == NULL) {
        ESP_LOGE(TAG, "Could not read '%s' config: %s", QEMU_LCD_DEVICE_NAME, esp_err_to_name(ret));
        return ESP_FAIL;
    }

    const esp_lcd_rgb_qemu_config_t qemu_cfg = {
        .width  = lcd_cfg->lcd_width,
        .height = lcd_cfg->lcd_height,
        .bpp    = panel_dev_config->bits_per_pixel == 32 ? RGB_QEMU_BPP_32 : RGB_QEMU_BPP_16,
    };
    ESP_LOGI(TAG, "QEMU RGB panel %lux%lu @ %dbpp", (unsigned long)qemu_cfg.width, (unsigned long)qemu_cfg.height, (int)qemu_cfg.bpp);

    esp_lcd_panel_handle_t inner = NULL;
    ret = esp_lcd_new_rgb_qemu(&qemu_cfg, &inner);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "esp_lcd_new_rgb_qemu failed: %s (only works inside Espressif's QEMU)", esp_err_to_name(ret));
        return ret;
    }

    qemu_gfx_panel_t *w = calloc(1, sizeof(*w));
    if (w == NULL) {
        esp_lcd_panel_del(inner);
        return ESP_ERR_NO_MEM;
    }
    w->inner = inner;
    w->io = io;
    ((esp_lcd_panel_io_t *)io)->register_event_callbacks = io_register_event_callbacks;
    w->base.del = wrap_del;
    w->base.reset = wrap_reset;
    w->base.init = wrap_init;
    w->base.draw_bitmap = wrap_draw_bitmap;
    w->base.invert_color = wrap_invert;
    w->base.mirror = wrap_mirror;
    w->base.swap_xy = wrap_swap;
    w->base.set_gap = wrap_gap;
    w->base.disp_on_off = wrap_onoff;
    *ret_panel = &w->base;
    return ESP_OK;
}
#endif  /* __has_include(<esp_lcd_qemu_rgb.h>) */
