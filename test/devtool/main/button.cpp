#include <embr/bmgr/dev/button.h>
#include <embr/bmgr/dev/led_strip.h>
#include <embr/bmgr/iterator.h>

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT

// EXPERIMENTAL
#include <embr/bmgr/dev/ledc_ctrl.h>

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
#include <embr/bmgr/lvgl.h>
#endif

#include <esp_log.h>

using namespace embr;

using led_strip_iterator = bmgr::device_iterator<bmgr::constants::device_type_led_strip>;

namespace {

const char* TAG = "embr::bmgr::devtool";

// Need to = begin() later because at startup time bmgr overall init hasn't yet
// happened
[[maybe_unused]] led_strip_iterator led_strip;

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

    switch(event)
    {
        case BUTTON_PRESS_DOWN:
#if EMBR_BMGR_LVGL
            lvgl::async_call(down);
#endif
#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
            led_strip->set_pixel(0, 0, 255, 0);
            led_strip->refresh();
#endif

            break;

        case BUTTON_PRESS_UP:
#if EMBR_BMGR_LVGL
            lvgl::async_call(up);
#endif
#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
            led_strip->set_pixel(0, 0, 0, 0);
            led_strip->refresh();
#endif
            break;

        default:
            abort();
    }
}

}

void buttons_init()
{
#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
    led_strip = led_strip_iterator::begin();
    assert(led_strip != led_strip_iterator::end());
    ESP_LOGD(TAG, "button_init: using led_strip '%s'", led_strip->name());
#endif

    using iterator = bmgr::device_name_iterator<bmgr::constants::device_type_button>;

    for(iterator it; it != iterator::end(); ++it)
    {
        if constexpr(bmgr::dev::button::supported)
        {
            bmgr::dev::button button(*it);

            ESP_ERROR_CHECK(button.register_cb(BUTTON_PRESS_DOWN, callback, (void*)*it));
            ESP_ERROR_CHECK(button.register_cb(BUTTON_PRESS_UP, callback, (void*)*it));
        }
        else
            ESP_LOGI(TAG, "Button: %s", *it);
    }
}

#endif // CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
