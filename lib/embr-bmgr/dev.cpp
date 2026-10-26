#include <sdkconfig.h>

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT

#include "embr/bmgr/dev/display_lcd.h"

#include <esp_check.h>

static const char* TAG = "embr::bmgr";

namespace embr::bmgr::dev {

esp_err_t display_lcd::init(const char* name)
{
    ESP_RETURN_ON_ERROR(
        esp_board_manager_get_device_handle(name, (void**)&handle_),
        TAG, "Could not acquire lcd handle");

    ESP_RETURN_ON_ERROR(
        esp_board_manager_get_device_config(name, (void **)&config_),
        TAG, "Could not acquire lcd config");

    return ESP_OK;
}

}
#endif
