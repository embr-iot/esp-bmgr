#include <embr/bmgr/dev_audio_codec.h>

// See https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/test_apps/main/automation/test_dev_audio_auto.c
// https://github.com/espressif/esp-board-manager/blob/b5ce878fb8fbb677ab9d738e2f19d7e8078be1a0/esp_board_manager/examples/record_and_play/main/record_and_play.c
// for some guidance how we can test our own audio here

using namespace embr;

void audio_init()
{
#ifdef CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
    bmgr::dev_audio_codec codec(CONFIG_DEVTOOL_NAME_AUDIO_DAC);
    periph_i2s_config_t conf;

    ESP_ERROR_CHECK(get_periph_config(codec, &conf));
    ESP_ERROR_CHECK(open(codec, &conf.i2s_cfg.std));

    //ESP_ERROR_CHECK(codec.open());
#endif
}
