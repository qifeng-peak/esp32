/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-23 18:41:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-24 09:36:05
 * @FilePath: \esp32\components\app\page.h
 * @Description: page config
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __APP_PAGE_H__
#define __APP_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#include "esp_log.h"

typedef int (*page_init_t)(void);
typedef int (*page_deinit_t)(void);
typedef void (*page_updata_t)(int type, const char *content);

typedef struct {
    page_init_t init;
    page_deinit_t deinit;
    page_updata_t updata;
} module_page_t;

#ifdef __cplusplus
}
#endif

#endif /* __APP_PAGE_H__ */
