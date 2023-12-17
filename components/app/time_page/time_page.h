/*** 
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-27 20:14:11
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:26:14
 * @FilePath: \esp32\components\app\time_page\time_page.h
 * @Description: 首屏展示
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef __TIME_PAGE_H__
#define __TIME_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    TIME_UPDATA_DAY
} time_page_type_t;

module_page_t *time_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __TIME_PAGE_H__ */
