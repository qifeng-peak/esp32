/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-12 20:59:10
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-13 11:48:29
 * @FilePath: \esp32\components\module\audio\audio.c
 * @Description: player
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/i2s.h"
#include "../mem/mem.h"
#include "../recode/format_wav.h"
#include "audio.h"

#define WAVE_HEADER_SIZE    44
#define NUM_CHANNELS        (1) // For mono recording only!
#define I2S_SAMPLE_SIZE     (CONFIG_MIC_BIT_SAMPLE * 1024)

static const char *TAG = "module audio";

static int _audio_init(void)
{
    ESP_LOGW(TAG, "audio init");

    // Set the I2S configuration for the microphone (MAX98357)
    i2s_config_t i2sOut_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_TX,
        .sample_rate = CONFIG_SPEAKER_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 1024,
        .use_apll = 0
    };

    i2s_pin_config_t pinOut_config = {
        .mck_io_num = I2S_PIN_NO_CHANGE,
        .bck_io_num = CONFIG_SPEAKER_I2S_BCK_GPIO,
        .ws_io_num = CONFIG_SPEAKER_I2S_WS_GPIO,
        .data_out_num = CONFIG_SPEAKER_I2S_DATA_GPIO,
        .data_in_num = I2S_PIN_NO_CHANGE
    };

    // Install I2S driver for the microphone
    ESP_ERROR_CHECK(i2s_driver_install(CONFIG_SPEAKER_I2S_CH, &i2sOut_config, 0, NULL));
    ESP_ERROR_CHECK(i2s_set_pin(CONFIG_SPEAKER_I2S_CH, &pinOut_config));
    ESP_ERROR_CHECK(i2s_set_clk(CONFIG_SPEAKER_I2S_CH, CONFIG_SPEAKER_SAMPLE_RATE, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_MONO));

    return 0;
}

static int _audio_deinit(void)
{
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_SPEAKER_I2S_CH));
    ESP_LOGW(TAG, "audio deinit");
    return 0;
}

static bool _audio_valid_wav_data(wav_header_t *wav)
{
    if (memcmp(wav->descriptor_chunk.chunk_id, "RIFF", 4) != 0) {
        ESP_LOGW(TAG, "Invlaid data - Not RIFF format");
        return false;
    }
    if (memcmp(wav->descriptor_chunk.chunk_format, "WAVE", 4) != 0) {
        ESP_LOGW(TAG, "Invlaid data - Not Wave file");
        return false;
    }
    if (memcmp(wav->fmt_chunk.subchunk_id, "fmt", 3) != 0) {
        ESP_LOGW(TAG, "Invlaid data - No format section found");
        return false;
    }
    if (memcmp(wav->data_chunk.subchunk_id, "data", 4) != 0) {
        ESP_LOGW(TAG, "Invlaid data - data section not found");
        return false;
    }
    if (wav->fmt_chunk.audio_format != 1) {
        ESP_LOGW(TAG, "Invlaid data - format Id must be 1");
        return false;
    }
    if (wav->fmt_chunk.subchunk_size != 16) {
        ESP_LOGW(TAG, "Invlaid data - format section size must be 16.");
        return false;
    }
    if ((wav->fmt_chunk.num_of_channels != 1) & (wav->fmt_chunk.num_of_channels != 2)) {
        ESP_LOGW(TAG, "Invlaid data - only mono or stereo permitted.");
        return false;
    }
    if (wav->fmt_chunk.sample_rate > 48000) {
        ESP_LOGW(TAG, "Invlaid data - Sample rate cannot be greater than 48000");
        return false;
    }
    if ((wav->fmt_chunk.bits_per_sample != 8) & (wav->fmt_chunk.bits_per_sample != 16)) {
        ESP_LOGW(TAG, "Invlaid data - Only 8 or 16 bits per sample permitted.");
        return false;
    }

    // All looks good, dump the data
    ESP_LOGI(TAG, "Total size : %d", wav->descriptor_chunk.chunk_size);
    ESP_LOGI(TAG, "Format section size : %d", wav->fmt_chunk.subchunk_size);
    ESP_LOGI(TAG, "Wave format : %d", wav->fmt_chunk.audio_format);
    ESP_LOGI(TAG, "Channels : %d", wav->fmt_chunk.num_of_channels);
    ESP_LOGI(TAG, "Sample Rate : %d", wav->fmt_chunk.sample_rate);
    ESP_LOGI(TAG, "Byte Rate : %d", wav->fmt_chunk.byte_rate);
    ESP_LOGI(TAG, "Block Align : %d", wav->fmt_chunk.block_align);
    ESP_LOGI(TAG, "Bits Per Sample : %d", wav->fmt_chunk.bits_per_sample);
    ESP_LOGI(TAG, "Data Size : %d", wav->data_chunk.subchunk_size);
    return true;
}

static void _audio_play_task(void *pvParameter)
{
    char *name = (char *)pvParameter;
    ESP_LOGW(TAG, "audio play name: %s", name);

    FILE *fp = NULL;
    wav_header_t wav_header;
    int16_t *i2s_readraw_buff = NULL;
    size_t bytes_read = 0;
    int read_cur_size = 0;

    i2s_readraw_buff = (int16_t *)realize_unit_mem_malloc(I2S_SAMPLE_SIZE);

    fp = fopen(name, "r");
    if (fp == NULL) {
        ESP_LOGE(TAG, "Failed to open file (%s) for read.", name);
        goto stop;
    }

    fread(&wav_header, 1, sizeof(wav_header_t), fp);

    // wav format
    if (_audio_valid_wav_data(&wav_header)) {
        ESP_LOGW(TAG, "this audio is wav format");

        while (1) {
            bytes_read = fread(i2s_readraw_buff, 1, I2S_SAMPLE_SIZE, fp);
            if (bytes_read == 0) {
                goto exit;
            }
            i2s_write(CONFIG_SPEAKER_I2S_CH, i2s_readraw_buff, bytes_read, &bytes_read, portMAX_DELAY);
            read_cur_size += bytes_read;
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }

exit:
    fclose(fp);

stop:
    ESP_LOGI(TAG, "paly done!");
    i2s_stop(CONFIG_SPEAKER_I2S_CH);
    realize_unit_mem_free(i2s_readraw_buff);
    vTaskDelete(NULL);
}

static int _audio_play(char *name)
{
    xTaskCreate(_audio_play_task, TAG, AUDIO_THREAD_STACK, (void *)name, AUDIO_THREAD_PRIORITY, NULL);
    return 0;
}

static module_audio_t _audio = {
    .init = _audio_init,
    .deinit = _audio_deinit,
    .play = _audio_play
};

module_audio_t *module_audio_handle(void)
{
    return &_audio;
}
