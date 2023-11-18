/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 15:34:21
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-11 11:22:58
 * @FilePath: \esp32\components\module\module.c
 * @Description: module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"

#include "module.h"

static const char *TAG = "module";
static module_t s_module_handle;

int module_init(void)
{
    ESP_LOGW(TAG, "module init...");

    memcpy(&s_module_handle.wifi, module_wifi_handle(), sizeof(module_wifi_t));
    memcpy(&s_module_handle.gui, module_gui_handle(), sizeof(module_gui_t));
    memcpy(&s_module_handle.http, module_http_handle(), sizeof(module_http_t));
    memcpy(&s_module_handle.spiffs, module_spiffs_handle(), sizeof(module_spiffs_t));
    memcpy(&s_module_handle.app, module_app_handle(), sizeof(module_app_t));
    memcpy(&s_module_handle.font, module_font_handle(), sizeof(module_font_t));
    memcpy(&s_module_handle.sntp, module_sntp_handle(), sizeof(module_sntp_t));
    memcpy(&s_module_handle.command, module_command_handle(), sizeof(module_command_t));

    return 0;
}

int module_deinit(void)
{
    ESP_LOGW(TAG, "module deinit...");
    return 0;
}

module_t *module_get_handle(void)
{
    return &s_module_handle;
}