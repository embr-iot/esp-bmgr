#pragma once

#include "base.h"

namespace embr::bmgr {

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
class dev_button : public detail::dev<
    dev_button_handles_t,
    dev_button_config_t>
{
public:
};
#else
using dev_button = detail::unsupported;
#endif

}
