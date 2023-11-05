/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 09:47:25
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-05 13:50:17
 * @FilePath: \esp32\main\main.cpp
 * @Description: main 函数
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#include "module/gui.h"

static const char *TAG = "main";

extern "C" void app_main(void) {
    ESP_LOGD(TAG, "app main init...");

    gui.init();
}
