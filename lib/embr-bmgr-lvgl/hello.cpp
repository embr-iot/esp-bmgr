#include <embr/bmgr/lvgl.h>

#include <esp_lvgl_port.h>
#include <lvgl.h>

#include <esp_log.h>

static const char* TAG = "embr::esp-bmgr::lvgl";

// Small helper/synthetic test
// DEBT: Move this elsewhere eventually
void lvgl_hello()
{
    if(!lvgl_port_lock(0))   return;

    lv_obj_t* screen = lv_screen_active();

    ESP_LOGI(TAG, "lvgl_hello: screen=%p", screen);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x008080), 0);
    lv_obj_set_style_text_color(screen, lv_color_hex(0xffffff), 0);

    ESP_LOGD(TAG, "lvgl_hello: phase 1");

    lv_obj_t* label = lv_label_create(screen);
    lv_obj_set_align(label, LV_ALIGN_CENTER);
    lv_label_set_text(label, "Hello world");

    ESP_LOGI(TAG, "lvgl_hello: exit");

    lvgl_port_unlock();

#if EMBR_LVGL_THUNK
    embr::lvgl::async_call([label]() { lv_label_set_text(label, "Hello world!"); });
#endif
}
