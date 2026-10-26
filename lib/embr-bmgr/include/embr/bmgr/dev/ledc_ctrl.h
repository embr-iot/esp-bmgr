#pragma once

#include "../base.h"

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
#include <dev_ledc_ctrl.h>
#endif

// EXPERIMENTAL - not (yet) a device<> specialization

namespace embr::bmgr::dev {

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
//template <>
//class device<constants::device_type_ledc_ctrl> : public detail::device<
class ledc_ctrl : public detail::device<
    periph_ledc_handle_t,
    dev_ledc_ctrl_config_t>
{
    using base_type = detail::device<
        periph_ledc_handle_t,
        dev_ledc_ctrl_config_t>;

public:
};

#endif

}

