#include <sdkconfig.h>

#include "embr/bmgr/console.h"

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
#include <embr/bmgr/dev_led_strip.h>
#endif

#include <console_simple_init.h>

#include <argtable3/argtable3.h>

#include <string_view>

using namespace embr;

// Guidance from
// https://github.com/espressif/esp-protocols/blob/d61a590e07e0df4c66e7ac43feeceb0f1e0866f9/components/console_cmd_mqtt/console_mqtt.c
// https://docs.espressif.com/projects/arduino-esp32/en/latest/api/console.html

#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

static struct
{
    struct arg_str *arg1;
    struct arg_end *end;

}   args;

using string = const std::string_view;

static int cmd(int argc, char **argv)
{
    const int nerrors = arg_parse(argc, argv, (void**)&args);

    if(nerrors)
    {
        arg_print_errors(stdout, args.end, argv[0]);
        return -1;
    }

    [[maybe_unused]]
    string arg1 = args.arg1->sval[0];
    
    return 0;
}

extern "C" esp_err_t cmd_registration_function(void)
{
    args.arg1 = arg_str0("h", "host", "<host>", "Specify the host uri to connect to");

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
    void* cursor{};
    const char* name;
    esp_err_t ret = esp_board_device_iterate_name_by_type(
        ESP_BOARD_DEVICE_TYPE_LED_STRIP, &cursor, &name);

    if(ret == ESP_OK)
    {
        bmgr::dev_led_strip led_strip;

        ESP_ERROR_CHECK(led_strip.get(name));
    }
#endif

    constexpr esp_console_cmd_t c
    {
        .command = "bmgr",
        .help = "Board Manager command",
        .func = &cmd,
        .argtable = &args
    };

    args.end = arg_end(2);

    return esp_console_cmd_register(&c);
}

static const console_cmd_plugin_desc_t __attribute__((section(".console_cmd_desc"), used)) PLUGIN = {
    .name = "embr-bmgr-console",
    .plugin_regd_fn = &cmd_registration_function
};

