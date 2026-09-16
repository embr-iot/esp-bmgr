#pragma once

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <string_view>

namespace embr::bmgr {

// 14SEP26 MB DEBT: Refactor put this out into a discrete embr-bmgr lib
// As frequently pops up, PGESP-74 concerns interfere with that
class dev_display_lcd
{
    dev_display_lcd_handles_t* handle_;
    dev_display_lcd_config_t* config_;

public:
    // 15SEP26 MB DEBT: Mismomer this should be 'populate' or something
    esp_err_t init(const char* name);

    dev_display_lcd_handles_t* handle() const { return handle_; }
    dev_display_lcd_config_t* config() const { return config_; }

    std::string_view sub_type() const { return config_->sub_type; }
};

}

