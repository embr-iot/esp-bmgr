# qemu_boards

Virtual boards for Espressif's QEMU fork (`idf.py qemu`).

## qemu_esp32_gfx

ESP32 with the QEMU virtual RGB display ([`espressif/esp_lcd_qemu_rgb`](https://components.espressif.com/components/espressif/esp_lcd_qemu_rgb) ^1.0.2). QEMU only emulates `esp32` and `esp32c3` (and `esp32s3`, in recent builds); this board is `esp32`.

The panel shows up as a normal bmgr `display_lcd` device, so `esp_board_manager_get_device_handle("display_lcd", ...)` returns a `dev_display_lcd_handles_t` and `embr::lvgl::init("display_lcd")` style consumers see an ordinary `sub_type: spi` display.

How it is wired (see `qemu_esp32_gfx/setup_device.c`):

- bmgr's `display_lcd` has no sub type for a memory mapped panel, only real buses. So the board declares a *decoy* SPI bus (`spi_display`, SPI2) and a `sub_type: spi` display on it.
- bmgr's SPI path creates a panel IO on the decoy bus, then calls `lcd_panel_factory_entry_t()`. The board's factory returns a thin wrapper around `esp_lcd_new_rgb_qemu()`'s panel. Nothing is ever sent over SPI.
- LVGL (`esp_lvgl_port`) only learns a flush finished from the panel IO's `on_color_trans_done` callback, which nothing would fire here (the QEMU panel is synchronous, and QEMU never completes SPI master transactions). So the factory patches the decoy IO's `register_event_callbacks` to remember the callback, and the wrapper panel fires it after each `draw_bitmap`.
- Window size is `x_max`/`y_max` in `board_devices.yaml` (320x240 default). 16 bpp RGB565, little endian (`frame_format: RGB565_LE`, so LVGL does not byte swap).
- `mirror`, `swap_xy` and `disp_on_off` return `ESP_ERR_NOT_SUPPORTED` in the QEMU panel. bmgr logs a warning for the first two and ignores it.
- No touch: QEMU has no virtual touch or pointer device for the ESP32 machine.

Verified with IDF v6.0.3 + `esp_board_manager` 0.7.6 + QEMU `esp_develop_9.2.2_20260417`: `test/qemu` (color bars via `esp_lcd_panel_draw_bitmap`), and embr-bmgr-lvgl's `embr::lvgl::init("display_lcd")` with LVGL 9 (animated arc and bar).

### Usage

One time, in an activated IDF env: `pip install esp-bmgr-assist` (or `export IDF_EXTRA_ACTIONS_PATH=$PWD/managed_components/espressif__esp_board_manager`).

```
cd test/qemu
idf.py update-dependencies          # first run only
idf.py bmgr -b qemu_esp32_gfx       # sets target esp32 from the board; don't set-target after
idf.py build
idf.py qemu --graphics monitor      # needs a display (X11/Wayland, or Xvfb)
```

Use it from your own app by adding `qemu_boards: { path: <repo>/qemu_boards }` to a component manifest. Do not remove `components/gen_bmgr_codes` from the build via `set(COMPONENTS ...)`, or the factory is never linked.

### esp32c3

Copy the folder, set `chip: esp32c3`, and move the decoy SPI pins to valid C3 GPIOs. Not tested.
