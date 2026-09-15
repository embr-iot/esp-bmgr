#include <stdio.h>
#include "embr-bmgr-console.h"

#include <console_simple_init.h>

static int cmd(int argc, char **argv)
{
    printf("Hello from user command.\n");
    return 0;
}

static esp_err_t cmd_registration_function(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

static const console_cmd_plugin_desc_t __attribute__((section(".console_cmd_desc"), used)) PLUGIN = {
    .name = "cmd_name_string",
    .plugin_regd_fn = &cmd_registration_function
};

