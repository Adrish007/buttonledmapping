/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

typedef void (*onPress)(void);

typedef struct {
    uint8_t pinValue;
    onPress buttonPressCallback;
} pin_struct_t;

pin_struct_t pinMap[40];

uint8_t btn1 = GPIO_NUM_27;
uint8_t btn2 = GPIO_NUM_25;

void toggle_led()
{
    static int level = 0;
    level = !level; // Toggle between 0 and 1
    gpio_set_level(GPIO_NUM_2, level);
}

static void IRAM_ATTR gpio_isr_handler(void* arg)
{
    uint8_t gpio_num = * (uint8_t*)arg;
    pinMap[gpio_num].buttonPressCallback();
}

void app_main(void)
{
    printf("Welcome to LED PIN Mapping!\n");

    pinMap[27] = (pin_struct_t){ .pinValue = GPIO_NUM_27, .buttonPressCallback = toggle_led };
    pinMap[25] = (pin_struct_t){ .pinValue = GPIO_NUM_25, .buttonPressCallback = toggle_led };

    // Configure GPIO 27 and 25 as input with pull-down and interrupt on rising edge
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << GPIO_NUM_27) | (1ULL << GPIO_NUM_25),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_POSEDGE
    };
    gpio_config(&io_conf);

    // Configure GPIO2 as output (onboard LED for most ESP32 boards)
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);

    // Install GPIO ISR service
    gpio_install_isr_service(0);

    // Add ISR handler for GPIO 27
    gpio_isr_handler_add(GPIO_NUM_27, gpio_isr_handler, (void*)&pinMap[27].pinValue);

    // Add ISR handler for GPIO 25
    gpio_isr_handler_add(GPIO_NUM_25, gpio_isr_handler, (void*)&pinMap[25].pinValue);

    gpio_set_level(GPIO_NUM_2, 1);

    while (1)
    {
        /* code */
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1 second
    }
    
}