/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-23 18:23:15
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-24 09:35:28
 * @FilePath: \esp32\components\app\app.h
 * @Description: app
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __APP_H__
#define __APP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef int (*app_init_t)(void);
typedef int (*app_deinit_t)(void);

typedef struct {
    app_init_t init;
    app_deinit_t deinit;

    module_page_t home;
    module_page_t time;
    module_page_t weather;
    module_page_t wifi;
    module_page_t mp3;
    module_page_t setting;
} module_app_t;

module_app_t *module_app_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __APP_H__ */
