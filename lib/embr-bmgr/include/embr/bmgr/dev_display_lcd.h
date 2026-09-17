#pragma once

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

namespace embr::bmgr {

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

}

