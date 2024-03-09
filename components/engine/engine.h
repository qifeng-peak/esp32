/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-12-23 10:39:43
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-03 17:19:14
 * @FilePath: \esp32\components\engine\engine.h
 * @Description:
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __ENGINE_H__
#define __ENGINE_H__

#ifndef CONFIG_MEM_HEAP_AREA_SIZE
#define CONFIG_MEM_HEAP_AREA_SIZE (2 * 1024 * 1024)
#endif /* !CONFIG_MEM_HEAP_AREA_SIZE */

#define ENGINE_THREAD_STACK (1024 * 10)
#define ENGINE_THREAD_PRIORITY (configMAX_PRIORITIES - 9)

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char *eval;
} engine_msg_t;

typedef void (*engine_init_t)(void);
typedef void (*engine_deinit_t)(void);
typedef void (*engine_send_t)(engine_msg_t *msg);

typedef struct {
    engine_init_t init;
    engine_deinit_t deinit;
    engine_send_t send;
} engine_t;

engine_t *engine_get_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __ENGINE_H__ */
