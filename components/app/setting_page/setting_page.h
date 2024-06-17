/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:20:56
 * @FilePath: \esp32\components\app\setting_page\setting_page.h
 * @Description: 设置页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __SETTING_PAGE_H__
#define __SETTING_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    SETTING_UPDATA_BACK,
    SETTING_UPDATA_SCREEN,
    SETTING_UPDATA_ABOUT,
    SETTING_UPDATA_MEM
} setting_page_type_t;

module_page_t *setting_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __SETTING_PAGE_H__ */
