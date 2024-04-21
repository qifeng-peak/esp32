/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-19 21:09:06
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-21 14:36:47
 * @FilePath: \esp32\components\module\websocket\module_websocket.c
 * @Description: websocket
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "esp_log.h"
#include "esp_websocket_client.h"

#include "mbedtls/base64.h"
#include "mbedtls/md.h"

#include "cJSON.h"

#include "module/mem/mem.h"
#include "module_websocket.h"

#define QUEUE_LENGTH 10

#define HOST_NAME "aiui.xf-yun.com"
#define WS_HOST_NAME "/v2/aiint/ws"

static const char *TAG = "module websocket";

static QueueHandle_t _xQueue;
static esp_websocket_client_handle_t _websocket_client;
static char *_websocket_request_data = NULL;

static int _websocket_send(module_websocket_msg_t *msg);

// URL编码（UTF-8）
static char *utf8_url_encode(const char *str)
{
    const char *hex = "0123456789ABCDEF";
    char *encoded_str = realize_unit_mem_malloc(strlen(str) * 3 + 1); // 预留足够的空间，每个字符最多需要三个字符
    if (encoded_str == NULL) {
        return NULL; // 内存分配失败
    }

    char *ptr = encoded_str;

    while (*str) {
        unsigned char c = *str++;
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            *ptr++ = c;
        } else if (c == ' ') {
            *ptr++ = '+';
        } else {
            *ptr++ = '%';
            *ptr++ = hex[c >> 4];
            *ptr++ = hex[c & 0x0F];
        }
    }

    *ptr = '\0'; // 添加字符串结束符
    return encoded_str;
}

// 获取RFC1123时间
static void _get_RFC1123_date_string(char *data)
{
    time_t rawtime;
    struct tm *timeinfo;

    // 获取当前时间
    time(&rawtime);
    timeinfo = gmtime(&rawtime);

    // 格式化日期字符串
    strftime(data, 30, "%a, %d %b %Y %H:%M:%S GMT", timeinfo);
}

// 编码Base64
static char *_base64_encode(unsigned char *input, size_t input_len)
{
    int ret = -1;
    size_t outsize = 0;
    unsigned char *output = NULL;

    output = realize_unit_mem_calloc(1, input_len * 2);
    if (output == NULL) {
        ESP_LOGE(TAG, "base64 encode malloc fail.");
        return NULL;
    }

    ret = mbedtls_base64_encode((unsigned char *)output, input_len * 2, &outsize, (unsigned char *)input, input_len);
    if (ret != 0) {
        ESP_LOGE(TAG, "base64 encode error.");
        return NULL;
    }

    return (char *)output;
}

// 解码Base64
static char *_base64_decode(unsigned char *input, size_t input_len)
{
    int ret = -1;
    size_t outsize = 0;
    unsigned char *output = NULL;
    int output_len = input_len * 3 / 4 + 1;

    output = realize_unit_mem_calloc(1, output_len);
    if (output == NULL) {
        ESP_LOGE(TAG, "base64 decode malloc fail.");
        return NULL;
    }

    ret = mbedtls_base64_decode(output, output_len, &outsize, (unsigned char *)input, input_len);
    if (ret != 0) {
        ESP_LOGE(TAG, "base64 decode error.");
        return NULL;
    }

    return (char *)output;
}

// sha256加密
static int _create_hmac_sha256_signature(char *key, int key_len, char *content, int content_len, unsigned char *output)
{
    const mbedtls_md_info_t *res_info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    return mbedtls_md_hmac(res_info, (const unsigned char *)key, key_len, (const unsigned char *)content, content_len, output);
}

// 构建对话json
static char *_build_request_dialogue(char *dialogue)
{
#if 0
    {
        "uid": "542364100038b2d5",
            "app_id" : "38dba4a7"
    }
#endif

    // 创建JSON对象
    cJSON *root = cJSON_CreateObject();
    cJSON *header = cJSON_CreateObject();
    cJSON *parameter = cJSON_CreateObject();
    cJSON *nlp = cJSON_CreateObject();
    cJSON *nlp_content = cJSON_CreateObject();
    cJSON *payload = cJSON_CreateObject();
    cJSON *text = cJSON_CreateObject();

    char *dialogue_base64 = _base64_encode((unsigned char *)dialogue, strlen(dialogue));
    ESP_LOGW(TAG, "dialogue_base64: %s", dialogue_base64);

    // 设置header字段
    cJSON_AddItemToObject(root, "header", header);
    cJSON_AddStringToObject(header, "sn", "542364100038b2d5");
    cJSON_AddStringToObject(header, "uid", "542364100038b2d5");
    cJSON_AddStringToObject(header, "appid", "38dba4a7");
    cJSON_AddStringToObject(header, "stmid", "text-1");
    cJSON_AddNumberToObject(header, "status", 3);
    cJSON_AddStringToObject(header, "scene", "main");
    cJSON_AddNumberToObject(header, "msc.lat", 22.55331);
    cJSON_AddNumberToObject(header, "msc.lng", 113.921112);

    // 设置parameter字段
    cJSON_AddItemToObject(root, "parameter", parameter);
    cJSON_AddItemToObject(parameter, "nlp", nlp);
    cJSON_AddStringToObject(nlp, "sub_scene", "cbm_v45");
    cJSON_AddFalseToObject(nlp, "new_session");
    cJSON_AddItemToObject(nlp, "nlp", nlp_content);
    cJSON_AddStringToObject(nlp_content, "compress", "raw");
    cJSON_AddStringToObject(nlp_content, "format", "json");
    cJSON_AddStringToObject(nlp_content, "encoding", "utf8");

    // 设置payload字段
    cJSON_AddItemToObject(root, "payload", payload);
    cJSON_AddItemToObject(payload, "text", text);
    cJSON_AddStringToObject(text, "compress", "raw");
    cJSON_AddStringToObject(text, "format", "plain");
    cJSON_AddStringToObject(text, "text", dialogue_base64);
    cJSON_AddStringToObject(text, "encoding", "utf8");
    cJSON_AddNumberToObject(text, "status", 3);

    // 将JSON对象转换为字符串
    char *json_string = cJSON_PrintUnformatted(root);
    realize_unit_mem_free(dialogue_base64);

    // 释放JSON对象
    cJSON_Delete(root);

    return json_string;
}

// 构建tts json
static char *_build_request_tts_url(char *tts_text)
{
    ESP_LOGD(TAG, "start build tts text: %s", tts_text);

    // 创建JSON对象
    cJSON *root = cJSON_CreateObject();
    cJSON *header = cJSON_CreateObject();
    cJSON *parameter = cJSON_CreateObject();
    cJSON *tts = cJSON_CreateObject();
    cJSON *tts_content = cJSON_CreateObject();
    cJSON *payload = cJSON_CreateObject();
    cJSON *text = cJSON_CreateObject();

    char *tts_text_base64 = _base64_encode((unsigned char *)tts_text, strlen(tts_text));
    if (tts_text_base64 == NULL) {
        return NULL;
    }

    char stmid[32] = { 0 };
    sprintf(stmid, "tts%ld-%d", time(NULL), strlen(tts_text));

    // 设置header字段
    cJSON_AddItemToObject(root, "header", header);
    cJSON_AddStringToObject(header, "sn", "542364100038b2d5");
    cJSON_AddStringToObject(header, "uid", "542364100038b2d5");
    cJSON_AddStringToObject(header, "appid", "38dba4a7");
    cJSON_AddStringToObject(header, "stmid", stmid);
    cJSON_AddNumberToObject(header, "status", 3);
    cJSON_AddStringToObject(header, "scene", "IFLYTEK.tts");

    // 设置parameter字段
    cJSON_AddItemToObject(root, "parameter", parameter);
    cJSON_AddItemToObject(parameter, "tts", tts);
    cJSON_AddStringToObject(tts, "vcn", "x2_xiaojuan");
    cJSON_AddStringToObject(tts, "tts_res_type", "url");
    cJSON_AddItemToObject(tts, "tts", tts_content);
    cJSON_AddNumberToObject(tts_content, "channels", 1);
    cJSON_AddNumberToObject(tts_content, "sample_rate", 16000);
    cJSON_AddNumberToObject(tts_content, "bit_depth", 16);
    cJSON_AddStringToObject(tts_content, "encoding", "lame");

    // 设置payload字段
    cJSON_AddItemToObject(root, "payload", payload);
    cJSON_AddItemToObject(payload, "text", text);
    cJSON_AddStringToObject(text, "compress", "raw");
    cJSON_AddStringToObject(text, "format", "plain");
    cJSON_AddStringToObject(text, "text", tts_text_base64);
    cJSON_AddStringToObject(text, "encoding", "utf8");
    cJSON_AddNumberToObject(text, "status", 3);

    // 将JSON对象转换为字符串
    char *json_string = cJSON_PrintUnformatted(root);
    realize_unit_mem_free(tts_text_base64);

    // 释放JSON对象
    cJSON_Delete(root);

    return json_string;
}

static int _parse_request_json(char *data)
{
    cJSON *root = cJSON_Parse(data);
    cJSON *payload = NULL;
    cJSON *nlp = NULL;
    cJSON *status = NULL;
    cJSON *text = NULL;

    static int parse_flag = 0;
    if (parse_flag) {
        goto exit;
    }

    if (NULL == root
        || NULL == (payload = cJSON_GetObjectItem(root, "payload"))
        || NULL == (nlp = cJSON_GetObjectItem(payload, "nlp"))
        || NULL == (status = cJSON_GetObjectItem(nlp, "status"))
        || NULL == (text = cJSON_GetObjectItem(nlp, "text"))) {
        ESP_LOGE(TAG, "parse json fail.");
        goto exit;
    }

    char *dialogue = _base64_decode((unsigned char *)text->valuestring, strlen(text->valuestring));
    if (dialogue == NULL) {
        ESP_LOGE(TAG, "base64 decode fail.");
        goto exit;
    }

    if (status->valueint == 0) {
        memset(_websocket_request_data, 0, 1024);
    }

    strcat(_websocket_request_data, dialogue);
    realize_unit_mem_free(dialogue);

    if (status->valueint == 2) {
        parse_flag = 1;

        char *tts_url = _build_request_tts_url(_websocket_request_data);
        module_websocket_msg_t msg = {
            .type = MODULE_WEBSOCKET_SEND_DATA,
            .data = tts_url,
            .data_len = strlen(tts_url)
        };
        _websocket_send(&msg);
    }

exit:
    cJSON_Delete(root);
    return 0;
}

// 构建websocket url连接
static char *_build_websocket_url(void)
{
    // 获取当前时间戳，RFC1123格式(Wed, 10 Jul 2019 07:35:43 GMT)
    char rfc1123_date[32] = { 0 };
    char *encode_rfc1123_data = NULL;

    _get_RFC1123_date_string(rfc1123_date);
    ESP_LOGD(TAG, "rfc1123_date: %s", rfc1123_date);

    encode_rfc1123_data = utf8_url_encode(rfc1123_date);
    ESP_LOGD(TAG, "encode_rfc1123_data: %s", encode_rfc1123_data);

    char *api_key = "8d61be8fe221fb3b7c241cd7e2b85d02";
    char *api_secret = "ZWM1ZjNiMmEwMTNmNTA3YzA0OGIyYjE5";

    // 构建headers字符串
    char headers[100];
    sprintf(headers, "host: %s\ndate: %s\nGET %s HTTP/1.1", HOST_NAME, rfc1123_date, WS_HOST_NAME);
    ESP_LOGD(TAG, "headers = %s,%d", headers, strlen(headers));

    // 创建HMAC-SHA256签名
    unsigned char signature[32];
    _create_hmac_sha256_signature(api_secret, strlen(api_secret), headers, strlen(headers), signature);
    char *signature_base64 = _base64_encode((unsigned char *)signature, sizeof(signature));

    // 构建authorization_origin字符串
    char *authorization_origin = (char *)realize_unit_mem_malloc(192);
    sprintf(authorization_origin, "api_key=\"%s\", algorithm=\"hmac-sha256\", headers=\"host date request-line\", signature=\"%s\"", api_key, signature_base64);
    ESP_LOGD(TAG, "authorization_origin = %s,%d", authorization_origin, strlen(authorization_origin));
    realize_unit_mem_free(signature_base64);

    // 对authorization_origin进行Base64编码
    char *authorization_origin_base64 = _base64_encode((unsigned char *)authorization_origin, strlen(authorization_origin));
    realize_unit_mem_free(authorization_origin);
    ESP_LOGD(TAG, "authorization_origin_base64 = %s", authorization_origin_base64);

    char *authorization_origin_base64_encoded = utf8_url_encode(authorization_origin_base64);
    realize_unit_mem_free(authorization_origin_base64);

    char *url = realize_unit_mem_malloc(512);
    if (url == NULL) {
        ESP_LOGE(TAG, "malloc url fail.");
        goto exit;
    }
    sprintf(url, "ws://%s%s?host=%s&date=%s&authorization=%s", HOST_NAME, WS_HOST_NAME, HOST_NAME, encode_rfc1123_data, authorization_origin_base64_encoded);

exit:
    realize_unit_mem_free(authorization_origin_base64_encoded);
    realize_unit_mem_free(encode_rfc1123_data);
    return url;
}

static void _websocket_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_websocket_event_data_t *data = (esp_websocket_event_data_t *)event_data;
    switch (event_id) {
        case WEBSOCKET_EVENT_CONNECTED:
            ESP_LOGI(TAG, "WEBSOCKET_EVENT_CONNECTED");

            char *dialogue = _build_request_dialogue("今天天气怎么样");
            module_websocket_msg_t msg = {
                .type = MODULE_WEBSOCKET_SEND_DATA,
                .data = dialogue,
                .data_len = strlen(dialogue)
            };
            _websocket_send(&msg);
            break;

        case WEBSOCKET_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "WEBSOCKET_EVENT_DISCONNECTED");
            break;

        case WEBSOCKET_EVENT_DATA:
            ESP_LOGI(TAG, "WEBSOCKET_EVENT_DATA");
            ESP_LOGI(TAG, "Received opcode=%d", data->op_code);
            if (data->op_code == 0x08 && data->data_len == 2) {
                ESP_LOGW(TAG, "Received closed message with code=%d", 256 * data->data_ptr[0] + data->data_ptr[1]);
            } else {
                ESP_LOGW(TAG, "Received=%.*s", data->data_len, (char *)data->data_ptr);
                _parse_request_json((char *)data->data_ptr);
            }
            ESP_LOGW(TAG, "Total payload length=%d, data_len=%d, current payload offset=%d\r\n", data->payload_len, data->data_len, data->payload_offset);
            break;

        case WEBSOCKET_EVENT_ERROR:
            ESP_LOGI(TAG, "WEBSOCKET_EVENT_ERROR");
            break;
    }
}

static void _websocket_task(void *pvParameter)
{
    _xQueue = xQueueCreate(QUEUE_LENGTH, sizeof(module_websocket_msg_t));
    if (_xQueue == NULL) {
        ESP_LOGE(TAG, "Failed to create queue");
        goto exit;
    }

    _websocket_request_data = (char *)realize_unit_mem_malloc(512);
    if (_websocket_request_data == NULL) {
        ESP_LOGE(TAG, "malloc websocket request fail.");
        goto exit;
    }

    char *url = _build_websocket_url();
    esp_websocket_client_config_t websocket_cfg = {
        .uri = url
    };

    ESP_LOGI(TAG, "Connecting to %s...", websocket_cfg.uri);

    _websocket_client = esp_websocket_client_init(&websocket_cfg);
    esp_websocket_register_events(_websocket_client, WEBSOCKET_EVENT_ANY, _websocket_event_handler, (void *)_websocket_client);
    esp_websocket_client_start(_websocket_client);

    module_websocket_msg_t msg;
    while (1) {
        memset(&msg, 0, sizeof(module_websocket_msg_t));
        if (xQueueReceive(_xQueue, &msg, portMAX_DELAY) == pdTRUE) {
            if (esp_websocket_client_is_connected(_websocket_client)) {
                ESP_LOGW(TAG, "websocket recv queue type: %d", msg.type);

                if (msg.type == MODULE_WEBSOCKET_SEND_DATA) {
                    ESP_LOGI(TAG, "websocket recv queue data: %s", msg.data);

                    esp_websocket_client_send_text(_websocket_client, msg.data, msg.data_len, portMAX_DELAY);
                    free(msg.data);
                } else if (msg.type == MODULE_WEBSOCKET_DISCONNECT) {
                    esp_websocket_client_close(_websocket_client, portMAX_DELAY);
                } else if (msg.type == MODULE_WEBSOCKET_CONNECT) {
                    esp_websocket_client_start(_websocket_client);
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }

exit:
    vTaskDelete(NULL);
}

static int _websocket_connect(void)
{
    esp_log_level_set(TAG, ESP_LOG_DEBUG);

    xTaskCreatePinnedToCore(_websocket_task, TAG, MODULE_WEBSOCKET_THREAD_STACK, NULL, MODULE_WEBSOCKET_THREAD_PRIORITY, NULL, 0);
    return 0;
}

static int _websocket_disconnect(void)
{
    esp_websocket_client_close(_websocket_client, portMAX_DELAY);
    ESP_LOGI(TAG, "Websocket Stopped");
    esp_websocket_client_destroy(_websocket_client);
    return 0;
}

static int _websocket_send(module_websocket_msg_t *msg)
{
    return xQueueSend(_xQueue, msg, portMAX_DELAY);
}

static module_websocket_t _websocket = {
    .connect = _websocket_connect,
    .disconnect = _websocket_disconnect,
    .send = _websocket_send
};

module_websocket_t *module_websocket_handle(void)
{
    return &_websocket;
}
