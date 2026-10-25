#include <sdkconfig.h>

#ifdef CONFIG_SOC_I2S_SUPPORTED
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

#endif