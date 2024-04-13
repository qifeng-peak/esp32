/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 17:06:56
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-11 14:37:23
 * @FilePath: \esp32\components\module\spiffs\spiffs.c
 * @Description: spiffs module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_err.h"
#include "esp_log.h"
#include "esp_spiffs.h"

#include "spiffs.h"

static const char *TAG = "module spiffs";

static int _module_spiffs_init(void)
{
    ESP_LOGW(TAG, "Initializing SPIFFS");

    esp_vfs_spiffs_conf_t spiffs_config = {
        .base_path = SPIFFS_PATH,
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = false
    };

    esp_err_t ret = esp_vfs_spiffs_register(&spiffs_config);

    if (ret != ESP_OK) {
        if (ret == ESP_FAIL) {
            ESP_LOGE(TAG, "Failed to mount or format filesystem");
        } else if (ret == ESP_ERR_NOT_FOUND) {
            ESP_LOGE(TAG, "Failed to find SPIFFS partition");
        } else {
            ESP_LOGE(TAG, "Failed to initialize SPIFFS (%s)", esp_err_to_name(ret));
        }
        return -1;
    }

    size_t total = 0, used = 0;
    ret = esp_spiffs_info(NULL, &total, &used);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get SPIFFS partition information (%s)", esp_err_to_name(ret));
    } else {
        ESP_LOGI(TAG, "Partition size: total: %d, used: %d", total, used);
    }

    return 0;
}

int _module_spiffs_deinit(void)
{
    esp_vfs_spiffs_unregister(NULL);
    return 0;
}

static module_spiffs_t spiffs = {
    .init = _module_spiffs_init,
    .deinit = _module_spiffs_deinit
};

module_spiffs_t *module_spiffs_handle(void)
{
    return &spiffs;
}