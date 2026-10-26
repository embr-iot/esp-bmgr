#pragma once

#include "../base.h"

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
#include <esp_board_manager_includes.h>
#endif

namespace embr::bmgr::dev {

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
class display_lcd
{
    dev_display_lcd_handles_t* handle_;
    dev_display_lcd_config_t* config_;

public:
    // 15SEP26 MB DEBT: Mismomer this should be 'populate' or something
    esp_err_t init(const char* name);

    dev_display_lcd_handles_t* handle() const { return handle_; }
    dev_display_lcd_config_t* config() const { return config_; }
};
#else
using display_lcd = detail::unsupported;
#endif

}

