#include <embr/bmgr/dev_display_lcd.h>

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_lvgl_port.h>
#include <lvgl.h>

#include <esp_check.h>
#include <esp_log.h>

static const char* TAG = "embr::bmgr::lvgl";

#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
// 14SEP26 MB DEBT: Strangely, swapxy's conversion from:
// unsigned char -> unsigned int : 1 (bit field)
// triggers a narrowing conversion warning.  That's a pretty
// wide brush to paint a warning, when assigning to a bit field
// of a reduced size compared to an originating type.
#pragma GCC diagnostic ignored "-Wnarrowing"

namespace embr::bmgr {

esp_err_t dev_display_lcd::init(const char* name)
{
    ESP_RETURN_ON_ERROR(
        esp_board_manager_get_device_handle(name, (void**)&handle_),
        TAG, "Could not acquire lcd handle");

    ESP_RETURN_ON_ERROR(
        esp_board_manager_get_device_config(name, (void **)&config_),
        TAG, "Could not acquire lcd config");

    constexpr lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();

    ESP_RETURN_ON_ERROR(
        lvgl_port_init(&lvgl_cfg),
        TAG, "Could not initialize LVGL");

    return ESP_OK;
}

}

#if CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_SPI_SUPPORT
//#error
#endif

extern "C" esp_err_t embr_lvgl_init(const char* name)
{
    embr::bmgr::dev_display_lcd dev;
    
    esp_err_t ret;

    if((ret = dev.init(name)) != ESP_OK)  return ret;

    esp_lcd_panel_handle_t panel_handle = dev.handle()->panel_handle;
    esp_lcd_panel_io_handle_t io_handle = dev.handle()->io_handle;
    dev_display_lcd_config_t* lcd_cfg = dev.config();

    uint32_t lvgl_buffer_pixels = lcd_cfg->lcd_width * 40;
    bool lvgl_double_buffer = true;
    bool lvgl_use_spiram = false;

    // DEBT: This is kinda-sorta SPI specific

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io_handle,
        .panel_handle = panel_handle,
        .buffer_size = lvgl_buffer_pixels,
        .double_buffer = lvgl_double_buffer,
        .hres = lcd_cfg->lcd_width,
        .vres = lcd_cfg->lcd_height,
        .monochrome = false,
        .rotation = {
            .swap_xy = lcd_cfg->swap_xy,
            .mirror_x = lcd_cfg->mirror_x,
            .mirror_y = lcd_cfg->mirror_y,
        },
        .flags = {
            .buff_dma = !lvgl_use_spiram,
            .buff_spiram = lvgl_use_spiram,
#if LVGL_VERSION_MAJOR >= 9
            .swap_bytes = lcd_cfg->frame_format == DEV_DISPLAY_LCD_FRAME_FORMAT_RGB565_BE,
#endif  /* LVGL_VERSION_MAJOR >= 9 */
        }
    };

    lv_display_t* disp = lvgl_port_add_disp(&disp_cfg);

    return ESP_OK;
}
