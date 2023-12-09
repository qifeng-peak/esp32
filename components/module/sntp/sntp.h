/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-12 10:06:04
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-12 11:27:38
 * @FilePath: \esp32\components\module\sntp.h
 * @Description: module sntp 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_SNTP_H__
#define __MODULE_SNTP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <time.h>
#include <sys/time.h>
#include "esp_sntp.h"

#define SNTP_THREAD_STACK (1024 * 5)
#define SNTP_THREAD_PRIORITY (configMAX_PRIORITIES - 8)

typedef struct {
    sntp_sync_time_cb_t callback;
} module_sntp_config_t;

typedef void (*sntp_init_t)(module_sntp_config_t *config);

typedef struct {
    sntp_init_t init;
} module_sntp_t;

module_sntp_t *module_sntp_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_SNTP_H__ */
