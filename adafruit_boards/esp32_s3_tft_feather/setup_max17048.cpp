// See
// https://docs.espressif.com/projects/esp-board-manager/en/latest/references/devices/custom.html
// https://components.espressif.com/components/espressif/max17048/versions/0.1.2/readme
// https://github.com/espressif/esp-iot-solution/blob/4bb89480f7b7c7ed84efa2192a620053ce5b6edc/components/sensors/battery_fuel_gauge/max17048/
// https://github.com/espressif/esp-board-manager/blob/a00b85b22c28831693529a6af01a1f842529ae3b/m5stack_boards/m5_atom_s3r/bmi270_sensor_hub.c
#include <max17048.h>
#include <dev_custom.h>

#include <esp_board_device.h>
#include <gen_board_device_custom.h>
#include <esp_board_manager.h>

#include <esp_log.h>

#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

// Relevant topics:
// https://github.com/espressif/esp-iot-solution/discussions/494
// https://github.com/espressif/esp-iot-solution/issues/784

// Also, interesting thoughts for device abstraction (definitely a rabbit hole):
// https://avsystem.com/blog/iot/ipso-smart-objects
// https://docs.zephyrproject.org/latest/doxygen/html/group__lwm2m__api

static const char* TAG = "esp32_s3_tft_feather";

// Not well tested, but does start up without incident
static int max17048_init(void* cfg, int cfg_size, void** device_handle)
{
    ESP_LOGV(TAG, "max17048_init: entry");

    auto config = (const dev_custom_battery_gauge_config_t*)cfg;

    i2c_master_bus_config_t* i2c_config = nullptr;

    // Never expect anything other than one i2c bus
    assert(config->peripheral_count == 1);

    esp_err_t err = esp_board_manager_get_periph_config(
        config->peripheral_name,
        reinterpret_cast<void**>(&i2c_config));

    if(err != ESP_OK)
    {
        ESP_LOGW(TAG, "Could not retrieve config");
        return -1;
    }

    constexpr i2c_config_t config2
    {
        .mode = I2C_MODE_MASTER,
        .master
        {
            .clk_speed = 400000,
        },
    };

    // 24SEP26 MB DEBT: Don't hardcode I2C bus# here
    //i2c_bus_handle_t i2c_bus = i2c_bus_create((i2c_port_t)i2c_config->i2c_port, &config2);
    i2c_bus_handle_t i2c_bus = i2c_bus_create(I2C_NUM_0, &config2);

    max17048_handle_t handle = max17048_create(
        i2c_bus,
        config->i2c_address);

    return handle ? 0 : -1;
}

static int max17048_deinit(void* device_handle)
{
    auto handle = (max17048_handle_t) device_handle;
    return max17048_delete(&handle) == ESP_OK ? 0 : -1;
}

CUSTOM_DEVICE_IMPLEMENT(battery_gauge, max17048_init, max17048_deinit);
