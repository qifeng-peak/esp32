/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 10:29:49
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-08 10:29:59
 * @FilePath: \esp32\components\module\http.h
 * @Description: HTTP module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_HTTP_H__
#define __MODULE_HTTP_H__

#include "esp_http_client.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef const char *(*http_post_t)(esp_http_client_config_t *config);
typedef const char *(*http_get_t)(esp_http_client_config_t *config);

typedef struct {
    http_post_t post;
    http_get_t get;
} module_http_t;

module_http_t *module_http_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_HTTP_H__ */