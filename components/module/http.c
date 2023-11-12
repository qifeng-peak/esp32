/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 10:29:41
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-12 17:05:55
 * @FilePath: \esp32\components\module\http.c
 * @Description: HTTP module
 * 
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved. 
 */
/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 10:29:41
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:12:50
 * @FilePath: \esp32\components\module\http.c
 * @Description: HTTP module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <string.h>
#include "esp_log.h"

#include "char_conversion.h"
#include "http.h"

static const char *TAG = "http client";

static const char *_module_http_post(esp_http_client_config_t *config)
{
    return NULL;
}

static const char *_module_http_get(esp_http_client_config_t *config)
{
    int8_t return_res = 1;
    char *buffer = NULL;
    int content_length = 0;

    esp_http_client_handle_t client = esp_http_client_init(config);

    if (client == NULL) {
        return NULL;
    }

    // GET Request
    esp_http_client_set_method(client, HTTP_METHOD_GET);
    esp_err_t err = esp_http_client_open(client, 0);
    if (return_res && err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open HTTP connection: %s", esp_err_to_name(err));
        return_res = 0;
    } else {
        content_length = esp_http_client_fetch_headers(client);
        if (content_length < 0) {
            ESP_LOGE(TAG, "HTTP client fetch headers failed");
            return_res = 0;
        } else {
            buffer = malloc(300);
            memset(buffer, 0, 300);
            if (buffer == NULL) {
                return_res = 0;
            } else {
                int data_read = esp_http_client_read_response(client, buffer, 300);
                if (data_read >= 0) {
                    ESP_LOGI(TAG, "HTTP GET Status = %d, content_length = %d, data_read = %d",
                             esp_http_client_get_status_code(client),
                             esp_http_client_get_content_length(client),
                             data_read);
                } else {
                    return_res = 0;
                    ESP_LOGE(TAG, "Failed to read response");
                }
            }
        }
    }
    esp_http_client_close(client);

    if (return_res == 0) {
        free(buffer);
        buffer = NULL;
    }

    return (const char *)buffer;
}

static module_http_t module_http = {
    .post = _module_http_post,
    .get = _module_http_get
};

module_http_t *module_http_handle(void)
{
    return &module_http;
}