#pragma once

#include "../base.h"

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
#include <dev_ledc_ctrl.h>
#endif

// EXPERIMENTAL - putting this off into dev/ area vs dev_ prefix

namespace embr::bmgr::dev_exp {

#ifdef CONFIG_ESP_BOARD_DEV_LEDC_CTRL_SUPPORT
#endif

}

