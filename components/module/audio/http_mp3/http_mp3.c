/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 11:04:59
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 11:42:49
 * @FilePath: \esp32\components\module\audio\http_mp3\http_mp3.c
 * @Description: 
 * 
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#include <stdio.h>
#include <string.h>

#include <esp_http_client.h>
#include "esp_log.h"
#include "driver/i2s.h"

#include "ring_buffer.h"
#include "audio_wapper.h"
#include "http_mp3.h"

#define BUFFER_SIZE (300 * 1024)

const char *TAG = "http mp3";
static ring_buffer _ring_buffer;
static int _http_mp3_finsh = 0;

// HTTP请求事件处理函数
static esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id) {
        case HTTP_EVENT_ERROR:
            ESP_LOGE(TAG, "HTTP_EVENT_ERROR");
            break;
        case HTTP_EVENT_ON_CONNECTED:
            ESP_LOGI(TAG, "HTTP_EVENT_ON_CONNECTED");
            break;
        case HTTP_EVENT_HEADER_SENT:
            ESP_LOGI(TAG, "HTTP_EVENT_HEADER_SENT");
            break;
        case HTTP_EVENT_ON_HEADER:
            ESP_LOGI(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
            break;
        case HTTP_EVENT_ON_DATA:
            ESP_LOGI(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
            // 将数据写入音频输出环形缓冲区
            RB_Write_String(&_ring_buffer, evt->data, evt->data_len);
            break;
        case HTTP_EVENT_ON_FINISH:
            ESP_LOGI(TAG, "HTTP_EVENT_ON_FINISH");
            _http_mp3_finsh = 0;
            break;
        case HTTP_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "HTTP_EVENT_DISCONNECTED");
            break;
    }
    return ESP_OK;
}

static int _audio_wapper_init(module_audio_config_t *config)
{
    ESP_LOGW(TAG, "audio init");

    config->content = (void *)malloc(BUFFER_SIZE);
    if (config->content == NULL) {
        ESP_LOGE(TAG, "content malloc fail.");
        goto exit;
    }

    // 初始化环形缓冲区参数
    RB_Init(&_ring_buffer, config->content, BUFFER_SIZE);
    _http_mp3_finsh = 1;

    esp_http_client_config_t client_config = {
        .url = config->path,
        .event_handler = _http_event_handler
    };
    esp_http_client_handle_t client = esp_http_client_init(&client_config);
    esp_err_t err = esp_http_client_perform(client);
    if (err == ESP_OK) {
        ESP_LOGI(TAG, "HTTP GET Status = %d, content_length = %d",
                 esp_http_client_get_status_code(client),
                 esp_http_client_get_content_length(client));
    } else {
        ESP_LOGE(TAG, "HTTP GET request failed: %s", esp_err_to_name(err));
    }
    esp_http_client_cleanup(client);

exit:
    return 0;
}

static int _audio_wapper_read(module_audio_config_t *config)
{
    return _http_mp3_finsh;
}

static int _audio_wapper_write(module_audio_config_t *config, int length)
{
    ESP_LOGW(TAG, "ringbuffer is size:%d", (int)RB_Get_Length(&_ring_buffer));

    uint8_t content[1024] = { 0 };
    size_t write_len = 0;
    RB_Read_String(&_ring_buffer, content, length > 1024 ? 1024 : length);
    i2s_write(CONFIG_SPEAKER_I2S_CH, (int16_t *)config->content, length, &write_len, portMAX_DELAY);
    return 0;
}

static int _audio_wapper_deinit(module_audio_config_t *config)
{
    if (NULL != config->content) {
        free(config->content);
        config->content = NULL;
    }

    ESP_ERROR_CHECK(i2s_stop(CONFIG_SPEAKER_I2S_CH));
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_SPEAKER_I2S_CH));
    ESP_LOGW(TAG, "audio deinit");

    return 0;
}

static module_audio_wapper_t _http_mp3 = {
    .init = _audio_wapper_init,
    .read = _audio_wapper_read,
    .write = _audio_wapper_write,
    .deinit = _audio_wapper_deinit
};

module_audio_wapper_t *module_audio_http_mp3_handle(void)
{
    return &_http_mp3;
}
