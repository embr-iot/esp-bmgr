#pragma once

#ifdef CONFIG_ESP_BOARD_PERIPH_I2S_SUPPORT
#include <periph_i2s.h>

const char* to_string(i2s_comm_mode_t mode);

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

inline bool is_tx(const periph_i2s_config_t* conf)
{
    return conf->direction & I2S_DIR_TX;
}
#endif
