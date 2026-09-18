#include <dev_display_lcd.h>

#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_io.h>

extern "C" __attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(
    esp_lcd_panel_io_handle_t io,
    const esp_lcd_panel_dev_config_t* panel_dev_config, esp_lcd_panel_handle_t* ret_panel)
{
    return ESP_FAIL;
}