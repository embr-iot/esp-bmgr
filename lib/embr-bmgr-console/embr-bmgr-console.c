#include "embr/bmgr/console.h"

#include <console_simple_init.h>

#include <argtable3/argtable3.h>

// Guidance from
// https://github.com/espressif/esp-protocols/blob/d61a590e07e0df4c66e7ac43feeceb0f1e0866f9/components/console_cmd_mqtt/console_mqtt.c

static struct
{
    struct arg_str *arg1;
}   args;

static int cmd(int argc, char **argv)
{
    printf("Hello from user command.\n");
    return 0;
}

static esp_err_t cmd_registration_function(void)
{
    args.arg1 = arg_str0("h", "host", "<host>", "Specify the host uri to connect to");

    const esp_console_cmd_t c = {
        .command = "bmgr",
        .help = "Board Manager command",
        .hint = NULL,
        .func = &cmd,
        .argtable = &args
    };

    return esp_console_cmd_register(&c);
}

static const console_cmd_plugin_desc_t __attribute__((section(".console_cmd_desc"), used)) PLUGIN = {
    .name = "cmd_name_string",
    .plugin_regd_fn = &cmd_registration_function
};

