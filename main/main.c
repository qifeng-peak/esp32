#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main()
{
    printf("Hello World!\n");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}