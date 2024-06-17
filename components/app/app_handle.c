/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:38
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-19 21:02:51
 * @FilePath: \esp32\components\app\app_handle.c
 * @Description: APP - aplication
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "app_handle.h"
#include "module.h"
#include "weather_page.h"

static const char *TAG = "app handle";
static TaskHandle_t _app_task_handle = NULL;
static module_t *_module = NULL;

// 先不初始化wifi, 让js上层去初始化
#if 0
static void _time_sync_notification_cb(struct timeval *tv)
{
    ESP_LOGW(TAG, "Notification of a time synchronization event");
}

static void _wifiEventHandler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        esp_wifi_connect();
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));

        xTaskNotify(arg, 5, eSetValueWithOverwrite);
    }
}

static void _module_app_task(void *pvParameter)
{
    (void)pvParameter;

    _module = module_get_handle();
    _module->app.time.init();

    wifi_config_t config = {
        .sta.ssid = DEFAULT_SSID,
        .sta.password = DEFAULT_PWD
    };

    _module->wifi.on(WIFI_EVENT, ESP_EVENT_ANY_ID, _wifiEventHandler, (void *)_app_task_handle, NULL);
    _module->wifi.on(IP_EVENT, IP_EVENT_STA_GOT_IP, _wifiEventHandler, (void *)_app_task_handle, NULL);
    _module->wifi.connect(&config);

    ESP_LOGW(TAG, "wait task notify...");
    uint32_t ulNotifiedValue;
    xTaskNotifyWait(0, 0xffffffff, &ulNotifiedValue, portMAX_DELAY);

    ESP_LOGW(TAG, "recv task notify... %d", ulNotifiedValue);
    module_sntp_config_t sntp_config = {
        .callback = _time_sync_notification_cb
    };
    _module->sntp.init(&sntp_config);

    vTaskDelete(_app_task_handle);
}
#else
static void _module_app_task(void *pvParameter)
{
    (void)pvParameter;

    _module = module_get_handle();
    _module->app.time.init();

    vTaskDelete(_app_task_handle);
}
#endif

void app_handle_init(void)
{
    ESP_LOGW(TAG, "app handle init.");
    xTaskCreatePinnedToCore(_module_app_task, TAG, APP_THREAD_STACK, NULL, APP_THREAD_PRIORITY, &_app_task_handle, 0);
}
