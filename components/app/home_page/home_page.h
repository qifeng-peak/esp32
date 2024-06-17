/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 09:46:57
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-24 10:26:34
 * @FilePath: \esp32\components\app\home_page\home_page.h
 * @Description: 首页
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __HOME_PAGE_H__
#define __HOME_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    HOME_UPDATA_WEATHER,
    HOME_UPDATA_WIFI,
    HOME_UPDATA_MP3,
    HOME_UPDATA_SETTING
} home_page_type_t;

module_page_t *home_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __HOME_PAGE_H__ */
