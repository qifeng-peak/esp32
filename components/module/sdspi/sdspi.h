/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-11 10:08:35
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-11 11:09:40
 * @FilePath: \esp32\components\module\sdspi\sdspi.h
 * @Description: sd卡
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_SD_H__
#define __MODULE_SD_H__

#ifdef __cplusplus
extern "C" {
#endif

#define SDSPI_PATH "/sdcard"

typedef int (*sdspi_init_t)(void);
typedef int (*sdspi_deinit_t)(void);

typedef struct {
    sdspi_init_t init;
    sdspi_deinit_t deinit;
} module_sdspi_t;

module_sdspi_t *module_sdspi_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_SD_H__ */
