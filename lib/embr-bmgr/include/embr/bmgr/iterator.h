#pragma once

#include "constants.h"
#include "fwd.h"

#include <esp_board_device.h>

#include <optional>

namespace embr::bmgr {

namespace detail {

class device_name_iterator
{
protected:
    void* cursor_;

    explicit constexpr device_name_iterator(std::nullopt_t) :
        cursor_{}
    {}

    device_name_iterator() = default;

    // true = keep going
    // false = time to stop
    bool bump(const char* type, const char** name)
    {
        esp_err_t ret = esp_board_device_iterate_name_by_type(
            type, &cursor_, name);

        if(ret == ESP_BOARD_ERR_DEVICE_NOT_FOUND) return false;

        // TODO: Log if ret != OK

        return ret == ESP_OK;
    }
};

}

template <const char* type>
class device_name_iterator : public detail::device_name_iterator
{
    using base_type = detail::device_name_iterator;
    using this_type = device_name_iterator;

    using base_type::bump;

    const char* name_;

    void bump()
    {
        if(!bump(type, &name_)) name_ = nullptr;
    }

public:
    explicit constexpr device_name_iterator(std::nullopt_t) :
        base_type(std::nullopt),
        name_{}
    {}

    explicit device_name_iterator() : base_type{std::nullopt}
    {
        bump();
    }
    device_name_iterator(const this_type&) = default;

    bool operator==(const this_type& compare_to) const
    {
        return name_ == compare_to.name_;
    }

    static constexpr this_type end{ std::nullopt };

    this_type& operator++()
    {
        bump();
        return *this;
    }

    this_type operator++(int)
    {
        this_type copied(*this);
        bump();
        return copied;
    }

    const char* operator*() const { return name_; }
};

// NOT READY YET
template <const char* type>
class device_iterator : public detail::device_name_iterator
{
    using base_type = detail::device_name_iterator;
    using this_type = device_iterator;

    using base_type::bump;
    using device_type = dev<type>;

    device_type device_;

    void bump()
    {
        const char* name;
        if(bump(type, &name))
        {
            device_.get(name);
        }
    }

public:
    explicit constexpr device_iterator(std::nullopt_t) :
        base_type{std::nullopt}
    {}

    explicit device_iterator() : base_type{std::nullopt}
    {
        bump();
    }

    bool operator==(const this_type& compare_to) const
    {
        return device_.handle() == compare_to.device_.handle();
    }

    static constexpr this_type end{ std::nullopt };

    this_type& operator++()
    {
        bump();
        return *this;
    }

    this_type operator++(int)
    {
        this_type copied(*this);

        bump();
        return copied;
    }

    const device_type& operator*() const { return device_; }
    const device_type* operator->() const { return &device_; }
};

// EXPERIMENTAL
using led_strip_device_name_iterator =
    device_name_iterator<constants::device_type_led_strip>;

}
