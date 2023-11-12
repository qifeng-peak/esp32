/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-07 21:13:11
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-08 10:20:49
 * @FilePath: \esp32\components\module\wifi.h
 * @Description: wifi module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_WIFI_H__
#define __MODULE_WIFI_H__

#include "esp_event.h"
#include "esp_wifi.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t(*wifi_init_t)(void);
typedef uint8_t(*wifi_connect_t)(wifi_config_t *config);
typedef void(*wifi_listen_t)(esp_event_base_t event_base,
                                int32_t event_id,
                                esp_event_handler_t event_handler,
                                void *event_handler_arg,
                                esp_event_handler_instance_t *context);
typedef struct {
    wifi_init_t init;
    wifi_connect_t connect;
    wifi_listen_t on;
} module_wifi_t;

module_wifi_t *module_wifi_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_WIFI_H__ */