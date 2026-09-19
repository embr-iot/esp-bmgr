#pragma once

#include <esp_board_device.h>
#include <esp_board_manager_defs.h>

namespace embr::bmgr {

namespace constants {

// DEBT: I remember one more thing needs to happen to make these one-and-only-true
// locations.  Not super important since we aren't actually grabbing their address
// but for cleanliness give them the single-address treatment anyway
constexpr char device_type_button[] = ESP_BOARD_DEVICE_TYPE_BUTTON;
constexpr char device_type_display_lcd[] = ESP_BOARD_DEVICE_TYPE_DISPLAY_LCD;
constexpr char device_type_led_strip[] = ESP_BOARD_DEVICE_TYPE_LED_STRIP;

}

// UNTESTED, INCOMPLETE
template <const char* type_>
class device_name_iterator
{
    using this_type = device_name_iterator;

    void* cursor_{};
    const char* name_{};
    //const char* type_;

    // DEBT: Doing this in anticipation of a template-specified type enum
    // so that we don't have to have a variable for type at all
    constexpr const char* type() const { return type_; }

public:
    /*
    constexpr device_name_iterator(const char* type) :
        type_{type}
    {}  */

    this_type& operator++()
    {
        ESP_ERROR_CHECK_WITHOUT_ABORT(esp_board_device_iterate_name_by_type(
            type_, &cursor_, &name_));
        return *this;
    }

    operator const char*() const { return name_; }
};

// EXPERIMENTAL
using led_strip_device_name_iterator =
    device_name_iterator<constants::device_type_led_strip>;

}
