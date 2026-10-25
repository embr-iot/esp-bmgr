#include <sdkconfig.h>

#ifdef CONFIG_SOC_I2S_SUPPORTED
#include <embr/bmgr/dev_audio_codec.h>

#include <driver/i2s_types.h>

#include <cstdlib>

const char* to_string(i2s_comm_mode_t mode)
{
    switch(mode)
    {
        case I2S_COMM_MODE_STD: return "STD";
#if SOC_I2S_SUPPORTS_PDM
        case I2S_COMM_MODE_PDM: return "PDM";
#endif
#if SOC_I2S_SUPPORTS_TDM
        case I2S_COMM_MODE_TDM: return "TDM";
#endif
        case I2S_COMM_MODE_NONE: return "NONE";
    }

    abort();
}

namespace embr::bmgr {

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

}

#endif
