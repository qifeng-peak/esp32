/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 10:43:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-18 10:47:44
 * @FilePath: \esp32\components\lvgl_fonts\font.c
 * @Description: Lvgl Font
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_log.h"

#include "font.h"
#include "spiffs.h"

static const char *TAG = "module font";
static lv_font_t *_font_main = NULL;
static lv_font_t *_font_time = NULL;

static int _font_init(void)
{
    ESP_LOGW(TAG, "font init..");

#if LV_USER_OWNER_FONTS
    _font_main = lv_font_load("F:/font_main.bin");
    if (_font_main == NULL) {
        ESP_LOGE(TAG, "load font_main fail.");
    } else {
        ESP_LOGW(TAG, "load font_main succ.");
    }

    _font_time = lv_font_load("F:/font_time.bin");
    if (_font_time == NULL) {
        ESP_LOGE(TAG, "load font_time fail.");
    } else {
        ESP_LOGW(TAG, "load font_time succ.");
    }
#else
    LV_FONT_DECLARE(lv_font_main);
    LV_FONT_DECLARE(lv_font_time);
    _font_main = (lv_font_t *)&lv_font_main;
    _font_time = (lv_font_t *)&lv_font_time;
#endif
    return 0;
}

static int _font_deinit(void)
{
    if (_font_main != NULL) {
        lv_font_free(_font_main);
        ESP_LOGI(TAG, "free font_main succ.");
    }

    if (_font_time != NULL) {
        lv_font_free(_font_time);
        ESP_LOGI(TAG, "free font_time succ.");
    }
    return 0;
}

static void *_font_get(module_font_type_t type)
{
    lv_font_t *font = NULL;

    switch (type) {
        case MAIN_FONT:
            font = _font_main;
            break;

        case TIME_FONT:
            font = _font_time;
            break;

        default:
            break;
    }

    return (void *)font;
}

static module_font_t _font = {
    .init = _font_init,
    .deinit = _font_deinit,
    .get = _font_get
};

module_font_t *module_font_handle(void)
{
    return &_font;
}
