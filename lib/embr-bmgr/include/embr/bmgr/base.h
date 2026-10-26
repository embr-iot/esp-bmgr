#pragma once

#include "fwd.h"

#include <esp_board_manager.h>
#include <esp_board_manager_includes.h>

#include <esp_check.h>

#include <optional>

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

template <class Handle, class Config>
class device
{
    static constexpr const char* TAG = "embr::bmgr";

protected:
    Handle* handle_{};
    Config* config_{};

public:
    constexpr device() = default;

    static constexpr bool supported = true;

    bool is_valid() const { return handle_ != nullptr; }

    esp_err_t get(const char* name)
    {
        ESP_RETURN_ON_ERROR(
            esp_board_manager_get_device_handle(name, (void**)&handle_),
            TAG, "Could not acquire handle");

        ESP_RETURN_ON_ERROR(
            esp_board_manager_get_device_config(name, (void **)&config_),
            TAG, "Could not acquire config");

        return ESP_OK;
    }

    Handle* handle() const { return handle_; }
    Config* config() const { return config_; }

    // Purely for convenience
    const char* name() const { return config_->name; }

    constexpr bool operator==(const device& compare_to) const
    {
        return handle_ == compare_to.handle_;
    }
};

}

}

