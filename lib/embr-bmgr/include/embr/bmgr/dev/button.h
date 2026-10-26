#pragma once

#include "../base.h"
#include "../constants.h"
#include "fwd.h"

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
#include <dev_button.h>
#endif

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
template <>
class device<constants::device_type_button> : public detail::device<
    dev_button_handles_t,
    dev_button_config_t>
{
    using base_type = detail::device<
        dev_button_handles_t,
        dev_button_config_t>;

public:
    static constexpr const char* type = constants::device_type_button;

    device() = default;
    device(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }

    // Useful for GPIO, not so much for adc_group
    esp_err_t register_cb(button_event_t event, button_cb_t cb,
        void* usr_data = nullptr) const
    {
        // TODO: Consider a warning or assert that we only have one button handle
        return iot_button_register_cb(base_type::handle()->button_handles[0],
            event, nullptr, cb, usr_data);
    }
};
#else
template <>
class device<constants::device_type_button> : public detail::unsupported {};
#endif

namespace dev {

using button = device<constants::device_type_button>;

}

}
