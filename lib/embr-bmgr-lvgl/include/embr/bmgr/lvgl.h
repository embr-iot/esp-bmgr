#pragma once

#include <embr/bmgr/constants.h>
#include <embr/bmgr/dev/fwd.h>
#include <embr/platform/freertos/mutex.h>
#include <embr/thunk.h>

#if __has_include(<esp_lvgl_port.h>) && defined(CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUPPORT)
#include <esp_lvgl_port.h>

#define EMBR_BMGR_LVGL 1

#include <esp_err.h>

namespace embr::lvgl {

esp_err_t init(
    const char* name = CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_NAME,
    lv_display_t** = nullptr);

inline esp_err_t init(lv_display_t** disp)
{
    return init(CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_NAME, disp);
}


lv_indev_t* add_touch(lv_display_t*,
    const bmgr::device<bmgr::constants::device_type_lcd_touch>&);

}

// 28OCT26 DEBT: Put thunk stuff elsewhere.  Its natural home is embr-lvgl, but I don't
// want to saddle that guy with embr dependency just yet
#ifdef CONFIG_EMBR_LVGL_THUNK
#define EMBR_LVGL_THUNK 1
namespace embr::lvgl::detail {

extern embr::layer1::thunk<
    CONFIG_EMBR_LVGL_THUNK_QUEUE_SIZE,
    embr::freertos::hw_mutex> thunk;

}

namespace embr::lvgl {

template <class F>
estd::errc async_call(F&& f)
{
    estd::errc err = detail::thunk.post(std::forward<F>(f));
    if(err != estd::errc{}) return err;
    lvgl_port_task_wake(LVGL_PORT_EVENT_ENCODER, nullptr);
    return {};
}

// DEBT: Needed due to https://github.com/malachi-iot/embr/issues/46
template <class... Args>
estd::errc async_call(void (*f)(Args...), Args&&...args)
{
    return async_call([f, ...args = std::forward<Args>(args)] { f(args...); });
}

}
#endif  // CONFIG_EMBR_LVGL_THUNK
#endif  // has_include