#pragma once

#include <esp_board_manager_defs.h>

namespace embr::bmgr {

namespace constants {

inline constexpr char device_type_button[] = ESP_BOARD_DEVICE_TYPE_BUTTON;
inline constexpr char device_type_display_lcd[] = ESP_BOARD_DEVICE_TYPE_DISPLAY_LCD;
inline constexpr char device_type_led_strip[] = ESP_BOARD_DEVICE_TYPE_LED_STRIP;

}

}
