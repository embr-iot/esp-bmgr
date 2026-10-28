idf_component_register(SRCS hello.cpp lvgl.cpp
    INCLUDE_DIRS "include"
    REQUIRES
        # embr used for LVGL thunk
        embr
        esp_lvgl_port)
