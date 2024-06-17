/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 15:34:21
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-01-07 14:16:11
 * @FilePath: \esp32\components\module\module.c
 * @Description: module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"
#include "module.h"

static const char *TAG = "module";
static module_t *_module_handle = NULL;

int module_init(void)
{
    ESP_LOGW(TAG, "module init...");
    _module_handle = (module_t *)realize_unit_mem_malloc(sizeof(module_t));
    assert(_module_handle);

    memcpy(&_module_handle->nvs, module_nvs_handle(), sizeof(module_nvs_t));
    memcpy(&_module_handle->wifi, module_wifi_handle(), sizeof(module_wifi_t));
    memcpy(&_module_handle->gui, module_gui_handle(), sizeof(module_gui_t));
    memcpy(&_module_handle->http, module_http_handle(), sizeof(module_http_t));
    memcpy(&_module_handle->spiffs, module_spiffs_handle(), sizeof(module_spiffs_t));
    memcpy(&_module_handle->app, module_app_handle(), sizeof(module_app_t));
    memcpy(&_module_handle->font, module_font_handle(), sizeof(module_font_t));
    memcpy(&_module_handle->sntp, module_sntp_handle(), sizeof(module_sntp_t));
    memcpy(&_module_handle->command, module_command_handle(), sizeof(module_command_t));
    memcpy(&_module_handle->mem, module_mem_handle(), sizeof(module_mem_t));
    memcpy(&_module_handle->sdspi, module_sdspi_handle(), sizeof(module_sdspi_t));
    memcpy(&_module_handle->recode, module_recode_handle(), sizeof(module_recode_t));
    memcpy(&_module_handle->audio, module_audio_handle(), sizeof(module_audio_t));
    memcpy(&_module_handle->websocket, module_websocket_handle(), sizeof(module_websocket_t));
    return 0;
}

int module_deinit(void)
{
    ESP_LOGW(TAG, "module deinit...");

    if (_module_handle != NULL) {
        realize_unit_mem_free(_module_handle);
    }
    return 0;
}

module_t *module_get_handle(void)
{
    return _module_handle;
}