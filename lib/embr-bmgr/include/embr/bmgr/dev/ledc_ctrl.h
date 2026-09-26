#pragma once

#include "../base.h"

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
#include <dev_ledc_ctrl.h>
#endif

// EXPERIMENTAL - putting this off into dev/ area vs dev_ prefix

namespace embr::bmgr::dev_exp {

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
//template <>
//class dev<constants::device_type_ledc_ctrl> : public detail::dev<
class ledc_ctrl : public detail::dev<
    periph_ledc_handle_t,
    dev_ledc_ctrl_config_t>
{
    using base_type = detail::dev<
        periph_ledc_handle_t,
        dev_ledc_ctrl_config_t>;

public:
};

#endif

}

