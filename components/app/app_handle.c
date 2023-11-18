/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-12 14:31:50
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-18 15:23:00
 * @FilePath: \esp32\components\app\app_handle.c
 * @Description:
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */
 /*
  * @Author: unicorn-get-happy unicorn_boy@163.com
  * @Date: 2023-11-12 14:31:50
  * @LastEditors: unicorn-get-happy unicorn_boy@163.com
  * @LastEditTime: 2023-11-18 11:18:40
  * @FilePath: \esp32\components\app\app_handle.c
  * @Description: APP
  *
  * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
  */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "cJSON.h"

#include "char_conversion.h"
#include "module.h"
#include "app_handle.h"

static const char *TAG = "app handle";
static TaskHandle_t _app_task_handle = NULL;
static module_t *_module = NULL;

static void _gui_updata_time(void *arg)
{
    (void)arg;

    time_t now;
    struct tm timeinfo;
    char time_str[10];

    time(&now);
    setenv("TZ", "CST-8", 1);
    tzset();

    localtime_r(&now, &timeinfo);
    sprintf(time_str, "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
    _module->app.updata(APP_UPDATA_TIME, time_str);
}

static void _time_sync_notification_cb(struct timeval *tv)
{
    ESP_LOGW(TAG, "Notification of a time synchronization event");

    // 如果只是简单的每隔 1 秒更新 label，你可以选择使用定时器。
    // 这样可以更加精确地控制更新的时间间隔，并且不需要考虑任务执行的耗时问题。
    // 当然，如果你对定时器的管理比较陌生，或者觉得创建一个延时任务更加直观和方便，也可以选择后者。
    // 不过需要记得在任务中执行更新操作时，尽量避免耗时操作，以确保 label 的更新稳定性

    // 先更新日期
    time_t now;
    char strftime_buf[64];
    struct tm timeinfo;
    const char *weekdays[ ] = { "星期天", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六" };

    time(&now);
    // 将时区设置为中国标准时间
    setenv("TZ", "CST-8", 1);
    tzset();

    localtime_r(&now, &timeinfo);
    strftime(strftime_buf, sizeof(strftime_buf), "%c", &timeinfo);
    ESP_LOGI(TAG, "The current date/time is: %s", strftime_buf);

    sprintf(strftime_buf, "%d月%d日", timeinfo.tm_mon + 1, timeinfo.tm_mday);
    _module->app.updata(APP_UPDATA_DAY, strftime_buf);
    _module->app.updata(APP_UPDATA_WEEK, weekdays[timeinfo.tm_wday]);

    const esp_timer_create_args_t periodic_timer_args = {
        .callback = &_gui_updata_time,
        .name = "gui_updata_time"
    };
    esp_timer_handle_t periodic_timer;
    ESP_ERROR_CHECK(esp_timer_create(&periodic_timer_args, &periodic_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(periodic_timer, 1000 * 1000));
}

static esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id) {
        case HTTP_EVENT_ERROR:
            ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
            break;
        case HTTP_EVENT_ON_CONNECTED:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
            break;
        case HTTP_EVENT_HEADER_SENT:
            ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
            break;
        case HTTP_EVENT_ON_HEADER:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
            break;
        case HTTP_EVENT_ON_DATA:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
            break;
        case HTTP_EVENT_ON_FINISH:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
            break;
        case HTTP_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "HTTP_EVENT_DISCONNECTED");
            break;
    }
    return ESP_OK;
}

static char *_parse_city_json(char *buff)
{
    cJSON *root_json = NULL;
    cJSON *addr_json = NULL;
    cJSON *city_json = NULL;
    char *city_str = NULL;
    char *utf8_str = NULL;

    if (NULL == (root_json = cJSON_Parse(buff))) {
        ESP_LOGE(TAG, "Invalid json.");
        goto exit;
    }

    if (NULL == (city_json = cJSON_GetObjectItem(root_json, "city"))) {
        ESP_LOGE(TAG, "city is null.");
        goto exit;
    }

    if (NULL == (addr_json = cJSON_GetObjectItem(root_json, "addr"))) {
        ESP_LOGE(TAG, "addr is null.");
        goto exit;
    }

    city_str = malloc(strlen(city_json->valuestring) + 1);
    strcpy(city_str, city_json->valuestring);

    utf8_str = malloc(strlen(city_str) * 2 + 1);
    gb2312ToUtf8(utf8_str, strlen(city_str) * 2 + 1, city_str, strlen(city_str));
    ESP_LOGI(TAG, "当前城市[%s]", utf8_str);

    free(city_str);

exit:
    cJSON_Delete(root_json);
    free(buff);
    return utf8_str;
}

static void _get_wether_info()
{
    char *city_str = NULL;
    char *city_encode_str = NULL;
    char *get_weather_json = NULL;
    char get_weather_url[150] = {};
    char updata_str[16] = {};
    cJSON *root_json = NULL;
    cJSON *arr_json = NULL;
    cJSON *location_json = NULL;
    cJSON *city_json = NULL;
    cJSON *now_json = NULL;
    cJSON *temperature_json = NULL;
    cJSON *air_quality_json = NULL;
    cJSON *last_update_json = NULL;

    esp_http_client_config_t config = {
        .url = "http://whois.pconline.com.cn/ipJson.jsp?ip=xxx.xxx.xxx.xxx&json=true",
        .event_handler = _http_event_handler
    };

    city_str = _parse_city_json((char *)_module->http.get(&config));
    if (NULL == city_str) {
        ESP_LOGE(TAG, "get wether info fail.");
        goto exit;
    }

    city_encode_str = utf8_url_encode(city_str);
    free(city_str);
    sprintf(get_weather_url, "http://api.seniverse.com/v3/weather/now.json?key=SWaCmu3LmzT_kS21g&location=%s&language=zh-Hans&unit=c", city_encode_str);

    config.url = get_weather_url;
    get_weather_json = (char *)_module->http.get(&config);
    ESP_LOGW(TAG, "get_weather_json = %s", get_weather_json);

    if (NULL == (root_json = cJSON_Parse(get_weather_json))
        || NULL == (arr_json = cJSON_GetObjectItem(root_json, "results"))
        || NULL == (location_json = cJSON_GetObjectItem(cJSON_GetArrayItem(arr_json, 0), "location"))
        || NULL == (city_json = cJSON_GetObjectItem(location_json, "name"))
        || NULL == (last_update_json = cJSON_GetObjectItem(cJSON_GetArrayItem(arr_json, 0), "last_update"))
        || NULL == (now_json = cJSON_GetObjectItem(cJSON_GetArrayItem(arr_json, 0), "now"))
        || NULL == (temperature_json = cJSON_GetObjectItem(now_json, "temperature"))
        || NULL == (air_quality_json = cJSON_GetObjectItem(now_json, "text"))) {
        ESP_LOGE(TAG, "Invalid json.");
        goto exit;
    }

    // 更新当前获取到的信息
    _module->app.updata(APP_UPDATA_CITY, city_json->valuestring);

    sprintf(updata_str, "%s℃", temperature_json->valuestring);
    _module->app.updata(APP_UPDATA_TEMP, updata_str);

    memset(updata_str, 0, sizeof(updata_str));
    sprintf(updata_str, "%s%%", temperature_json->valuestring);
    _module->app.updata(APP_UPDATA_HUM, updata_str);

    memset(updata_str, 0, sizeof(updata_str));
    sprintf(updata_str, "最低温度%s℃", temperature_json->valuestring);
    _module->app.updata(APP_UPDATA_LOW_TEMP, updata_str);

    _module->app.updata(APP_UPDATA_AIR_QUALITY, air_quality_json->valuestring);

exit:
    cJSON_Delete(root_json);
    free(get_weather_json);
    free(city_encode_str);
    return;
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
    _module->wifi.init();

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
    _get_wether_info();

    vTaskDelete(_app_task_handle);
}

void app_handle_init(void)
{
    ESP_LOGW(TAG, "app handle init.");
    xTaskCreatePinnedToCore(_module_app_task, TAG, APP_THREAD_STACK, NULL, APP_THREAD_PRIORITY, &_app_task_handle, 1);
}
