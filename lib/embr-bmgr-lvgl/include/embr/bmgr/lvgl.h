#pragma once

#include <esp_err.h>

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t embr_lvgl_init(const char* name = CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_NAME);


#ifdef __cplusplus
}
#endif