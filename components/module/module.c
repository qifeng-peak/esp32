/*
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2023-11-08 15:34:21
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2023-11-08 16:18:42
 * @Description:
 */

#include <string.h>
#include "module.h"
#include "esp_log.h"

static const char* TAG = "module";
static module_t s_module_handle;

void module_init(void)
{
    ESP_LOGW(TAG, "module init...");
    memcpy(&s_module_handle.wifi, module_wifi_handle(), sizeof(module_wifi_t));
    memcpy(&s_module_handle.gui, module_gui_handle(), sizeof(module_gui_t));
    memcpy(&s_module_handle.http, module_http_handle(), sizeof(module_http_t));
    memcpy(&s_module_handle.spiffs, module_spiffs_handle(), sizeof(module_spiffs_t));
}

module_t* module_get_handle(void)
{
    return &s_module_handle;
}