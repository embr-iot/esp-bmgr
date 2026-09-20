#include <embr/bmgr/dev_button.h>
#include <embr/bmgr/iterator.h>

#include <esp_log.h>

using namespace embr;

namespace {

const char* TAG = "embr::bmgr::devtool";

void callback(void* arg, void* usr_data)
{
    auto button = static_cast<button_handle_t>(arg);

    auto name = static_cast<const char*>(usr_data);

    button_event_t event = iot_button_get_event(button);

    ESP_LOGI(TAG, "callback: %s", name);
}

}

void buttons_init()
{
    using iterator = bmgr::device_name_iterator<bmgr::constants::device_type_button>;
    constexpr iterator end = iterator::null;
    iterator it;

    for(; it != end; ++it)
    {
        if constexpr(bmgr::dev_button::supported)
        {
            bmgr::dev_button dev(*it);

            ESP_ERROR_CHECK(dev.register_cb(BUTTON_PRESS_DOWN, callback, (void*)*it));
        }
        else
            ESP_LOGI(TAG, "Button: %s", *it);
    }
}