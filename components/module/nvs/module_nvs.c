/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-19 21:03:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-21 10:05:52
 * @FilePath: \esp32\components\module\nvs\module_nvs.c
 * @Description: module nvs
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "module_nvs.h"

#define DEFAULT_NVS_NAME "storage"

static const char *TAG = "module nvs";

static int _nvs_set(module_nvs_type_t type, const char *key, void *value)
{
    esp_err_t ret;
    nvs_handle_t nvs_handle;

    ret = nvs_open(DEFAULT_NVS_NAME, NVS_READWRITE, &nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) opening NVS handle!", esp_err_to_name(ret));
        goto exit;
    }

    switch (type) {
        case MODULE_NVS_STRING:
            ESP_LOGD(TAG, "set string is: %s", (char *)value);
            ret = nvs_set_str(nvs_handle, key, (char *)value);
            break;

        case MODULE_NVS_INT:
            ESP_LOGD(TAG, "set int is: %d", *(int32_t *)value);
            ret = nvs_set_i32(nvs_handle, key, *(int32_t *)value);
            break;

        default:
            break;
    }

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) storing str_value in NVS!", esp_err_to_name(ret));
        goto close;
    }

    ret = nvs_commit(nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) committing NVS changes!", esp_err_to_name(ret));
    }

close:
    nvs_close(nvs_handle);

exit:
    return 0;
}

static int _nvs_get(module_nvs_type_t type, const char *key, void *value)
{
    esp_err_t ret;
    nvs_handle_t nvs_handle;
    size_t len;

    ret = nvs_open(DEFAULT_NVS_NAME, NVS_READWRITE, &nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) opening NVS handle!", esp_err_to_name(ret));
        goto exit;
    }

    switch (type) {
        case MODULE_NVS_STRING:
            ret = nvs_get_str(nvs_handle, key, (char *)value, &len);
            break;

        case MODULE_NVS_INT:
            ret = nvs_get_i32(nvs_handle, key, (int32_t *)value);
            break;

        default:
            break;
    }

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) storing str_value in NVS!", esp_err_to_name(ret));
        goto close;
    }

close:
    nvs_close(nvs_handle);

exit:
    return 0;
}

static void _shutdown_handler(void)
{
    esp_err_t ret;
    nvs_handle_t nvs_handle;

    // 打开默认NVS分区
    ret = nvs_open(DEFAULT_NVS_NAME, NVS_READWRITE, &nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) opening NVS handle!", esp_err_to_name(ret));
        goto exit;
    }

    // 提交写入到NVS
    ret = nvs_commit(nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error (%s) committing NVS changes!", esp_err_to_name(ret));
    }

    // 关闭NVS句柄
    nvs_close(nvs_handle);

exit:
    return;
}

static int _nvs_init(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // 关机在提交挂起的nvs
    ESP_ERROR_CHECK(esp_register_shutdown_handler(&_shutdown_handler));

    return 0;
}

static int _nvs_deinit(void)
{
    nvs_flash_deinit();
    return 0;
}

static module_nvs_t _nvs = {
    .init = _nvs_init,
    .deinit = _nvs_deinit,
    .set = _nvs_set,
    .get = _nvs_get
};

module_nvs_t *module_nvs_handle(void)
{
    return &_nvs;
}
