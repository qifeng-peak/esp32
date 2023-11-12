/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:20:56
 * @FilePath: \esp32\components\app\app.h
 * @Description: app-lvgl 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __LVGL_APP_H__
#define __LVGL_APP_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

typedef enum {
    APP_UPDATA_TIME,
    APP_UPDATA_CITY,
    APP_UPDATA_TEMP,
    APP_UPDATA_LOW_TEMP,
    APP_UPDATA_HUM,
    APP_UPDATA_WEEK,
    APP_UPDATA_DAY,
    APP_UPDATA_AIR_QUALITY
} app_updata_type_t;

typedef int (*app_init_t)(void);
typedef int (*app_deinit_t)(void);
typedef void (*app_updata_t)(app_updata_type_t type, const char *content);

typedef struct {
    app_init_t init;
    app_deinit_t deinit;
    app_updata_t updata;
} module_app_t;

module_app_t *module_app_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __LVGL_APP_H__ */
