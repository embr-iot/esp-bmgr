#pragma once

extern "C" {

// Prototypes to avoid potentially not needed dependencies like I2S, etc.

typedef struct i2s_channel_obj_t* i2s_chan_handle_t;

}

namespace embr::bmgr {

template <const char* type>
class device;

template <const char* type>
class device_iterator;

}
