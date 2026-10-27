#pragma once

#include "base.h"
#include "../constants.h"

#include "fwd.h"

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
#include <dev_lcd_touch.h>
#endif

namespace embr::bmgr {

// UNTESTED

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
template <>
class device<constants::device_type_lcd_touch> : public detail::device<
    dev_lcd_touch_handles_t,
    void>
{
    using base_type = detail::device<
        dev_lcd_touch_handles_t,
        void>;
    using base_type::handle_;

public:
    static constexpr const char* type = constants::device_type_lcd_touch;

    esp_lcd_touch_handle_t touch_handle() const
    {
        return handle_->touch_handle;
    }

    esp_lcd_panel_io_handle_t io_handle() const
    {
        return handle_->io_handle;
    }
};
#else
template <>
class device<constants::device_type_lcd_touch> : public detail::unsupported {};
#endif

namespace dev {

using lcd_touch = device<constants::device_type_lcd_touch>;

}

}
