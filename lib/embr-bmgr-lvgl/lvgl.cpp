// Guidance from
// https://github.com/espressif/esp-board-manager/blob/a00b85b22c28831693529a6af01a1f842529ae3b/esp_board_manager/test_apps/main/test_dev_lcd_init.c

#include <embr/bmgr/iterator.h>
#include <embr/bmgr/lvgl.h>
#include <embr/bmgr/dev/display_lcd.h>
#include <embr/bmgr/dev/lcd_touch.h>

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_lvgl_port.h>
#include <lvgl.h>

#include <esp_check.h>
#include <esp_log.h>

#include <string_view>

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT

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

#if CONFIG_EMBR_LVGL_THUNK
namespace embr::lvgl::detail {

embr::layer1::thunk<
    CONFIG_EMBR_LVGL_THUNK_QUEUE_SIZE,
    embr::freertos::hw_mutex> thunk;

}

// EXPERIMENTAL
template <class Context>
static void worker(lv_indev_t* indev, lv_indev_data_t* data)
{
    // context not really used since a global thunk is appropriately matched
    // to the single LVGL worker task anyway
    [[maybe_unused]]
    auto context = static_cast<Context*>(lv_indev_get_user_data(indev));

    embr::lvgl::detail::thunk.poll();

    data->enc_diff = 0;
    data->state = LV_INDEV_STATE_RELEASED;
}

// EXPERIMENTAL
// Backchannel a worker queue into esp port lvgl task through a fake encoder
template <class Context = void>
static void fake_encoder_init(lv_display_t* disp, Context* context = nullptr)
{
    lv_indev_t* indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_ENCODER);
    lv_indev_set_read_cb(indev, worker<Context>);
    lv_indev_set_user_data(indev, context);
    lv_indev_set_display(indev, disp);
}
#else
static void fake_encoder_init(lv_display_t*, void* context = nullptr) {}
#endif

namespace embr::lvgl {

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
lv_indev_t* add_touch(lv_display_t* disp, const bmgr::dev::lcd_touch& touch)
{
    const lvgl_port_touch_cfg_t touch_cfg
    {
        .disp = disp,
        .handle = touch.touch_handle(),
    };

    return lvgl_port_add_touch(&touch_cfg);        
}
#endif

esp_err_t init(const char* name, lv_display_t** disp_out)
{
    bmgr::dev::display_lcd lcd;
    
    esp_err_t ret;

    if((ret = lcd.init(name)) != ESP_OK)  return ret;

    constexpr lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();

    ESP_RETURN_ON_ERROR(
        lvgl_port_init(&lvgl_cfg),
        TAG, "Could not initialize LVGL");

    esp_lcd_panel_handle_t panel_handle = lcd.handle()->panel_handle;
    esp_lcd_panel_io_handle_t io_handle = lcd.handle()->io_handle;
    const dev_display_lcd_config_t* lcd_cfg = lcd.config();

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

    lv_display_t* disp;
    string_view sub_type(lcd_cfg->sub_type);
    
#if CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_RGB_SUPPORT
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
#elif CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_SPI_SUPPORT
    if(sub_type == ESP_BOARD_DEVICE_LCD_SUB_TYPE_SPI)
    {
        disp = lvgl_port_add_disp(&disp_cfg);
    }
#else
#error Unsupported display type
#endif
    else
    {
        // DEBT: Need to goto a cleanup here and call deinit etc
        return ESP_ERR_NOT_SUPPORTED;
    }

    if(disp)
    {
        fake_encoder_init(disp);
        if(disp_out)    *disp_out = disp;
#ifdef CONFIG_EMBR_LVGL_INIT_TOUCH
        using namespace embr;
        using iterator = bmgr::device_iterator<bmgr::constants::device_type_lcd_touch>;

        iterator touch = iterator::begin();
        lvgl::add_touch(disp, *touch);
#endif
        return ESP_OK;
    }

    ESP_ERROR_CHECK_WITHOUT_ABORT(lvgl_port_stop());
    ESP_ERROR_CHECK_WITHOUT_ABORT(lvgl_port_deinit());

    return ESP_FAIL;
}

}   // namespace embr::lvgl

#endif