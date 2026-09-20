#pragma once

#include "base.h"

namespace embr::bmgr {

// EXPERIMENTAL
struct dev_led_strip_traits :
    dev_traits<
        dev_led_strip_handles_t,
        dev_led_strip_config_t>
{
    static constexpr const char type[] = ESP_BOARD_DEVICE_TYPE_LED_STRIP;
};

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
class dev_led_strip : public detail::dev<
    dev_led_strip_handles_t,
    dev_led_strip_config_t>
{
public:
    dev_led_strip() = default;
    dev_led_strip(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }
};
#else
using dev_led_strip = detail::unsupported;
#endif

}

