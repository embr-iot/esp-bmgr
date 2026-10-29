#pragma once

#include "base.h"

#ifdef CONFIG_ESP_BOARD_DEV_ETHERNET_SUPPORT
#include <dev_ethernet.h>
#endif

namespace embr::bmgr::dev {

#ifdef CONFIG_ESP_BOARD_DEV_ETHERNET_SUPPORT
#else
using ethernet = detail::unsupported;
#endif

}

