# qemu-lvgl

`qemu_esp32_gfx` driven through embr-bmgr-lvgl (`embr::lvgl::init("display_lcd")`, LVGL 9 via esp_lvgl_port). Shows a label, an animated arc and a bar.

embr-bmgr-lvgl comes from this repository's `lib/embr-bmgr-lvgl`.

```
idf.py update-dependencies          # first run only
idf.py bmgr -b qemu_esp32_gfx
idf.py build
idf.py qemu --graphics monitor
```
