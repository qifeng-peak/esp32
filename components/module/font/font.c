/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 10:43:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-03-04 17:46:11
 * @FilePath: \esp32\components\module\font\font.c
 * @Description: Lvgl Font
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <sys/stat.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#include "font.h"
#include "module/spiffs/spiffs.h"
#include "module/mem/mem.h"

static const char *TAG = "module font";

/*****************************************************************************
 * 将一个字符的Unicode(UCS-2和UCS-4)编码转换成UTF-8编码.
 *
 * 参数:
 *    unic     字符的Unicode编码值
 *    pOutput  指向输出的用于存储UTF8编码值的缓冲区的指针
 *    outsize  pOutput缓冲的大小
 *
 * 返回值:
 *    返回转换后的字符的UTF8编码所占的字节数, 如果出错则返回 0 .
 *
 * 注意:
 *     1. UTF8没有字节序问题, 但是Unicode有字节序要求;
 *        字节序分为大端(Big Endian)和小端(Little Endian)两种;
 *        在Intel处理器中采用小端法表示, 在此采用小端法表示. (低地址存低位)
 *     2. 请保证 pOutput 缓冲区有最少有 6 字节的空间大小!
 ****************************************************************************/
static int enc_unicode_to_utf8_one(unsigned long unic, char *pOutput, int outSize)
{
    if (unic <= 0x0000007F) {
        // * U-00000000 - U-0000007F:  0xxxxxxx
        *pOutput = (unic & 0x7F);
        return 1;
    } else if (unic >= 0x00000080 && unic <= 0x000007FF) {
        // * U-00000080 - U-000007FF:  110xxxxx 10xxxxxx
        *(pOutput + 1) = (unic & 0x3F) | 0x80;
        *pOutput = ((unic >> 6) & 0x1F) | 0xC0;
        return 2;
    } else if (unic >= 0x00000800 && unic <= 0x0000FFFF) {
        // * U-00000800 - U-0000FFFF:  1110xxxx 10xxxxxx 10xxxxxx
        *(pOutput + 2) = (unic & 0x3F) | 0x80;
        *(pOutput + 1) = ((unic >> 6) & 0x3F) | 0x80;
        *pOutput = ((unic >> 12) & 0x0F) | 0xE0;
        return 3;
    } else if (unic >= 0x00010000 && unic <= 0x001FFFFF) {
        // * U-00010000 - U-001FFFFF:  11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
        *(pOutput + 3) = (unic & 0x3F) | 0x80;
        *(pOutput + 2) = ((unic >> 6) & 0x3F) | 0x80;
        *(pOutput + 1) = ((unic >> 12) & 0x3F) | 0x80;
        *pOutput = ((unic >> 18) & 0x07) | 0xF0;
        return 4;
    } else if (unic >= 0x00200000 && unic <= 0x03FFFFFF) {
        // * U-00200000 - U-03FFFFFF:  111110xx 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx
        *(pOutput + 4) = (unic & 0x3F) | 0x80;
        *(pOutput + 3) = ((unic >> 6) & 0x3F) | 0x80;
        *(pOutput + 2) = ((unic >> 12) & 0x3F) | 0x80;
        *(pOutput + 1) = ((unic >> 18) & 0x3F) | 0x80;
        *pOutput = ((unic >> 24) & 0x03) | 0xF8;
        return 5;
    } else if (unic >= 0x04000000 && unic <= 0x7FFFFFFF) {
        // * U-04000000 - U-7FFFFFFF:  1111110x 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx 10xxxxxx
        *(pOutput + 5) = (unic & 0x3F) | 0x80;
        *(pOutput + 4) = ((unic >> 6) & 0x3F) | 0x80;
        *(pOutput + 3) = ((unic >> 12) & 0x3F) | 0x80;
        *(pOutput + 2) = ((unic >> 18) & 0x3F) | 0x80;
        *(pOutput + 1) = ((unic >> 24) & 0x3F) | 0x80;
        *pOutput = ((unic >> 30) & 0x01) | 0xFC;
        return 6;
    }

    return 0;
}

#if CONFIG_LV_USE_FREETYPE
static lv_ft_info_t *_font_main = NULL;
static lv_ft_info_t *_font_time = NULL;

static void _load_font_task(void *pvParameter)
{
    (void)pvParameter;
    struct stat st;
    FILE *fp = NULL;

    // mem也需要申请内存,申请文件大小的内存, mem_size也需要写
    _font_main = realize_unit_mem_malloc(sizeof(lv_ft_info_t));
    _font_time = realize_unit_mem_malloc(sizeof(lv_ft_info_t));
    if (_font_main == NULL || _font_time == NULL) {
        ESP_LOGE(TAG, "load freetype font malloc fail size(%d)", sizeof(lv_ft_info_t));
        goto exit;
    }

    // font main
    stat(SPIFFS_PATH FONT_FREETYPE_MAIN_PATH, &st);

    _font_main->name = SPIFFS_PATH FONT_FREETYPE_MAIN_PATH;
    _font_main->weight = 19;
    _font_main->style = FT_FONT_STYLE_NORMAL;
    _font_main->mem = realize_unit_mem_malloc(st.st_size + 1);
    _font_main->mem_size = st.st_size;

    fp = fopen(SPIFFS_PATH FONT_FREETYPE_MAIN_PATH, "r");
    fread(_font_main->mem, 1, st.st_size, fp);
    fclose(fp);

    if (!lv_ft_font_init(_font_main)) {
        ESP_LOGE(TAG, "freetype %s create failed.", _font_main->name);
        goto exit;
    }

    // font time
    stat(SPIFFS_PATH FONT_FREETYPE_TIME_PATH, &st);

    _font_time->name = SPIFFS_PATH FONT_FREETYPE_TIME_PATH;
    _font_time->weight = 50;
    _font_time->style = FT_FONT_STYLE_NORMAL;
    _font_time->mem = realize_unit_mem_malloc(st.st_size + 1);
    _font_time->mem_size = st.st_size;

    fp = fopen(SPIFFS_PATH FONT_FREETYPE_TIME_PATH, "r");
    fread(_font_time->mem, 1, st.st_size, fp);
    fclose(fp);

    if (!lv_ft_font_init(_font_time)) {
        ESP_LOGE(TAG, "freetype %s create failed.", _font_time->name);
        goto exit;
    }
    ESP_LOGW(TAG, "freetype load font succ %p,%p", _font_time->font, _font_time->font);

exit:
    vTaskDelete(NULL);
}

static int _freetype_font_init(module_font_type_t type)
{
    ESP_LOGW(TAG, "freetype font init..");
    xTaskCreate(_load_font_task, TAG, FONT_THREAD_STACK, NULL, FONT_THREAD_PRIORITY, NULL);

    return 0;
}

static int _freetype_font_deinit(void)
{
    if (_font_main != NULL) {
        realize_unit_mem_free(_font_main);
        ESP_LOGI(TAG, "freetype free font_main succ.");
    }

    if (_font_time != NULL) {
        realize_unit_mem_free(_font_time);
        ESP_LOGI(TAG, "freetype free font_time succ.");
    }

    return 0;
}

static void *_freetype_font_get(module_font_type_t type)
{
    lv_font_t *font = NULL;

    switch (type) {
        case FONT_MAIN:
            if (_font_main != NULL) {
                font = _font_main->font;
            }
            break;

        case FONT_TIME:
            if (_font_time != NULL) {
                font = _font_time->font;
            }
            break;

        default:
            break;
    }

    return (void *)font;
}
#else

static lv_font_t *_font_main = NULL;
static lv_font_t *_font_time = NULL;
static lv_font_t *_font_icon = NULL;

static int _font_init(module_font_type_t type)
{
    switch (type) {
        case FONT_MAIN:
            if (_font_main != NULL)
                break;

            ESP_LOGD(TAG, "font main init..");
            _font_main = lv_font_load("F:/font_main.bin");
            if (_font_main == NULL) {
                ESP_LOGE(TAG, "load font_main fail.");
            } else {
                ESP_LOGW(TAG, "load font_main succ.");
            }
            break;

        case FONT_TIME:
            if (_font_time != NULL)
                break;

            ESP_LOGD(TAG, "font time init..");
            _font_time = lv_font_load("F:/font_time.bin");
            if (_font_time == NULL) {
                ESP_LOGE(TAG, "load font_time fail.");
            } else {
                ESP_LOGW(TAG, "load font_time succ.");
            }
            break;

        case FONT_ICON:
            if (_font_icon != NULL)
                break;

            ESP_LOGD(TAG, "font icon init..");
            _font_icon = lv_font_load("F:/font_icon.bin");
            if (_font_icon == NULL) {
                ESP_LOGE(TAG, "load font_icon fail.");
            } else {
                ESP_LOGW(TAG, "load font_icon succ.");
            }
            break;

        default:
            break;
    }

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

    if (_font_icon != NULL) {
        lv_font_free(_font_icon);
        ESP_LOGI(TAG, "free font_icon succ.");
    }

    return 0;
}

static void *_font_get(module_font_type_t type)
{
    lv_font_t *font = NULL;

    switch (type) {
        case FONT_MAIN:
            font = _font_main;
            break;

        case FONT_TIME:
            font = _font_time;
            break;

        case FONT_ICON:
            font = _font_icon;
            break;

        default:
            break;
    }

    return (void *)font;
}
#endif

static void _font_decode_symbol(char *symbol, unsigned long symbol_unicode)
{
    enc_unicode_to_utf8_one(symbol_unicode, symbol, 6);
    symbol[3] = 0;
}

static module_font_t _font = {
#if CONFIG_LV_USE_FREETYPE
    .init = _freetype_font_init,
    .deinit = _freetype_font_deinit,
    .get = _freetype_font_get,
    .decode = _font_decode_symbol
#else
    .init = _font_init,
    .deinit = _font_deinit,
    .get = _font_get,
    .decode = _font_decode_symbol
#endif
};

module_font_t *module_font_handle(void)
{
    return &_font;
}
