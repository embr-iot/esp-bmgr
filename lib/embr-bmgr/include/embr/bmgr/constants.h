#pragma once

#include <esp_board_manager_defs.h>

namespace embr::bmgr {

namespace constants {

inline constexpr char device_type_audio_codec[] = ESP_BOARD_DEVICE_TYPE_AUDIO_CODEC;
inline constexpr char device_type_button[] = ESP_BOARD_DEVICE_TYPE_BUTTON;
inline constexpr char device_type_display_lcd[] = ESP_BOARD_DEVICE_TYPE_DISPLAY_LCD;
inline constexpr char device_type_ethernet[] = ESP_BOARD_DEVICE_TYPE_ETHERNET;
inline constexpr char device_type_fs_spiffs[] = ESP_BOARD_DEVICE_TYPE_FS_SPIFFS;
inline constexpr char device_type_gpio_ctrl[] = ESP_BOARD_DEVICE_TYPE_GPIO_CTRL;
inline constexpr char device_type_knob[] = ESP_BOARD_DEVICE_TYPE_KNOB;
inline constexpr char device_type_lcd_touch[] = ESP_BOARD_DEVICE_TYPE_LCD_TOUCH;
inline constexpr char device_type_led_strip[] = ESP_BOARD_DEVICE_TYPE_LED_STRIP;
inline constexpr char device_type_ledc_ctrl[] = ESP_BOARD_DEVICE_TYPE_LEDC_CTRL;
inline constexpr char device_type_power_ctrl[] = ESP_BOARD_DEVICE_TYPE_POWER_CTRL;

}

}
