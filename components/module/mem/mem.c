/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 10:29:41
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-21 13:44:36
 * @FilePath: \esp32\components\module\mem\mem.c
 * @Description: mem module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_heap_caps.h"
#include "mem.h"

static void *_mem_malloc(size_t size)
{
    return heap_caps_malloc(size, MALLOC_CAP_SPIRAM);
}

static void *_mem_calloc(size_t nmemb, size_t size)
{
    return heap_caps_calloc(nmemb, size, MALLOC_CAP_SPIRAM);
}

static void _mem_free(void *p)
{
    if (p != NULL) {
        heap_caps_free(p);
    }
}

static module_mem_t _mem = {
    .malloc = _mem_malloc,
    .calloc = _mem_calloc,
    .free = _mem_free
};

void *realize_unit_mem_calloc(size_t nmemb, size_t size)
{
    return _mem_calloc(nmemb, size);
}

void *realize_unit_mem_malloc(size_t size)
{
    return _mem_malloc(size);
}

void realize_unit_mem_free(void *p)
{
    _mem_free(p);
}

module_mem_t *module_mem_handle(void)
{
    return &_mem;
}