#pragma once

#include "base.h"
#include "constants.h"

namespace embr::bmgr {
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
template <>
class dev<constants::device_type_audio_codec> : public detail::dev<
    i2s_chan_handle_t,
    dev_audio_codec_config_t>
{
public:
    static constexpr const char* type = constants::device_type_audio_codec;

    dev() = default;
    dev(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }
};
#else
template <>
class dev<constants::device_type_audio_codec> : public detail::unsupported {};
#endif

using dev_audio_codec = dev<constants::device_type_audio_codec>;

}

