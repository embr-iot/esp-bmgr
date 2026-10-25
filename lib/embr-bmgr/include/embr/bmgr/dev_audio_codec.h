#pragma once

#include "base.h"
#include "constants.h"

namespace embr::bmgr {
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
template <>
class dev<constants::device_type_audio_codec> : public detail::dev<
    dev_audio_codec_handles_t,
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

inline bool is_i2s(const dev<constants::device_type_audio_codec>& device)
{
    return device.config()->data_if_type == DEV_AUDIO_CODEC_DATA_IF_TYPE_I2S;
}

inline esp_err_t get_periph_handle(const dev<constants::device_type_audio_codec>& device,
    i2s_chan_handle_t* handle)
{
    return esp_board_manager_get_periph_handle(
        device.config()->i2s_cfg.name, (void **)handle);
}

#else
template <>
class dev<constants::device_type_audio_codec> : public detail::unsupported {};
#endif

using dev_audio_codec = dev<constants::device_type_audio_codec>;

}

