#include <embr/bmgr/dev_button.h>
#include <embr/bmgr/iterator.h>

#include <embr/bmgr/lvgl.h>

#include <esp_log.h>

using namespace embr;

namespace {

const char* TAG = "embr::bmgr::devtool";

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

    ESP_LOGI(TAG, "callback: %s", name);

#if EMBR_BMGR_LVGL
    switch(event)
    {
        case BUTTON_PRESS_DOWN:
            lvgl::async_call(down);
            break;

        case BUTTON_PRESS_UP:
            lvgl::async_call(up);
            break;

        default:
            abort();
    }
#endif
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