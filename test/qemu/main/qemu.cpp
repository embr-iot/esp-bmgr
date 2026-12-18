#include <esp_log.h>
#include <esp_check.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_qemu_rgb.h>

#include <stdint.h>

#include "esp_board_manager.h"
#include "esp_board_manager_includes.h"

static const char* TAG = "qemu";

static constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

// Classic SMPTE-ish color bars on top, grayscale ramp on the bottom quarter.
// Rendered straight into the QEMU panel's frame buffer, then pushed with a single
// draw_bitmap: each draw_bitmap waits for QEMU's next display refresh (~30 ms)
static void draw_bars(esp_lcd_panel_handle_t panel, int w, int h)
{
    static const uint16_t bars[] =
    {
        rgb565(255, 255, 255), rgb565(255, 255, 0), rgb565(0, 255, 255), rgb565(0, 255, 0),
        rgb565(255, 0, 255),   rgb565(255, 0, 0),   rgb565(0, 0, 255),   rgb565(0, 0, 0),
    };
    constexpr int nbars = sizeof(bars) / sizeof(bars[0]);
    // Not the displayed surface: spare QEMU VRAM mapped into our address space. Using it as a
    // full-frame staging buffer costs no DRAM; draw_bitmap still copies it to the screen
    uint16_t* fb = nullptr;
    ESP_ERROR_CHECK(esp_lcd_rgb_qemu_get_frame_buffer(panel, (void**)&fb));

    const int split = h * 3 / 4;

    for(int y = 0; y < split; y++)
        for(int x = 0; x < w; x++)
            fb[y * w + x] = bars[x * nbars / w];

    for(int y = split; y < h; y++)
        for(int x = 0; x < w; x++)
        {
            uint8_t g = x * 255 / (w - 1);
            fb[y * w + x] = rgb565(g, g, g);
        }

    esp_lcd_panel_draw_bitmap(panel, 0, 0, w, h, fb);
}

extern "C" void app_main()
{
    ESP_ERROR_CHECK(esp_board_manager_init());
    esp_board_manager_print();

    dev_display_lcd_handles_t* lcd = nullptr;
    dev_display_lcd_config_t* cfg = nullptr;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle("display_lcd", (void**)&lcd));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("display_lcd", (void**)&cfg));

    ESP_LOGI(TAG, "display %ux%u, panel=%p", cfg->lcd_width, cfg->lcd_height, lcd->panel_handle);
    draw_bars(lcd->panel_handle, cfg->lcd_width, cfg->lcd_height);
    ESP_LOGI(TAG, "color bars drawn");
}
