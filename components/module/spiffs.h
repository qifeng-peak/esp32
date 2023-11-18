/**
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2023-11-09 17:07:02
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2023-11-10 09:48:37
 * @Description:
 */
/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 17:07:02
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:17:12
 * @FilePath: \esp32\components\module\spiffs.h
 * @Description: spiffs module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_SPIFFS_H__
#define __MODULE_SPIFFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#define SPIFFS_PATH "/spiffs_image"

typedef int (*spiffs_init_t)(void);
typedef int (*spiffs_deinit_t)(void);
typedef void(*spiffs_test_t)(void);

typedef struct {
    spiffs_init_t init;
    spiffs_deinit_t deinit;
    spiffs_test_t test;
} module_spiffs_t;

module_spiffs_t *module_spiffs_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_SPIFFS_H__ */
