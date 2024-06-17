/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 11:04:59
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 12:18:43
 * @FilePath: \esp32\components\module\audio\audio.c
 * @Description: player
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

#include "local_wav.h"
#include "local_mp3.h"
#include "http_mp3.h"
#include "audio_wapper.h"
#include "audio.h"

typedef struct {
    module_audio_type_t type;
    module_audio_wapper_t *(*handle)(void);
} module_audio_handle_t;

static const char *TAG = "module audio";

static void _audio_play_task(void *pvParameter)
{
    const char *url = (const char *)pvParameter;
    module_audio_type_t type = UNKONW;

    if (NULL != strstr(url, ".wav")) {
        type = LOCAL_WAV;
    } else if (NULL != strstr(url, "http")) {
        type = HTTP_MP3;
    } else if (NULL != strstr(url, ".mp3")) {
        type = LOCAL_MP3;
    }

    if (type == UNKONW) {
        goto exit;
    }

    module_audio_config_t config = {
        .type = type,
        .path = url,
        .fp = NULL,
        .content = NULL
    };

    module_audio_handle_t audio_wapper[] = {
        { LOCAL_WAV, module_audio_local_wav_handle },
        { LOCAL_MP3, module_audio_local_mp3_handle },
        { HTTP_MP3, module_audio_local_mp3_handle }
    };

    module_audio_wapper_t *audio = audio_wapper[config.type].handle();

    if (audio->init(&config)) {
        ESP_LOGE(TAG, "audio init fail.");
        goto clean;
    }

    int bytes_read = 0;
    while (1) {
        bytes_read = audio->read(&config);
        if (bytes_read == 0) {
            goto clean;
        }
        if (audio->init(&config)) {
            audio->parse(&config);
            ESP_LOGE(TAG, "audio parse fail.");
        }
        audio->write(&config, bytes_read);
        vTaskDelay(pdMS_TO_TICKS(15));
    }

clean:
    audio->deinit(&config);
exit:
    vTaskDelete(NULL);
}

static int _audio_play(const char *url)
{
    xTaskCreate(_audio_play_task, TAG, AUDIO_THREAD_STACK, (void *)url, AUDIO_THREAD_PRIORITY, NULL);
    return 0;
}

static module_audio_t _audio = {
    .play = _audio_play
};

module_audio_t *module_audio_handle(void)
{
    return &_audio;
}
