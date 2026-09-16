// Guidance from
// https://github.com/espressif/esp-board-manager/blob/2beb9b22b0892b343bd555a1ebc9929a7edce8fc/esp_friends_boards/esp32_s3_box_2/setup_device.c

#include <esp_lcd_panel_ops.h>
#include "esp_lcd_panel_io.h"
#include "dev_display_lcd.h"
#include "dev_button.h"
#include "esp_board_extra_func_entry.h"
#include "button_interface.h"
#include "esp_board_device.h"

#include <esp_check.h>
#include <esp_log.h>

static const char* TAG = "embr::bmgr";

// 14SEP26 DEBT: Adafruit ESP32 S3 TFT feather *always* has
// st7789 - just keeping the conditional parts anticipating
// some kind of refactor into a more reusable chunk of code,
// though that is seeming less and less likely

#if __has_include(<esp_lcd_panel_st7789.h>)
#define HAS_ST7789  1
#include "esp_lcd_panel_st7789.h"
#endif  /* __has_include(<esp_lcd_panel_st7789.h>) */

#if defined(HAS_ST7789)
__attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(
    esp_lcd_panel_io_handle_t io,
    const esp_lcd_panel_dev_config_t* panel_dev_config, esp_lcd_panel_handle_t* ret_panel)
{
    // Not sure why Espressif example does this.
    //esp_lcd_panel_dev_config_t panel_dev_cfg = {0};

    ESP_LOGD(TAG, "lcd_panel_factory_entry_t: entry");

    ESP_RETURN_ON_ERROR(
        esp_lcd_new_panel_st7789(io, panel_dev_config, ret_panel),
        TAG, "Couldn't init panel");

    return esp_lcd_panel_set_gap(*ret_panel, 40, 52);
}
#endif
