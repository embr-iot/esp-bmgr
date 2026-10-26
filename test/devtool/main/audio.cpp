#include <embr/bmgr/dev/audio_codec.h>

// See https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/test_apps/main/automation/test_dev_audio_auto.c
// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
// for some guidance how we can test our own audio here

using namespace embr;

namespace {

const char* TAG = "embr::bmgr::devtool::audio";

}

void audio_init()
{
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
    bmgr::dev::audio_codec codec(CONFIG_DEVTOOL_NAME_AUDIO_DAC);
    periph_i2s_config_t* conf;

    ESP_ERROR_CHECK(get_periph_config(codec, &conf));

    ESP_LOGI(TAG, "mode=%u (%s)", conf->mode, to_string(conf->mode));

    if(conf->mode == I2S_COMM_MODE_STD)
    {
        ESP_LOGI(TAG, "hz=%u", conf->i2s_cfg.std.clk_cfg.sample_rate_hz);
        ESP_ERROR_CHECK(open(codec, conf->i2s_cfg.std));
    }
#if SOC_I2S_SUPPORTS_TDM
    else if(conf->mode == I2S_COMM_MODE_TDM)
    {
        ESP_LOGI(TAG, "hz=%u", conf->i2s_cfg.tdm.clk_cfg.sample_rate_hz);
        ESP_ERROR_CHECK(open(codec, conf->i2s_cfg.tdm));
    }
#endif
    
    //ESP_ERROR_CHECK(codec.open());
#endif
}
