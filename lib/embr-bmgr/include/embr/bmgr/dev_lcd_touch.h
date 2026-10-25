#pragma once

#include "base.h"
#include "constants.h"

namespace embr::bmgr {

// UNTESTED

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
template <>
class dev<constants::device_type_lcd_touch> : public detail::dev<
    dev_lcd_touch_handles_t,
    void>
{
    using base_type = detail::dev<
        dev_lcd_touch_handles_t,
        void>;

public:
    static constexpr const char* type = constants::device_type_lcd_touch;

    esp_lcd_touch_handle_t touch_handle() const
    {
        return base_type::handle_->touch_handle;
    }
};
#else
template <>
class dev<constants::device_type_lcd_touch> : public detail::unsupported {};
#endif

using dev_lcd_touch = dev<constants::device_type_lcd_touch>;

}
