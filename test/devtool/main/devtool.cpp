#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_log.h>

extern "C" void app_main(void)
{
    ESP_ERROR_CHECK(esp_board_manager_init());
}
