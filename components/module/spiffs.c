/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 17:06:56
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-12 14:47:00
 * @FilePath: \esp32\components\module\spiffs.c
 * @Description: spiffs module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_err.h"
#include "esp_log.h"
#include "esp_spiffs.h"

#include "spiffs.h"

static const char *TAG = "spiffs";

static esp_vfs_spiffs_conf_t *_spiffs_config = NULL;

static int _module_spiffs_init(void)
{
    ESP_LOGW(TAG, "Initializing SPIFFS");

    _spiffs_config = (esp_vfs_spiffs_conf_t *)malloc(sizeof(esp_vfs_spiffs_conf_t));
    if (_spiffs_config == NULL) {
        ESP_LOGE(TAG, "malloc fail.");
        return -1;
    }

    _spiffs_config->base_path = SPIFFS_PATH;
    _spiffs_config->partition_label = NULL;
    _spiffs_config->max_files = 5;
    _spiffs_config->format_if_mount_failed = false;

    esp_err_t ret = esp_vfs_spiffs_register(_spiffs_config);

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
    int ret = -1;
    if (_spiffs_config != NULL) {
        esp_vfs_spiffs_unregister(_spiffs_config->partition_label);
        ESP_LOGE(TAG, "SPIFFS unmounted succ.");
        ret = 0;
    } else {
        ESP_LOGE(TAG, "SPIFFS unmounted fail.");
    }

    return ret;
}

void _module_spiffs_test(void)
{
    // Use POSIX and C standard library functions to work with files.
    // First create a file.
    ESP_LOGI(TAG, "Opening file");
    FILE *f = fopen("/spiffs/hello.txt", "w");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file for writing");
        return;
    }
    fprintf(f, "Hello World!\n");
    fclose(f);
    ESP_LOGI(TAG, "File written");

    // Check if destination file exists before renaming
    struct stat st;
    if (stat("/spiffs/foo.txt", &st) == 0) {
        // Delete it if it exists
        unlink("/spiffs/foo.txt");
    }

    // Rename original file
    ESP_LOGI(TAG, "Renaming file");
    if (rename("/spiffs/hello.txt", "/spiffs/foo.txt") != 0) {
        ESP_LOGE(TAG, "Rename failed");
        return;
    }

    // Open renamed file for reading
    ESP_LOGI(TAG, "Reading file");
    f = fopen("/spiffs/foo.txt", "r");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file for reading");
        return;
    }
    char line[64];
    fgets(line, sizeof(line), f);
    fclose(f);
    // strip newline
    char *pos = strchr(line, '\n');
    if (pos) {
        *pos = '\0';
    }
    ESP_LOGI(TAG, "Read from file: '%s'", line);
}

static module_spiffs_t spiffs = {
    .init = _module_spiffs_init,
    .deinit = _module_spiffs_deinit,
    .test = _module_spiffs_test
};

module_spiffs_t *module_spiffs_handle(void)
{
    return &spiffs;
}