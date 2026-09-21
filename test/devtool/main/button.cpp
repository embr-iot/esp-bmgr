#include <embr/bmgr/dev_button.h>
#include <embr/bmgr/dev_led_strip.h>
#include <embr/bmgr/iterator.h>

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
#include <embr/bmgr/lvgl.h>
#endif

#include <esp_log.h>

using namespace embr;

using led_strip_iterator = bmgr::device_iterator<bmgr::constants::device_type_led_strip>;

namespace {

const char* TAG = "embr::bmgr::devtool";

led_strip_iterator led_strip;

#if EMBR_BMGR_LVGL
void down()
{
    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(screen, lv_color_hex(0xF0F000), 0);
}

void up()
{
    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), 0);
}
#endif

void callback(void* arg, void* usr_data)
{
    auto button = static_cast<button_handle_t>(arg);

    auto name = static_cast<const char*>(usr_data);

    button_event_t event = iot_button_get_event(button);

    ESP_LOGI(TAG, "callback: %s (%s)", name, iot_button_get_event_str(event));

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
#endif

    switch(event)
    {
        case BUTTON_PRESS_DOWN:
#if EMBR_BMGR_LVGL
            lvgl::async_call(down);
#endif
            break;

        case BUTTON_PRESS_UP:
#if EMBR_BMGR_LVGL
            lvgl::async_call(up);
#endif
            break;

        default:
            abort();
    }
}

}

void buttons_init()
{
    using iterator = bmgr::device_name_iterator<bmgr::constants::device_type_button>;

    for(iterator it; it != iterator::end; ++it)
    {
        if constexpr(bmgr::dev_button::supported)
        {
            bmgr::dev_button dev(*it);

            ESP_ERROR_CHECK(dev.register_cb(BUTTON_PRESS_DOWN, callback, (void*)*it));
            ESP_ERROR_CHECK(dev.register_cb(BUTTON_PRESS_UP, callback, (void*)*it));
        }
        else
            ESP_LOGI(TAG, "Button: %s", *it);
    }
}