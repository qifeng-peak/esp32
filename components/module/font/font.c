/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 10:43:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-21 11:25:18
 * @FilePath: \esp32\components\module\font\font.c
 * @Description: Lvgl Font
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <sys/stat.h>
#include <stdbool.h>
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
#include "module/sdspi/sdspi.h"
#include "module/mem/mem.h"

typedef struct {
    lv_font_t *font;
    module_font_type_t type;
    const char path[32];
    void *mem;
    bool is_freetype;
} module_font_info_t;

static const char *TAG = "module font";

static module_font_info_t _font_info[] = {
#if CONFIG_LV_USE_FREETYPE
    { NULL, FONT_MAIN, SPIFFS_PATH"/font.ttf", NULL, true },
    { NULL, FONT_TIME, "F:/font_time.bin", NULL, false },
    { NULL, FONT_ICON, "F:/font_icon.bin", NULL, false }
#else
    { NULL, FONT_MAIN, "F:/font_main.bin", NULL, false },
    { NULL, FONT_TIME, "F:/font_time.bin", NULL, false },
    { NULL, FONT_ICON, "F:/font_icon.bin", NULL, false }
#endif
};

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

static int _font_init(void)
{
    ESP_LOGD(TAG, "font init..");

#if CONFIG_LV_USE_FREETYPE
    struct stat st;
    lv_ft_info_t ft_info;
    FILE *fp = NULL;
    char *ttf_info = NULL;

    for (int i = 0; i < sizeof(_font_info) / sizeof(_font_info[0]); i++) {
        // 是否是矢量字体
        if (!_font_info[i].is_freetype) {
            _font_info[i].font = lv_font_load(_font_info[i].path);
            if (_font_info[i].font == NULL) {
                ESP_LOGE(TAG, "load (%s) font fail.", _font_info[i].path);
            }
            continue;
        }

        fp = fopen(_font_info[i].path, "r");
        if (fp == NULL) {
            ESP_LOGE(TAG, "font file (%s) is absent", _font_info[i].path);
            goto exit;
        }

        stat(_font_info[i].path, &st);
        ttf_info = NULL;
        ttf_info = (char *)realize_unit_mem_malloc(st.st_size + 1);
        if (ttf_info == NULL) {
            ESP_LOGE(TAG, "malloc ttf (%s) mem is fail.", _font_info[i].path);
            goto exit;
        }
        fread(ttf_info, 1, st.st_size, fp);
        fclose(fp);

        ft_info.name = _font_info[i].path;
        ft_info.weight = 19;
        ft_info.style = FT_FONT_STYLE_NORMAL;
        ft_info.mem = ttf_info;
        ft_info.mem_size = st.st_size;

        // 保存pasram申请的空间大小
        _font_info[i].mem = ttf_info;

        if (!lv_ft_font_init(&ft_info)) {
            ESP_LOGE(TAG, "freetype %s init fail.", _font_info[i].path);
            goto exit;
        }

        _font_info[i].font = ft_info.font;
        ESP_LOGD(TAG, "load (%s) succ.", _font_info[i].path);
    }

exit:
    return 0;
#else
    for (int i = 0; i < sizeof(_font_info) / sizeof(_font_info[0]); i++) {
        _font_info[i].font = lv_font_load(_font_info[i].path);
        if (_font_info[i].font == NULL) {
            ESP_LOGE(TAG, "load (%s) font fail.", _font_info[i].path);
        }
    }

    return 0;
#endif
}

static int _font_deinit(void)
{
    for (int i = 0; i < sizeof(_font_info) / sizeof(_font_info[0]); i++) {
        if (_font_info[i].font == NULL) {
            continue;
        }

        if (_font_info[i].is_freetype) {
#if CONFIG_LV_USE_FREETYPE
            if (_font_info[i].mem != NULL) {
                realize_unit_mem_free(_font_info[i].mem);
                _font_info[i].mem = NULL;
            }
            lv_ft_font_destroy(_font_info[i].font);
#endif
        } else {
            lv_font_free(_font_info[i].font);
            }

        _font_info[i].font = NULL;
        ESP_LOGI(TAG, "free (%s) font succ.", _font_info[i].path);
        }

    return 0;
    }

static void *_font_get(module_font_type_t type)
{
    return (void *)_font_info[type].font;
}

static void _font_decode_symbol(char *symbol, unsigned long symbol_unicode)
{
    enc_unicode_to_utf8_one(symbol_unicode, symbol, 6);
    symbol[3] = 0;
}

static module_font_t _font = {
    .init = _font_init,
    .deinit = _font_deinit,
    .get = _font_get,
    .decode = _font_decode_symbol
};

module_font_t *module_font_handle(void)
{
    return &_font;
}
