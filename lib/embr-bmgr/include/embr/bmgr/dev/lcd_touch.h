#pragma once

#include "base.h"
#include "../constants.h"
#include "../iterator.h"

#include "fwd.h"

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
#include <dev_lcd_touch.h>
#endif

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
template <>
class device<constants::device_type_lcd_touch> : public detail::device<
    dev_lcd_touch_handles_t,
    // NOTE: Unproven whether dev_lcd_touch_config_t is the right guy, but probably
    // See https://docs.espressif.com/projects/esp-board-manager/en/latest/migration/migrate-to-0.6.html
    dev_lcd_touch_config_t>
{
    using base_type = detail::device<
        dev_lcd_touch_handles_t,
        dev_lcd_touch_config_t>;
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
using lcd_touch_iterator = device_iterator<bmgr::constants::device_type_lcd_touch>;

}

}
