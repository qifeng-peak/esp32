/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-12 10:05:56
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-18 12:46:43
 * @FilePath: \esp32\components\module\sntp.c
 * @Description: module sntp
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "esp_log.h"

#include "sntp.h"

static const char *TAG = "module sntp";

static void _module_sntp_init(sntp_sync_time_cb_t callback)
{
    ESP_LOGI(TAG, "Initializing SNTP");
    esp_sntp_setoperatingmode(ESP_SNTP_OPMODE_POLL);
    esp_sntp_setservername(0, "pool.ntp.org");
    sntp_set_time_sync_notification_cb(callback);
#ifdef CONFIG_SNTP_TIME_SYNC_METHOD_SMOOTH
    sntp_set_sync_mode(SNTP_SYNC_MODE_SMOOTH);
#endif
    esp_sntp_init();
}

static void _sntp_obtain_time(void *sntp_config)
{
    module_sntp_config_t *config = (module_sntp_config_t *)sntp_config;

#if LWIP_DHCP_GET_NTP_SRV
    esp_sntp_servermode_dhcp(1);      // accept NTP offers from DHCP server, if any
#endif

    _module_sntp_init(config->callback);

    // wait for time to be set
    time_t now = 0;
    struct tm timeinfo = { 0 };
    int retry = 0;
    while (sntp_get_sync_status() == SNTP_SYNC_STATUS_RESET) {
        ESP_LOGI(TAG, "Waiting for system time to be set... (%d)", ++retry);
        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
    time(&now);
    localtime_r(&now, &timeinfo);
}

static void _module_sntp_task(void *pvParameter)
{
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);
    // Is time set? If not, tm_year will be (1970 - 1900).
    if (timeinfo.tm_year < (2023 - 1900)) {
        ESP_LOGE(TAG, "Time is not set yet. Connecting to WiFi and getting time over NTP.");
        _sntp_obtain_time(pvParameter);
        // update 'now' variable with current time
        time(&now);
    }
#ifdef CONFIG_SNTP_TIME_SYNC_METHOD_SMOOTH
    else {
        // add 500 ms error to the current system time.
        // Only to demonstrate a work of adjusting method!
        {
            ESP_LOGI(TAG, "Add a error for test adjtime");
            struct timeval tv_now;
            gettimeofday(&tv_now, NULL);
            int64_t cpu_time = (int64_t)tv_now.tv_sec * 1000000L + (int64_t)tv_now.tv_usec;
            int64_t error_time = cpu_time + 500 * 1000L;
            struct timeval tv_error = { .tv_sec = error_time / 1000000L, .tv_usec = error_time % 1000000L };
            settimeofday(&tv_error, NULL);
        }

        ESP_LOGI(TAG, "Time was set, now just adjusting it. Use SMOOTH SYNC method.");
        _sntp_obtain_time(pvParameter);
        // update 'now' variable with current time
        time(&now);
    }
#endif

    if (sntp_get_sync_mode() == SNTP_SYNC_MODE_SMOOTH) {
        struct timeval outdelta;
        while (sntp_get_sync_status() == SNTP_SYNC_STATUS_IN_PROGRESS) {
            adjtime(NULL, &outdelta);
            ESP_LOGI(TAG, "Waiting for adjusting time ... outdelta = %li sec: %li ms: %li us",
                (long)outdelta.tv_sec,
                outdelta.tv_usec / 1000,
                outdelta.tv_usec % 1000);
            vTaskDelay(2000 / portTICK_PERIOD_MS);
        }
    }

    vTaskDelete(NULL);
}

static void _sntp_init(module_sntp_config_t *config)
{
    ESP_LOGI(TAG, "sntp init create task.");
    xTaskCreatePinnedToCore(_module_sntp_task, TAG, SNTP_THREAD_STACK, (void *)config, SNTP_THREAD_PRIORITY, NULL, 0);
}

static module_sntp_t _sntp = {
    .init = _sntp_init
};

module_sntp_t *module_sntp_handle(void)
{
    return &_sntp;
}
