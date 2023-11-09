/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 09:47:25
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:50:56
 * @FilePath: \esp32\main\main.c
 * @Description: main 函数;
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "cJSON.h"

#include "char_conversion.h"
#include "module/module.h"

static const char *TAG = "main";
static module_t *module = NULL;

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

    esp_http_client_config_t config = {
        .url = "http://whois.pconline.com.cn/ipJson.jsp?ip=xxx.xxx.xxx.xxx&json=true",
        .event_handler = _http_event_handler
    };

    city_str = _parse_city_json((char *)module->http.get(&config));
    if (city_str != NULL) {
        city_encode_str = utf8_url_encode(city_str);
        free(city_str);

        sprintf(get_weather_url, "http://api.seniverse.com/v3/weather/now.json?key=SWaCmu3LmzT_kS21g&location=%s&language=zh-Hans&unit=c", city_encode_str);

        config.url = get_weather_url;
        get_weather_json = (char *)module->http.get(&config);
        ESP_LOGW(TAG, "get_weather_json = %s", get_weather_json);

        cJSON *json_root = cJSON_Parse(get_weather_json);
        if (json_root != NULL) {
            cJSON *cjson_arr = cJSON_GetObjectItem(json_root, "results");
            cJSON *cjson_location = cJSON_GetObjectItem(cJSON_GetArrayItem(cjson_arr, 0), "location");
            ESP_LOGI(TAG, "城市 -> %s\r\n", cJSON_GetObjectItem(cjson_location, "name")->valuestring);
            cJSON *cjson_now = cJSON_GetObjectItem(cJSON_GetArrayItem(cjson_arr, 0), "now");
            ESP_LOGI(TAG, "天气 -> %s\r\n", cJSON_GetObjectItem(cjson_now, "text")->valuestring);
            ESP_LOGI(TAG, "气温 -> %s\r\n", cJSON_GetObjectItem(cjson_now, "temperature")->valuestring);

            cJSON_Delete(json_root);
        }

        free(get_weather_json);
        free(city_encode_str);
    }
}

static void _wifiEventHandler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        // esp_wifi_connect();
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        _get_wether_info();
    }
}

void app_main(void)
{
    ESP_LOGD(TAG, "app main init...");

    module_init();

    module = module_get_handle();

    module->gui.init();

    module_wifi_config_t wifi_config = {
        .event_handler = &_wifiEventHandler,
        .event_handler_arg = NULL
    };
    module->wifi.init(&wifi_config);

    module->spiffs.init();
    module->spiffs.test();

    module->wifi.connect();
}
