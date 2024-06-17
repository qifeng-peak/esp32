/*** 
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 11:04:59
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 11:10:35
 * @FilePath: \esp32\components\module\audio\audio_wapper.h
 * @Description: audio wapper
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef __MODUL_AUDIO_WAPPER_H__
#define __MODUL_AUDIO_WAPPER_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "driver/i2s.h"

typedef enum {
    UNKONW,
    LOCAL_WAV,
    LOCAL_MP3,
    HTTP_MP3
} module_audio_type_t;

typedef struct {
    module_audio_type_t type;
    const char *path;
    void *fp;
    void *content;
} module_audio_config_t;

typedef int (*audio_wapper_init_t)(module_audio_config_t *config);
typedef int (*audio_wapper_deinit_t)(module_audio_config_t *config);
typedef int (*audio_wapper_read_t)(module_audio_config_t *config);
typedef int (*audio_wapper_parse_t)(module_audio_config_t *config);
typedef int (*audio_wapper_write_t)(module_audio_config_t *config, int length);

typedef struct {
    audio_wapper_init_t init;
    audio_wapper_deinit_t deinit;
    audio_wapper_read_t read;
    audio_wapper_parse_t parse;
    audio_wapper_write_t write;
} module_audio_wapper_t;

int audio_wapper_i2s_init(uint32_t sample_rate, i2s_bits_per_sample_t bits_per_sample);
int audio_wapper_i2s_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODUL_AUDIO_WAPPER_H__ */
