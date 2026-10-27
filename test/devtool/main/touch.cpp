#include <sdkconfig.h>

#ifdef CONFIG_EMBR_LVGL_INIT_TOUCH
#include <embr/lvgl/indev.h>
#include <embr/lvgl/obj_event.h>

#include <esp_lvgl_port.h>
#include <lvgl.h>

#include <esp_log.h>

namespace {

const char* TAG = "embr::bmgr::devtool";

struct touch_state
{
    unsigned presses = 0;
};

touch_state state;

}

// Logs screen coordinates of each touch press
void touch_init()
{
    if(!lvgl_port_lock(0))   return;

    embr::lvgl::add_event_cb(lv_screen_active(), [](lv_event_t* event, touch_state* s)
        {
            ++s->presses;

            if(auto point = embr::lvgl::get_point(event))
                ESP_LOGI(TAG, "touch: press %u at x=%d y=%d",
                    s->presses, (int)point->x, (int)point->y);
        },
        LV_EVENT_PRESSED, &state);

    lvgl_port_unlock();
}
#endif
