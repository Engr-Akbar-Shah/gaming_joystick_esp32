idf_component_register(
    SRCS "app_usbhid.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_gpio espressif__esp_tinyusb app_buttons
)
