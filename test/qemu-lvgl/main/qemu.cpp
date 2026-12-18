// qemu_esp32_gfx + embr-bmgr-lvgl: LVGL through the bmgr display_lcd device
#include <esp_log.h>
#include <esp_board_manager.h>
#include <embr/bmgr/lvgl.h>
#include <lvgl.h>

static const char* TAG = "qemu-lvgl";

extern "C" void app_main()
{
    ESP_ERROR_CHECK(esp_board_manager_init());
    ESP_ERROR_CHECK(embr::lvgl::init("display_lcd"));

    lv_obj_t* arc = nullptr;

    if(lvgl_port_lock(0))
    {
        lv_obj_t* screen = lv_screen_active();
        lv_obj_set_style_bg_color(screen, lv_color_hex(0x003060), 0);

        lv_obj_t* label = lv_label_create(screen);
        lv_obj_set_style_text_color(label, lv_color_hex(0xffffff), 0);
        lv_label_set_text(label, "bmgr + LVGL on QEMU");
        lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 20);

        arc = lv_arc_create(screen);
        lv_arc_set_value(arc, 70);
        lv_obj_center(arc);

        lv_obj_t* bar = lv_bar_create(screen);
        lv_bar_set_value(bar, 60, LV_ANIM_OFF);
        lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, -20);

        lvgl_port_unlock();
    }
    ESP_LOGI(TAG, "ui created");

    // Animate the arc so a frozen flush pipeline is obvious
    for(int n = 0;; n = (n + 10) % 100)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        if(lvgl_port_lock(0))
        {
            lv_arc_set_value(arc, n);
            lvgl_port_unlock();
        }
    }
}
