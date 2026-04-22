#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tinyusb.h"
#include "class/hid/hid_device.h"
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "MotionController.h"

#define I2C_MASTER_SCL_IO           6
#define I2C_MASTER_SDA_IO           5
#define I2C_MASTER_NUM              0
#define I2C_MASTER_FREQ_HZ          400000

#define BUTTON_RADIAL GPIO_NUM_4
#define BUTTON_MENU   GPIO_NUM_43

// TinyUSB descriptor definitions (Proof of concept)
static const uint8_t hid_report_descriptor[] = {
    TUD_HID_REPORT_DESC_GAMEPAD() // simplified for untesed poc
};

static void i2c_master_init() {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);
}

static void buttons_init() {
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL<<BUTTON_RADIAL) | (1ULL<<BUTTON_MENU),
        .pull_down_en = 0,
        .pull_up_en = 1,
    };
    gpio_config(&io_conf);
}

void app_main(void) {
    printf("Initializing SpaceMouse Proof of Concept...\n");
    
    // Initialize I2C, buttons, and motion controller
    i2c_master_init();
    buttons_init();
    MotionController_Init();

    // Initialize TinyUSB
    const tinyusb_config_t tusb_cfg = {
        .device_descriptor = NULL,
        .string_descriptor = NULL,
        .external_phy = false,
        .configuration_descriptor = NULL,
    };
    ESP_ERROR_CHECK(tinyusb_driver_install(&tusb_cfg));

    MagData_t mag1 = {0}, mag2 = {0}, mag3 = {0};
    MotionData_t motion = {0};

    while (1) {
        // Here you would read from TCA9544A and TLE493D sensors
        // mag1 = ReadSensor(1);
        // mag2 = ReadSensor(2);
        // mag3 = ReadSensor(3);

        MotionController_Update(mag1, mag2, mag3, &motion);

        if (tud_hid_ready()) {
            // Send report over USB
            // tud_hid_report(0, &report, sizeof(report));
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
