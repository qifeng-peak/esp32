/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 15:34:27
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:27:44
 * @FilePath: \esp32\components\module\module.h
 * @Description: module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */


#ifndef __MODULE_H__
#define __MODULE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "wifi.h"
#include "gui.h"
#include "http.h"
#include "spiffs.h"
#include "app.h"
#include "font.h"
#include "sntp.h"
#include "command_line.h"

typedef struct {
    module_wifi_t wifi;
    module_gui_t gui;
    module_http_t http;
    module_spiffs_t spiffs;
    module_app_t app;
    module_font_t font;
    module_sntp_t sntp;
    module_command_t command;
} module_t;

int module_init(void);
int module_deinit(void);
module_t *module_get_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_H__ */