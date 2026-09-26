#pragma once

#include "base.h"
#include "constants.h"
#include "fwd.h"

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
template <>
class dev<constants::device_type_button> : public detail::dev<
    dev_button_handles_t,
    dev_button_config_t>
{
    using base_type = detail::dev<
        dev_button_handles_t,
        dev_button_config_t>;

public:
    static constexpr const char* type = constants::device_type_button;

    dev() = default;
    dev(const char* name)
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
class dev<constants::device_type_button> : public detail::unsupported {};
#endif

using dev_button = dev<constants::device_type_button>;

}
