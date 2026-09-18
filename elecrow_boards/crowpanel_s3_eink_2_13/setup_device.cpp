#include <dev_display_lcd.h>

#include <driver/gpio.h>

#include <esp_lcd_panel_ssd1681.h>

#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_io.h>

extern "C" __attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(
    esp_lcd_panel_io_handle_t io,
    esp_lcd_panel_dev_config_t* panel_config, esp_lcd_panel_handle_t* ret_panel)
{
    esp_lcd_ssd1681_config_t epaper_ssd1681_config
    {
        .busy_gpio_num = 9,             // FIX: Bring this in from yaml config
        // NOTE: Enable this to reduce one buffer copy if you do not use swap-xy, mirror y or invert color
        // since those operations are not supported by ssd1681 and are implemented by software
        // Better use DMA-capable memory region, to avoid additional data copy
        .non_copy_mode = false,
    };

    gpio_install_isr_service(0);

    esp_lcd_panel_dev_config_t cfg = *panel_config;

    cfg.vendor_config = &epaper_ssd1681_config;

    // Seems to work but memory gets corrupted somehow
    return esp_lcd_new_panel_ssd1681(io, &cfg, ret_panel);
    //return ESP_FAIL;
}