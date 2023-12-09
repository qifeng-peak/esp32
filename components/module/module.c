/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 15:34:21
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-25 18:38:20
 * @FilePath: \esp32\components\module\module.c
 * @Description: module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"
#include "esp_heap_caps.h"

#include "module.h"

static const char *TAG = "module";
static module_t *_module_handle = NULL;

int module_init(void)
{
    ESP_LOGW(TAG, "module init...");
    _module_handle = heap_caps_malloc(sizeof(module_t), MALLOC_CAP_DEFAULT);
    if (_module_handle != NULL) {
        ESP_LOGI(TAG, "malloc module handle size:%d succ", sizeof(module_t));
    } else {
        ESP_LOGI(TAG, "malloc module handle size:%d fail", sizeof(module_t));
        return -1;
    }

    memcpy(&_module_handle->wifi, module_wifi_handle(), sizeof(module_wifi_t));
    memcpy(&_module_handle->gui, module_gui_handle(), sizeof(module_gui_t));
    memcpy(&_module_handle->http, module_http_handle(), sizeof(module_http_t));
    memcpy(&_module_handle->spiffs, module_spiffs_handle(), sizeof(module_spiffs_t));
    memcpy(&_module_handle->app, module_app_handle(), sizeof(module_app_t));
    memcpy(&_module_handle->font, module_font_handle(), sizeof(module_font_t));
    memcpy(&_module_handle->sntp, module_sntp_handle(), sizeof(module_sntp_t));
    memcpy(&_module_handle->command, module_command_handle(), sizeof(module_command_t));
    memcpy(&_module_handle->mem, module_mem_handle(), sizeof(module_mem_t));
    return 0;
}

int module_deinit(void)
{
    ESP_LOGW(TAG, "module deinit...");
    heap_caps_free(_module_handle);
    return 0;
}

module_t *module_get_handle(void)
{
    return _module_handle;
}