#include "app_buttons.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tinyusb.h"           // for tud_mounted() and tud_hid_ready()
#include "class/hid/hid_device.h"  // for tud_hid_report()

// Change these GPIO numbers to match your actual wiring!
#define BUTTON_UP    GPIO_NUM_1
#define BUTTON_DOWN  GPIO_NUM_2
#define BUTTON_LEFT  GPIO_NUM_3
#define BUTTON_RIGHT GPIO_NUM_4
#define BUTTON_A     GPIO_NUM_5
#define BUTTON_B     GPIO_NUM_6
#define BUTTON_X     GPIO_NUM_7
#define BUTTON_Y     GPIO_NUM_8
#define BUTTON_L1    GPIO_NUM_9
#define BUTTON_R1    GPIO_NUM_10
#define BUTTON_START GPIO_NUM_11
#define BUTTON_SELECT GPIO_NUM_12
// Add more buttons here if needed (up to 16 in the report descriptor)

static const char *TAG = "app_buttons";

// Joystick report structure - must match your HID report descriptor exactly
typedef struct __attribute__((packed)) {
    uint8_t  report_id;     // 1
    int8_t   x;             // -127 left .. 127 right
    int8_t   y;             // -127 up   .. 127 down
    uint16_t buttons;       // 16 bits = 16 buttons
    uint8_t  hat;           // 0..7 directions or 8 = neutral
} joystick_report_t;

static void joystick_task(void *arg)
{
    joystick_report_t report = {0};
    report.report_id = 1;
    report.hat = 8;           // neutral hat position

    ESP_LOGI(TAG, "Joystick task started");

    while (1) {
        if (tud_mounted() && tud_hid_ready()) {
            report.x = 0;
            report.y = 0;
            report.buttons = 0;

            // D-Pad / left stick simulation (digital)
            if (gpio_get_level(BUTTON_UP)    == 0) report.y = -127;   // forward/up
            if (gpio_get_level(BUTTON_DOWN)  == 0) report.y =  127;   // backward/down
            if (gpio_get_level(BUTTON_LEFT)  == 0) report.x = -127;   // left
            if (gpio_get_level(BUTTON_RIGHT) == 0) report.x =  127;   // right

            // Face buttons (A/B/X/Y)
            if (gpio_get_level(BUTTON_A)     == 0) report.buttons |= (1 << 0);
            if (gpio_get_level(BUTTON_B)     == 0) report.buttons |= (1 << 1);
            if (gpio_get_level(BUTTON_X)     == 0) report.buttons |= (1 << 2);
            if (gpio_get_level(BUTTON_Y)     == 0) report.buttons |= (1 << 3);

            // Shoulder buttons
            if (gpio_get_level(BUTTON_L1)    == 0) report.buttons |= (1 << 4);
            if (gpio_get_level(BUTTON_R1)    == 0) report.buttons |= (1 << 5);

            // Start / Select
            if (gpio_get_level(BUTTON_START) == 0) report.buttons |= (1 << 6);
            if (gpio_get_level(BUTTON_SELECT)== 0) report.buttons |= (1 << 7);

            // Send the report
            tud_hid_report(0, &report, sizeof(report));
        }

        // ~100 Hz polling rate – good balance between responsiveness and CPU usage
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

esp_err_t app_buttons_init(void)
{
    ESP_LOGI(TAG, "Initializing buttons...");

    // Array of all used GPIOs for easier configuration
    const gpio_num_t buttons[] = {
        BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT,
        BUTTON_A, BUTTON_B, BUTTON_X, BUTTON_Y,
        BUTTON_L1, BUTTON_R1, BUTTON_START, BUTTON_SELECT
    };

    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,     // no interrupts needed
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,   // internal pull-up → button to GND = pressed (active low)
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pin_bit_mask = 0
    };

    // Set bit mask for all buttons
    for (size_t i = 0; i < sizeof(buttons)/sizeof(buttons[0]); i++) {
        io_conf.pin_bit_mask |= (1ULL << buttons[i]);
    }

    ESP_ERROR_CHECK(gpio_config(&io_conf));

    // Create the joystick task
    BaseType_t ret = xTaskCreate(
        joystick_task,
        "joystick_task",
        2048,           // stack size – should be enough
        NULL,
        5,              // priority – medium
        NULL
    );

    if (ret != pdPASS) {
        ESP_LOGE(TAG, "Failed to create joystick task");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Buttons initialized and joystick task started");
    return ESP_OK;
}