/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:20:56
 * @FilePath: \esp32\components\app\mem_page\mem_page.h
 * @Description: 内存页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MEM_PAGE_H__
#define __MEM_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    MEM_UPDATA_CHART,
    MEM_UPDATA_BACK
} mem_page_type_t;

module_page_t *mem_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MEM_PAGE_H__ */
