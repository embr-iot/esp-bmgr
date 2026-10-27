idf_component_register(
    SRCS audio.cpp button.cpp devtool.cpp touch.cpp
    INCLUDE_DIRS "."
    REQUIRES console esp_event gen_bmgr_codes nvs_flash)
