/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 23:04:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:10:31
 * @FilePath: \esp32\components\app\weather_page\weather_page.h
 * @Description: 天气页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __WEATHER_PAGE_H__
#define __WEATHER_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"

typedef enum {
    WEATHER_UPDATA_BACK,
    WEATHER_UPDATA_TEMP
} weather_page_type_t;

typedef struct {
    unsigned long symbol;
    const char *week;
    const char *day;
    int temp;
} weather_updata_t;

module_page_t *weather_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __WEATHER_PAGE_H__ */
