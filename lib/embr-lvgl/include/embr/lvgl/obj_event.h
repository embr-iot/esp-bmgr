#pragma once

// Mirrors lvgl/core/lv_obj_event.h

#include <lvgl.h>

#include <type_traits>

namespace embr::lvgl::inline wrapper {

// Thunks stateless functor (i.e. captureless lambda) into lv_event_cb_t.
// F invoked as F{}(lv_event_t*, Context*), context travels via user_data
template <class F, class Context>
lv_event_dsc_t* add_event_cb(lv_obj_t* obj, F&&, lv_event_code_t filter, Context* context)
{
    using functor = std::remove_cvref_t<F>;

    static_assert(std::is_empty_v<functor> && std::is_default_constructible_v<functor>,
        "F must be stateless, i.e. a captureless lambda");

    return lv_obj_add_event_cb(obj, [](lv_event_t* event)
        {
            auto self = static_cast<Context*>(lv_event_get_user_data(event));

            functor{}(event, self);
        },
        filter, context);
}

// Thunks member function into lv_event_cb_t.
// Method invoked as (context->*Method)(lv_event_t*)
template <auto Method, class Context>
lv_event_dsc_t* add_event_cb(lv_obj_t* obj, lv_event_code_t filter, Context* context)
{
    static_assert(std::is_member_function_pointer_v<decltype(Method)>,
        "Method must be a pointer to a non-static member function");

    return lv_obj_add_event_cb(obj, [](lv_event_t* event)
        {
            auto self = static_cast<Context*>(lv_event_get_user_data(event));

            (self->*Method)(event);
        },
        filter, context);
}

}
