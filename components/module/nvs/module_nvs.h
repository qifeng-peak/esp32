/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-19 21:06:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-21 10:06:32
 * @FilePath: \esp32\components\module\nvs\module_nvs.h
 * @Description: module nvs
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_NVS_H__
#define __MODULE_NVS_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MODULE_NVS_INT,
    MODULE_NVS_STRING
} module_nvs_type_t;

typedef int (*nvs_init_t)(void);
typedef int (*nvs_deinit_t)(void);
typedef int (*nvs_set_t)(module_nvs_type_t type, const char *key, void *value);
typedef int (*nvs_get_t)(module_nvs_type_t type, const char *key, void *value);

typedef struct {
    nvs_init_t init;
    nvs_deinit_t deinit;
    nvs_set_t set;
    nvs_get_t get;
} module_nvs_t;

module_nvs_t *module_nvs_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_NVS_H__ */
