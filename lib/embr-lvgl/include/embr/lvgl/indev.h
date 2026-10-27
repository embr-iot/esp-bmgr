#pragma once

// Mirrors lvgl/indev/lv_indev.h

#include <lvgl.h>

#include <optional>

namespace embr::lvgl::inline wrapper {

inline lv_point_t get_point(const lv_indev_t* indev)
{
    lv_point_t point;
    lv_indev_get_point(indev, &point);
    return point;
}

// Point of indev which triggered event, nullopt if event has no indev
inline std::optional<lv_point_t> get_point(lv_event_t* event)
{
    const lv_indev_t* indev = lv_event_get_indev(event);
    if(indev == nullptr)    return std::nullopt;
    return get_point(indev);
}

}
