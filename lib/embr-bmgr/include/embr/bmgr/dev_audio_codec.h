#pragma once

#include "base.h"
#include "constants.h"

namespace embr::bmgr {
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT

// DEBT: Do a push or something so this isn't automatically applied everywhere
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
template <>
class dev<constants::device_type_audio_codec> : public detail::dev<
    dev_audio_codec_handles_t,
    dev_audio_codec_config_t>
{
    using base_type = detail::dev<
        dev_audio_codec_handles_t,
        dev_audio_codec_config_t>;
    using base_type::handle_;
    using base_type::config_;

public:
    static constexpr const char* type = constants::device_type_audio_codec;

    dev() = default;
    dev(const char* name)
    {
        ESP_ERROR_CHECK(get(name));
    }

    esp_err_t open(const esp_codec_dev_sample_info_t* fs) const
    {
        return esp_codec_dev_open(handle_->codec_dev,
            // DEBT: Taking a gamble that they aren't modifying 'fs'
            const_cast<esp_codec_dev_sample_info_t*>(fs));
    }

    esp_err_t close() const
    {
        return esp_codec_dev_close(handle_->codec_dev);
    }
};

inline bool is_i2s(const dev<constants::device_type_audio_codec>& device)
{
    return device.config()->data_if_type == DEV_AUDIO_CODEC_DATA_IF_TYPE_I2S;
}

inline bool is_std(const periph_i2s_config_t* conf)
{
    return conf->mode == I2S_COMM_MODE_STD;
}

inline bool is_tdm(const periph_i2s_config_t* conf)
{
#if SOC_I2S_SUPPORTS_TDM
    return conf->mode == I2S_COMM_MODE_TDM;
#else
    return false;
#endif
}

inline esp_err_t get_periph_config(const dev<constants::device_type_audio_codec>& device,
    periph_i2s_config_t** config)
{
    return esp_board_manager_get_periph_config(
        device.config()->i2s_cfg.name, (void **)config);
}


inline esp_err_t get_periph_handle(const dev<constants::device_type_audio_codec>& device,
    i2s_chan_handle_t** handle)
{
    // https://docs.espressif.com/projects/esp-board-manager/en/latest/references/peripherals/i2s.html
    // tells us we can retrieve i2s_chan_handle_t*
    return esp_board_manager_get_periph_handle(
        device.config()->i2s_cfg.name, (void **)handle);
}

esp_err_t open(const dev<constants::device_type_audio_codec>& device,
    const i2s_std_config_t* config)
{
    const esp_codec_dev_sample_info_t fs
    {
        .bits_per_sample = config->slot_cfg.data_bit_width,
        .channel = static_cast<uint8_t>(config->slot_cfg.slot_mode == I2S_SLOT_MODE_STEREO ? 2 : 1),
        .sample_rate = config->clk_cfg.sample_rate_hz,
    };
    return device.open(&fs);
}

// We see "AUDIO_HW_BASE: audio_hw_get_order_list(68): Not supported" however init
// does seem to work overall.
// https://chatgpt.com/share/6ade6bb3-d4c8-83e8-9bf9-ebccbb6c921e
esp_err_t open(const dev<constants::device_type_audio_codec>& device,
    const i2s_tdm_config_t* config)
{
    const esp_codec_dev_sample_info_t fs
    {
        .bits_per_sample = config->slot_cfg.data_bit_width,
        .channel = static_cast<uint8_t>(config->slot_cfg.total_slot),
        .channel_mask = 0x03,
        .sample_rate = config->clk_cfg.sample_rate_hz,
        .mclk_multiple = config->clk_cfg.mclk_multiple,
    };
    return device.open(&fs);
}


#else
template <>
class dev<constants::device_type_audio_codec> : public detail::unsupported {};
#endif

using dev_audio_codec = dev<constants::device_type_audio_codec>;

}

const char* to_string(i2s_comm_mode_t mode);

