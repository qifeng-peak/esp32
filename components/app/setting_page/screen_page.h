/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-12-13 10:55:14
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:08:40
 * @FilePath: \esp32\components\app\setting_page\screen_page.h
 * @Description: 屏幕设置
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __SCREEN_PAGE_H__
#define __SCREEN_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    SCREEN_UPDATA_BACK
} screen_page_type_t;

module_page_t *screen_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __SCREEN_PAGE_H__ */
