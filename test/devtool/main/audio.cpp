#include <embr/bmgr/dev_audio_codec.h>

// See https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/test_apps/main/automation/test_dev_audio_auto.c
// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
// for some guidance how we can test our own audio here

using namespace embr;

namespace {

const char* TAG = "embr::bmgr::devtool::audio";

}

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

void audio_init()
{
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
    bmgr::dev_audio_codec codec(CONFIG_DEVTOOL_NAME_AUDIO_DAC);
    periph_i2s_config_t* conf;

    ESP_ERROR_CHECK(get_periph_config(codec, &conf));

    ESP_LOGI(TAG, "mode=%u (%s)", conf->mode, to_string(conf->mode));

    if(conf->mode == I2S_COMM_MODE_STD)
    {
        ESP_LOGI(TAG, "hz=%u", conf->i2s_cfg.std.clk_cfg.sample_rate_hz);
        ESP_ERROR_CHECK(open(codec, &conf->i2s_cfg.std));
    }
    else if(conf->mode == I2S_COMM_MODE_TDM)
    {
        ESP_LOGI(TAG, "hz=%u", conf->i2s_cfg.tdm.clk_cfg.sample_rate_hz);
        ESP_ERROR_CHECK(open(codec, &conf->i2s_cfg.tdm));
    }
    
    //ESP_ERROR_CHECK(codec.open());
#endif
}
