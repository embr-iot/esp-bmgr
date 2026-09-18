#include <dev_display_lcd.h>

#include <esp_lcd_panel_ssd1681.h>

#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_io.h>

#include <driver/gpio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_check.h>
#include <esp_log.h>

static const char* TAG = "crowpanel_s3_eink_2_13";

extern "C" __attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(
    esp_lcd_panel_io_handle_t io,
    const esp_lcd_panel_dev_config_t* panel_config,
    esp_lcd_panel_handle_t* panel_handle)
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

    ESP_RETURN_ON_ERROR(
        esp_lcd_new_panel_ssd1681(io, &cfg, panel_handle),
        TAG, "Could not create ssd1681");

    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(*panel_handle),
        TAG, "Could not reset");

    ESP_LOGD(TAG, "Init");
    ESP_RETURN_ON_ERROR(
        esp_lcd_panel_init(*panel_handle),
        TAG, "Could not init");

    vTaskDelay(100 / portTICK_PERIOD_MS);

    ESP_LOGI(TAG, "Turning e-Paper display on...");
    ESP_RETURN_ON_ERROR(
        esp_lcd_panel_disp_on_off(*panel_handle, true),
        TAG, "Could not turn on");

    return ESP_OK;
    //return ESP_FAIL;
}