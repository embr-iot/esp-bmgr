#pragma once

#include "fwd.h"

#include <esp_check.h>

namespace embr::bmgr {

// EXPERIMENTAL
template <class Handle, class Config>
struct dev_traits
{
    using handle_type = Handle;
    using config_type = Config;
};

// EXPERIMENTAL
template <const char* type>
struct dev_traits2;

namespace detail {

struct unsupported
{
    static constexpr bool supported = false;

    esp_err_t get(const char*) { return ESP_ERR_NOT_SUPPORTED; }
};

}

}

