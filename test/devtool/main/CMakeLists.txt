idf_component_register(
    SRCS button.cpp devtool.cpp
    INCLUDE_DIRS "."
    REQUIRES console esp_event gen_bmgr_codes nvs_flash)
