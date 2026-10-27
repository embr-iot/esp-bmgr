#pragma once

// Mirrors lvgl/core/lv_obj.h, also touches lv_obj_pos.h and lv_obj_style.h
// Thin non-owning handle, not a comprehensive LVGL wrapper

#include <lvgl.h>

#include "obj_event.h"

#include <utility>

// LVGL 9.6 adds per-flag calls (lv_obj_set_hidden etc.) and deprecates generic ones
#define EMBR_LVGL_HAS_PER_FLAG_API \
    (LVGL_VERSION_MAJOR > 9 || (LVGL_VERSION_MAJOR == 9 && LVGL_VERSION_MINOR >= 6))

namespace embr::lvgl::inline wrapper {

class object
{
protected:
    lv_obj_t* obj_{};

public:
    constexpr object() = default;
    constexpr object(lv_obj_t* o) : obj_{o}     {}

    // Creates child of this object
    object create() const { return lv_obj_create(obj_); }

#if EMBR_LVGL_HAS_PER_FLAG_API
    // Generic form kept for convenience, deprecation muted here only
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
    void add_flag(lv_obj_flag_t flag) const
    {
        lv_obj_add_flag(obj_, flag);
    }

    void remove_flag(lv_obj_flag_t flag) const
    {
        lv_obj_remove_flag(obj_, flag);
    }

    bool has_flag(lv_obj_flag_t flag) const
    {
        return lv_obj_has_flag(obj_, flag);
    }
#if EMBR_LVGL_HAS_PER_FLAG_API
#pragma GCC diagnostic pop
#endif

    // LVGL 8 name, same as remove_flag
    void clear_flag(lv_obj_flag_t flag) const { remove_flag(flag); }

    /// Sets or clears one or more flags
    /// @param on true = add flag, false = remove flag
    // NOTE: lv_obj_set_flag absent in early 9.x, so composed here
    void set_flag(lv_obj_flag_t flag, bool on = true) const
    {
        if(on)
            add_flag(flag);
        else
            remove_flag(flag);
    }

    void add_style(const lv_style_t* style, lv_style_selector_t selector) const
    {
        lv_obj_add_style(obj_, style, selector);
    }

    void set_size(int32_t width, int32_t height) const
    {
        lv_obj_set_size(obj_, width, height);
    }

    // Forwards to free add_event_cb (obj_event.h).
    // Returns auto since lv_obj_add_event_cb returns void on LVGL 9.0, lv_event_dsc_t* from 9.1
    template <auto Method, class Context>
    auto add_event_cb(lv_event_code_t filter, Context* context) const
    {
        return wrapper::add_event_cb<Method>(obj_, filter, context);
    }

    template <class F, class Context>
    auto add_event_cb(F&& f, lv_event_code_t filter, Context* context) const
    {
        return wrapper::add_event_cb(obj_, std::forward<F>(f), filter, context);
    }

    // Dumb wrapper, so freely converts to underlying lv_obj_t
    constexpr operator lv_obj_t*() const { return obj_; }
};

inline void hidden(object o, bool v)
{
#if EMBR_LVGL_HAS_PER_FLAG_API
    lv_obj_set_hidden(o, v);
#else
    o.set_flag(LV_OBJ_FLAG_HIDDEN, v);
#endif
}

inline bool hidden(object o)
{
#if EMBR_LVGL_HAS_PER_FLAG_API
    return lv_obj_is_hidden(o);
#else
    return o.has_flag(LV_OBJ_FLAG_HIDDEN);
#endif
}

}

#undef EMBR_LVGL_HAS_PER_FLAG_API
