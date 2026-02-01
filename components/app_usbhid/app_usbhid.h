#ifndef APP_USBHID_H
#define APP_USBHID_H

#include "esp_err.h"

/**
 * @brief Initialize USB HID Joystick (TinyUSB driver + descriptors)
 * 
 * Call this AFTER any other hardware init if needed, but BEFORE the main loop.
 * 
 * @return ESP_OK on success
 */
esp_err_t app_usbhid_init(void);

#endif // APP_USBHID_H