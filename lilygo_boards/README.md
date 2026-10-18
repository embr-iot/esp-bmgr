See also https://github.com/Xinyuan-LilyGO/lilygo_device_driver for Lilygo's own BSP approach

## T-Circle S3

The onboard RGB LED is a single APA102 (2-wire: clock GPIO39, data GPIO38, BGR order).
espressif/led_strip only drives 1-wire LEDs, so it can't be a `led_strip` device.
https://components.espressif.com/components/esp-idf-lib/led_strip_spi supports APA102 over SPI.
