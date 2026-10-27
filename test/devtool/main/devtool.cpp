#include <sdkconfig.h>

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
#include <embr/bmgr/lvgl.h>
#endif

#include <embr/bmgr/dev/lcd_touch.h>
#include <embr/bmgr/iterator.h>

#include <console_simple_init.h>

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_event.h>
#include <esp_log.h>
#include <nvs_flash.h>

void lvgl_hello();
void audio_init();
void buttons_init();

extern "C" void app_main(void)
{
    esp_board_manager_print_board_info();

    ESP_ERROR_CHECK(esp_board_manager_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
    buttons_init();
#endif

#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
    audio_init();
#endif

#ifdef CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT
    [[maybe_unused]]    lv_display_t* disp;

    if(embr_lvgl_init(CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_NAME, &disp) == ESP_OK)
    {
#ifdef CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
        using namespace embr;
        using iterator = bmgr::device_iterator<bmgr::constants::device_type_lcd_touch>;

        iterator touch = iterator::begin();
        lvgl::add_touch(disp, *touch);
#endif
        lvgl_hello();
    }
#endif

    ESP_ERROR_CHECK(console_cmd_init());

    // Register any other plugin command added to your project
    ESP_ERROR_CHECK(console_cmd_all_register());

    ESP_ERROR_CHECK(console_cmd_start());
}
