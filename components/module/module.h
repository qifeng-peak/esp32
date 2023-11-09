/**
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2023-11-08 15:34:27
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2023-11-09 18:25:01
 * @Description:
 */

#ifndef __MODULE_H__
#define __MODULE_H__

#include "wifi.h"
#include "gui.h"
#include "http.h"
#include "spiffs.h"

typedef struct {
    module_wifi_t wifi;
    module_gui_t gui;
    module_http_t http;
    module_spiffs_t spiffs;
} module_t;

void module_init(void);
module_t *module_get_handle(void);

#endif /* __MODULE_H__ */