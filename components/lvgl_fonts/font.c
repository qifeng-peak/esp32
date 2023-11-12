/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 10:43:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-11 19:47:18
 * @FilePath: \esp32\components\lvgl_fonts\font.c
 * @Description: Lvgl Font
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */


#include <stdio.h>
#include "esp_log.h"

#include "spiffs.h"
#include "font.h"

LV_FONT_DECLARE(lv_font_main);
LV_FONT_DECLARE(lv_font_time);

static const char *TAG = "font";

static int _font_init(void)
{
    ESP_LOGW(TAG, "font init..");
    return 0;
}

static int _font_deinit(void)
{
    return 0;
}

static void *_font_get(module_font_type_t type)
{
    const lv_font_t *font = NULL;

    switch (type) {
        case MAIN_FONT:
            font = &lv_font_main;
            break;

        case TIME_FONT:
            font = &lv_font_time;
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
