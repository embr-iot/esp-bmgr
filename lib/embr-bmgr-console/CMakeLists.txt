idf_component_register(SRCS "embr-bmgr-console.c"
    INCLUDE_DIRS "include"
    REQUIRES console)

# Taking a page out of
# https://github.com/espressif/esp-protocols/blob/d61a590e07e0df4c66e7ac43feeceb0f1e0866f9/components/console_cmd_mqtt/CMakeLists.txt
target_link_libraries(${COMPONENT_LIB} PRIVATE "-u cmd_registration_function")
