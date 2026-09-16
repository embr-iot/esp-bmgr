// Guidance from
// https://github.com/espressif/esp-board-manager/blob/a00b85b22c28831693529a6af01a1f842529ae3b/esp_board_manager/test_apps/main/test_dev_lcd_init.c

#include <embr/bmgr/dev_display_lcd.h>

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_lvgl_port.h>
#include <lvgl.h>

#include <esp_check.h>
#include <esp_log.h>

#include <string_view>

static const char* TAG = "embr::bmgr::lvgl";

#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
// 14SEP26 MB DEBT: Strangely, swapxy's conversion from:
// unsigned char -> unsigned int : 1 (bit field)
// triggers a narrowing conversion warning.  That's a pretty
// wide brush to paint a warning, when assigning to a bit field
// of a reduced size compared to an originating type.
#pragma GCC diagnostic ignored "-Wnarrowing"

#if CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_SPI_SUPPORT
//#error
#endif

#define LVGL_FALLBACK_BUF_LINES     40

using std::string_view;

extern "C" esp_err_t embr_lvgl_init(const char* name)
{
    embr::bmgr::dev_display_lcd dev;
    
    esp_err_t ret;

    if((ret = dev.init(name)) != ESP_OK)  return ret;

    constexpr lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();

    ESP_RETURN_ON_ERROR(
        lvgl_port_init(&lvgl_cfg),
        TAG, "Could not initialize LVGL");

    esp_lcd_panel_handle_t panel_handle = dev.handle()->panel_handle;
    esp_lcd_panel_io_handle_t io_handle = dev.handle()->io_handle;
    const dev_display_lcd_config_t* lcd_cfg = dev.config();

#ifdef CONFIG_EMBR_LVGL_PSRAM_FRAMEBUFFER
    const uint32_t lvgl_buffer_pixels = lcd_cfg->lcd_width * lcd_cfg->lcd_height;
    const bool lvgl_use_spiram = true;
    const bool lvgl_double_buffer = true;
#else
    const bool lvgl_use_spiram = false;
    const bool lvgl_double_buffer = false;
    uint32_t fallback_lines = lcd_cfg->lcd_height < LVGL_FALLBACK_BUF_LINES ? lcd_cfg->lcd_height : LVGL_FALLBACK_BUF_LINES;
    const uint32_t lvgl_buffer_pixels = lcd_cfg->lcd_width * fallback_lines;
#endif  /* CONFIG_SPIRAM */

    // DEBT: This is kinda-sorta SPI specific

    lvgl_port_display_cfg_t disp_cfg
    {
        .io_handle = io_handle,
        .panel_handle = panel_handle,
        .buffer_size = lvgl_buffer_pixels,
        .double_buffer = lvgl_double_buffer,
        .hres = lcd_cfg->lcd_width,
        .vres = lcd_cfg->lcd_height,
        .monochrome = false,
        .rotation
        {
            .swap_xy = lcd_cfg->swap_xy,
            .mirror_x = lcd_cfg->mirror_x,
            .mirror_y = lcd_cfg->mirror_y,
        },
        .flags
        {
            .buff_dma = !lvgl_use_spiram,
            .buff_spiram = lvgl_use_spiram,
#if LVGL_VERSION_MAJOR >= 9
            .swap_bytes = lcd_cfg->frame_format == DEV_DISPLAY_LCD_FRAME_FORMAT_RGB565_BE,
#endif
        }
    };

    [[maybe_unused]]
    lv_display_t* disp;
    string_view sub_type(lcd_cfg->sub_type);
    
    if(sub_type == ESP_BOARD_DEVICE_LCD_SUB_TYPE_RGB)
    {
        lvgl_port_display_rgb_cfg_t rgb_cfg
        {
            .flags
            {
                .bb_mode = lcd_cfg->sub_cfg.rgb.panel_config.bounce_buffer_size_px > 0,
                .avoid_tearing = lcd_cfg->sub_cfg.rgb.panel_config.num_fbs > 1,
            },
        };
        disp_cfg.flags.direct_mode = rgb_cfg.flags.avoid_tearing;

        disp = lvgl_port_add_disp_rgb(&disp_cfg, &rgb_cfg);
    }
    else if(sub_type == ESP_BOARD_DEVICE_LCD_SUB_TYPE_SPI)
    {
        disp = lvgl_port_add_disp(&disp_cfg);
    }
    else
        return ESP_ERR_NOT_SUPPORTED;

    if(disp)    return ESP_OK;

    ESP_ERROR_CHECK_WITHOUT_ABORT(lvgl_port_stop());
    ESP_ERROR_CHECK_WITHOUT_ABORT(lvgl_port_deinit());

    return ESP_FAIL;
}
