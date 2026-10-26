#pragma once

#include "../base.h"
#include "../constants.h"
#include "fwd.h"

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
#include <dev_led_strip.h>
#endif

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
// EXPERIMENTAL
struct dev_led_strip_traits :
    dev_traits<
        dev_led_strip_handles_t,
        dev_led_strip_config_t>
{
    static constexpr const char type[] = ESP_BOARD_DEVICE_TYPE_LED_STRIP;
};

template <>
class device<constants::device_type_led_strip> : public detail::device<
    dev_led_strip_handles_t,
    dev_led_strip_config_t>
{
    using base_type = detail::device<
        dev_led_strip_handles_t,
        dev_led_strip_config_t>;
    using base_type::handle_;

public:
    static constexpr const char* type = constants::device_type_led_strip;

    device() = default;
    device(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }

    esp_err_t set_pixel(uint32_t index, uint32_t r, uint32_t g, uint32_t b) const
    {
        return led_strip_set_pixel(handle_->strip_handle, index, r, g, b);
    }

    esp_err_t refresh() const
    {
        return led_strip_refresh(handle_->strip_handle);
    }
};
#else
template <>
class device<constants::device_type_led_strip> : public detail::unsupported {};
#endif

namespace dev {

using led_strip = device<constants::device_type_led_strip>;

}

}

