#pragma once

#include <embr/platform/freertos/mutex.h>
#include <embr/thunk.h>

#include <esp_lvgl_port.h>

#include <esp_err.h>

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t embr_lvgl_init(const char* name = CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_NAME);


#ifdef __cplusplus
}
#endif

#if CONFIG_EMBR_LVGL_THUNK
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

}
#endif