// See
// https://docs.espressif.com/projects/esp-board-manager/en/latest/references/devices/custom.html
// https://components.espressif.com/components/espressif/max17048/versions/0.1.2/readme
// https://github.com/espressif/esp-iot-solution/blob/4bb89480f7b7c7ed84efa2192a620053ce5b6edc/components/sensors/battery_fuel_gauge/max17048/

#include <max17048.h>
#include <dev_custom.h>

#include <esp_board_device.h>
#include <gen_board_device_custom.h>
#include <esp_board_manager.h>

// We may or may not be able to do our thing, depends on
// https://github.com/espressif/esp-iot-solution/discussions/494

static int max17048_init(void* cfg, int cfg_size, void** device_handle)
{
    auto config = (const dev_custom_battery_gauge_config_t*)cfg;

    i2c_master_bus_config_t* i2c_config = nullptr;

    // Never expect anything other than one i2c bus
    assert(config->peripheral_count == 1);

    // FIX: Obviously this isn't ready yet.  Waiting on further #494
    // R&D from above

    [[maybe_unused]]
    esp_err_t err = esp_board_manager_get_periph_config(
        config->peripheral_name,
        reinterpret_cast<void**>(&i2c_config));

    i2c_bus_handle_t i2c_bus = nullptr;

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

// 16SEP26 MB FIX: Not picked up.  Probably some kind of C++ mangling thing.
// extern "C" {} didn't help
CUSTOM_DEVICE_IMPLEMENT(max17048, max17048_init, max17048_deinit);
