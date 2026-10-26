#pragma once

#include "../base.h"
#include "../constants.h"

namespace embr::bmgr {
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT

// DEBT: Do a push or something so this isn't automatically applied everywhere
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
template <>
class device<constants::device_type_audio_codec> : public detail::device<
    dev_audio_codec_handles_t,
    dev_audio_codec_config_t>
{
    using base_type = detail::device<
        dev_audio_codec_handles_t,
        dev_audio_codec_config_t>;
    using base_type::handle_;
    using base_type::config_;

public:
    static constexpr const char* type = constants::device_type_audio_codec;

    device() = default;
    device(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }

    esp_err_t open(const esp_codec_dev_sample_info_t& fs) const
    {
        return esp_codec_dev_open(handle_->codec_dev,
            // DEBT: Taking a gamble that they aren't modifying 'fs'
            const_cast<esp_codec_dev_sample_info_t*>(&fs));
    }

    esp_err_t close() const
    {
        return esp_codec_dev_close(handle_->codec_dev);
    }

    esp_err_t out_vol(float v) const
    {
        return esp_codec_dev_set_out_vol(handle_->codec_dev, v);
    }

    esp_err_t in_gain(float v) const
    {
        return esp_codec_dev_set_in_gain(handle_->codec_dev, v);
    }

    // TODO: Add read/write wrappers
};

#else
template <>
class device<constants::device_type_audio_codec> : public detail::unsupported {};
#endif

namespace dev {

using audio_codec = device<constants::device_type_audio_codec>;

#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
inline bool is_i2s(const audio_codec& codec)
{
    return codec.config()->data_if_type == DEV_AUDIO_CODEC_DATA_IF_TYPE_I2S;
}

inline esp_err_t get_periph_config(const audio_codec& codec,
    periph_i2s_config_t** config)
{
    return esp_board_manager_get_periph_config(
        codec.config()->i2s_cfg.name, (void **)config);
}


inline esp_err_t get_periph_handle(const audio_codec& codec,
    i2s_chan_handle_t* handle)
{
    void* h;
    // https://docs.espressif.com/projects/esp-board-manager/en/latest/references/peripherals/i2s.html
    // tells us we can retrieve i2s_chan_handle_t
    const esp_err_t ret = esp_board_manager_get_periph_handle(
        codec.config()->i2s_cfg.name, &h);

    if(ret == ESP_OK)   *handle = static_cast<i2s_chan_handle_t>(h);

    return ret;
}

esp_err_t open(const audio_codec& codec,
    const i2s_std_config_t& config);

esp_err_t open(const audio_codec& codec,
    const i2s_tdm_config_t& config);

esp_err_t open(const audio_codec& codec);

#endif

}

#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
// Keeps unqualified calls like open(codec, ...) working via ADL, since
// device<> itself lives in embr::bmgr rather than embr::bmgr::dev
using dev::is_i2s;
using dev::get_periph_config;
using dev::get_periph_handle;
using dev::open;
#endif

}

#ifdef CONFIG_ESP_BOARD_PERIPH_I2S_SUPPORT
const char* to_string(i2s_comm_mode_t mode);

namespace embr::bmgr::dev {

inline bool is_std(const periph_i2s_config_t& conf)
{
    return conf.mode == I2S_COMM_MODE_STD;
}

inline bool is_tdm(const periph_i2s_config_t& conf)
{
#if SOC_I2S_SUPPORTS_TDM
    return conf.mode == I2S_COMM_MODE_TDM;
#else
    return false;
#endif
}

inline bool is_tx(const periph_i2s_config_t& conf)
{
    return conf.direction & I2S_DIR_TX;
}

}
#endif
