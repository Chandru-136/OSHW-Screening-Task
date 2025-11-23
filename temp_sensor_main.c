#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_random.h"

void app_main(void)
{
    printf("Initializing simulated temperature sensor...\n");
    float temp = 25.0; 

    while (1) {
        float fluctuation = ((float)(esp_random() % 100) / 100.0) - 0.5;
        temp += fluctuation;
        printf("Temperature value %.2f °C\n", temp);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

