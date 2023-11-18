/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-11 11:09:06
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-11 13:06:53
 * @FilePath: \esp32\components\lvgl_fonts\font.h
 * @Description: LVGL font
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __LVGL_FONTS_H__
#define __LVGL_FONTS_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#define LV_USER_OWNER_FONTS 0

typedef enum {
    MAIN_FONT,
    TIME_FONT
} module_font_type_t;

typedef int (*font_init_t)(void);
typedef int (*font_deinit_t)(void);
typedef void *(*font_get_t)(module_font_type_t type);

typedef struct {
    font_init_t init;
    font_deinit_t deinit;
    font_get_t get;
} module_font_t;

module_font_t *module_font_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __LVGL_FONTS_H__ */
