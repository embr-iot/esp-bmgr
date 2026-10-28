#include <sdkconfig.h>

#ifdef CONFIG_EMBR_LVGL_INIT_TOUCH
#include <embr/lvgl/indev.h>
#include <embr/lvgl/obj.h>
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
    using namespace embr::lvgl;

    if(!lvgl_port_lock(0))   return;

    object screen = lv_screen_active();

    screen.add_event_cb([](lv_event_t* event, touch_state* s)
        {
            [[maybe_unused]]
            object screen = lv_screen_active();

            ++s->presses;

            // Pressed always comes from an indev, so crash if not
            lv_point_t point = get_point(event).value();

            ESP_LOGI(TAG, "touch: press %u at x=%d y=%d",
                s->presses, (int)point.x, (int)point.y);
        },
        LV_EVENT_PRESSED, &state);

    screen.add_event_cb([](lv_event_t* event)
        {
            [[maybe_unused]]
            object screen = lv_screen_active();

        },
        LV_EVENT_RELEASED);

    lvgl_port_unlock();
}
#endif
