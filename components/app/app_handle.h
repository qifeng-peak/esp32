/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-12 14:35:01
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-12 16:45:04
 * @FilePath: \esp32\components\app\app_handle.h
 * @Description: APP
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __APP_HANDLE_H__
#define __APP_HANDLE_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_SSID "guli"
#define DEFAULT_PWD "123456789"

#define APP_THREAD_STACK (1024 * 5)
#define APP_THREAD_PRIORITY (tskIDLE_PRIORITY + 7)

void app_handle_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __APP_HANDLE_H__ */
