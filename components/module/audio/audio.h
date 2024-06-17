/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-12 20:59:10
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-12 22:00:25
 * @FilePath: \esp32\components\module\audio\audio.h
 * @Description: player
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_AUDIO_H__
#define __MODULE_AUDIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "audio_wapper.h"

#define AUDIO_THREAD_STACK (1024 * 5)
#define AUDIO_THREAD_PRIORITY (configMAX_PRIORITIES - 5)

typedef int (*audio_init_t)(void);
typedef int (*audio_deinit_t)(void);
typedef int (*audio_play_t)(const char *url);

typedef struct {
    audio_init_t init;
    audio_deinit_t deinit;
    audio_play_t play;
} module_audio_t;

module_audio_t *module_audio_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_AUDIO_H__ */
