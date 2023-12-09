/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 10:29:49
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-08 10:29:59
 * @FilePath: \esp32\components\module\mem.h
 * @Description: mem module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_MEM_H__
#define __MODULE_MEM_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*mem_malloc_t)(size_t size);
typedef void *(*mem_calloc_t)(size_t nmemb, size_t size);
typedef void (*mem_free_t)(void *p);

typedef struct {
    mem_malloc_t malloc;
    mem_calloc_t calloc;
    mem_free_t free;
} module_mem_t;

void *realize_unit_mem_malloc(size_t size);
void *realize_unit_mem_calloc(size_t nmemb, size_t size);
void realize_unit_mem_free(void *p);

module_mem_t *module_mem_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_MEM_H__ */