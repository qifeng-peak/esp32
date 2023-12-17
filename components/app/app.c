/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-23 18:23:09
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:21:21
 * @FilePath: \esp32\components\app\app.c
 * @Description: app
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */


#include <stdio.h>
#include <string.h>

#include "app.h"
#include "app_handle.h"
#include "weather_page.h"
#include "home_page.h"
#include "wifi_page.h"
#include "mem_page.h"
#include "time_page.h"
#include "setting_page.h"

static int _app_init(void);
static int _app_deinit(void);

static const char *TAG = "module app";
static module_app_t _app = {
    .init = _app_init,
    .deinit = _app_deinit
};

static int _app_init(void)
{
    ESP_LOGW(TAG, "app init...");

    app_handle_init();
    return 0;
}

static int _app_deinit(void)
{
    ESP_LOGW(TAG, "app deinit...");
    return 0;
}

module_app_t *module_app_handle(void)
{
    memcpy(&_app.home, home_page_handle(), sizeof(module_page_t));
    memcpy(&_app.weather, weather_page_handle(), sizeof(module_page_t));
    memcpy(&_app.wifi, wifi_page_handle(), sizeof(module_page_t));
    memcpy(&_app.mem, mem_page_handle(), sizeof(module_page_t));
    memcpy(&_app.time, time_page_handle(), sizeof(module_page_t));
    memcpy(&_app.setting, setting_page_handle(), sizeof(module_page_t));
    return &_app;
}