#ifndef APP_BUTTONS_H
#define APP_BUTTONS_H

#include "esp_err.h"

/**
 * @brief Initialize all buttons with internal pull-up and create the joystick task
 * 
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t app_buttons_init(void);

#endif // APP_BUTTONS_H