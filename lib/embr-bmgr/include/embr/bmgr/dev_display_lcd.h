#pragma once

#include "base.h"

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
class dev_display_lcd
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
using dev_display_lcd = detail::unsupported;
#endif

}

