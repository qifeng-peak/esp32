/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 10:29:25
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-24 10:29:30
 * @FilePath: \esp32\components\app\wifi_page\wifi_page.h
 * @Description: wifi页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __WIFI_PAGE_H__
#define __WIFI_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    WIFI_UPDATA_BACK,
    WIFI_UPDATA_KEYBORD_BACK,
    WIFI_UPDATA_CONNECT
} wifi_page_type_t;

module_page_t *wifi_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __WIFI_PAGE_H__ */
