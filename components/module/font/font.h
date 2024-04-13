/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 11:09:06
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-11 13:06:53
 * @FilePath: \esp32\components\module\font\font.h
 * @Description: LVGL font
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_FONTS_H__
#define __MODULE_FONTS_H__

#ifdef __cplusplus
extern "C" {
#endif

#if CONFIG_LV_USE_FREETYPE
#define FONT_THREAD_STACK (1024 * 5)
#define FONT_THREAD_PRIORITY (configMAX_PRIORITIES - 5)
#define FONT_FREETYPE_MAIN_PATH "/notosans.ttf"
#define FONT_FREETYPE_TIME_PATH "/digifaw.ttf"
#endif

typedef enum {
    FONT_MAIN,
    FONT_TIME,
    FONT_ICON
} module_font_type_t;

typedef int (*font_init_t)(module_font_type_t type);
typedef int (*font_deinit_t)(void);
typedef void *(*font_get_t)(module_font_type_t type);
typedef void(*font_decode_symbol_t)(char *symbol, unsigned long symbol_unicode);

typedef struct {
    font_init_t init;
    font_deinit_t deinit;
    font_get_t get;
    font_decode_symbol_t decode;
} module_font_t;

module_font_t *module_font_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_FONTS_H__ */
