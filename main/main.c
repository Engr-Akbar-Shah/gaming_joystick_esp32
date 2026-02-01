#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "app_usbhid.h"
#include "app_buttons.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "Starting application");

    // Order: buttons first, then USB (or USB first — usually doesn't matter)
    ESP_ERROR_CHECK(app_buttons_init());
    ESP_ERROR_CHECK(app_usbhid_init());

    ESP_LOGI(TAG, "Initialization complete - joystick should be active");

    // Main loop can be almost empty now
    while (1) {
        // You can add simple status logging, sleep, or even delete this task
        vTaskDelay(pdMS_TO_TICKS(5000));
        ESP_LOGI(TAG, "Running... (joystick task is handling input)");
    }
}