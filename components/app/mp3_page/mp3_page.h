/*** 
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-14 15:12:47
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-14 15:13:28
 * @FilePath: \esp32\components\app\mp3_page\mp3_page.h
 * @Description: mp3 page
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef __MP3_PAGE_H__
#define __MP3_PAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app/page.h"

typedef enum {
    MP3_UPDATA_BACK,
    MP3_UPDATA_CLICK
} mp3_page_type_t;

module_page_t *mp3_page_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MP3_PAGE_H__ */
