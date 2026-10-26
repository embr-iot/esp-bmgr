#include <sdkconfig.h>

#include "embr/bmgr/console.h"

#include <embr/bmgr/iterator.h>

#ifdef CONFIG_ESP_BOARD_DEV_BUTTON_SUPPORT
#include <embr/bmgr/dev/button.h>
#endif

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
#include <embr/bmgr/dev/led_strip.h>
#endif

#include <console_simple_init.h>

#include <argtable3/argtable3.h>

#include <esp_log.h>

#include <charconv>
#include <string_view>

using namespace embr;

// Guidance from
// https://github.com/espressif/esp-protocols/blob/d61a590e07e0df4c66e7ac43feeceb0f1e0866f9/components/console_cmd_mqtt/console_mqtt.c
// https://docs.espressif.com/projects/arduino-esp32/en/latest/api/console.html

#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

namespace {

const char* TAG = "embr::bmgr::console";

struct
{
    struct arg_str* cmd;
    struct arg_str* arg1;
    struct arg_str* arg2;
    struct arg_end* end;

}   args;

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
bmgr::dev::led_strip led_strip;
#endif

}

using string = const std::string_view;

static int cmd(int argc, char **argv)
{
    const int nerrors = arg_parse(argc, argv, (void**)&args);

    if(nerrors)
    {
        arg_print_errors(stdout, args.end, argv[0]);
        return -1;
    }

    auto sval_opt = [](arg_str* arg) -> string
    {
        return arg->count > 0 ? arg->sval[0] : string{}; 
    };

    string cmd = args.cmd->sval[0];
    string arg1 = sval_opt(args.arg1);
    int int_arg1{};
    string arg2 = sval_opt(args.arg2);

    std::from_chars_result rc = std::from_chars(arg1.begin(), arg1.end(), int_arg1);

    if(cmd == "gpio")
    {
#ifdef CONFIG_ESP_BOARD_PERIPH_GPIO_SUPPORT
        ESP_RETURN_ON_FALSE(rc.ec == std::errc{}, ESP_ERR_INVALID_ARG,
            TAG, "Parse error");
#else
        ESP_LOGW(TAG, "No GPIO configured for this board");
        return -1;
#endif
    }
    else if(cmd == "led_strip")
    {
#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
        led_strip_handle_t handle = led_strip.handle()->strip_handle;

        //ESP_RETURN_ON_FALSE(
        //    !arg2.empty(), ESP_ERR_INVALID_ARG,
        //    TAG, "Need 2nd parameter for rgb color");

        unsigned rgb;
        int idx{};
        std::string_view rgb_s;

        if(!arg2.empty())
        {
            rgb_s = arg2;
            idx = int_arg1;
        }
        else
        {
            ESP_RETURN_ON_FALSE(rc.ec == std::errc{}, ESP_ERR_INVALID_ARG,
                TAG, "Parse error");

            rgb_s = arg1;
        }

        // Parse as hex web-color style
        rc = std::from_chars(rgb_s.begin(), rgb_s.end(), rgb, 16);
        ESP_RETURN_ON_FALSE(rc.ec == std::errc{}, ESP_ERR_INVALID_ARG,
            TAG, "Parse error");

        unsigned r = rgb >> 16;
        unsigned g = (rgb >> 8) & 0xFF;
        unsigned b = rgb & 0xFF;

        ESP_LOGD(TAG, "Setting r=%u g=%u b=%u", r, g, b);

        ESP_RETURN_ON_ERROR(
            led_strip_set_pixel(handle, idx, r, g, b), TAG, "Can't set pixel");
        ESP_RETURN_ON_ERROR(
            led_strip_refresh(handle), TAG, "Can't refresh");
#else
        ESP_LOGW(TAG, "No LED strip for this board");
        return -1;
#endif
    }
    else
    {
        ESP_LOGW(TAG, "Unrecognized command: %s", args.cmd->sval[0]);
        return -1;
    }
    
    return 0;
}

struct perip_iterator {};

extern "C" esp_err_t cmd_registration_function(void)
{
    args.cmd = arg_str1(nullptr, nullptr, "<command>", "gpio|led_strip");
    args.arg1 = arg_str0(nullptr, nullptr, "arg1", "numeric indicator for command (gpio# or strip led#)");
    args.arg2 = arg_str0(nullptr, nullptr, "arg2", "tbd");

#ifdef CONFIG_ESP_BOARD_DEV_LED_STRIP_SUPPORT
    void* cursor{};
    const char* name;
    // TODO: Do a while loop with more (all?) device types
    esp_err_t ret = esp_board_device_iterate_name_by_type(
        ESP_BOARD_DEVICE_TYPE_LED_STRIP, &cursor, &name);

    if(ret == ESP_OK)
        ESP_ERROR_CHECK(led_strip.get(name));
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

