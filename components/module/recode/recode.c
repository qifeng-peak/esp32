/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-11 13:37:50
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-13 16:40:45
 * @FilePath: \esp32\components\module\recode\recode.c
 * @Description: 录音
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <string.h>
#include <stdio.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_log.h"
#include "driver/i2s.h"
#include "../mem/mem.h"
#include "format_wav.h"
#include "recode.h"

#define NUM_CHANNELS        (1) // For mono recording only!
#define I2S_SAMPLE_SIZE     (CONFIG_MIC_BIT_SAMPLE * 1024)
#define BYTE_RATE           (CONFIG_MIC_SAMPLE_RATE * (CONFIG_MIC_BIT_SAMPLE / 8)) * NUM_CHANNELS

static const char *TAG = "module recode";

static int _recode_init(void)
{
    ESP_LOGW(TAG, "recode init");

    // Set the I2S configuration for the microphone (INMP441)
    i2s_config_t i2sIn_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_RX,
        .sample_rate = CONFIG_MIC_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S | I2S_COMM_FORMAT_STAND_MSB,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 1024,
        .use_apll = 0
    };

    i2s_pin_config_t pinIn_config = {
        .mck_io_num = I2S_PIN_NO_CHANGE,
        .bck_io_num = CONFIG_MIC_I2S_BCK_GPIO,
        .ws_io_num = CONFIG_MIC_I2S_WS_GPIO,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = CONFIG_MIC_I2S_DATA_GPIO
    };

    // Install I2S driver for the microphone
    ESP_ERROR_CHECK(i2s_driver_install(CONFIG_MIC_I2S_CH, &i2sIn_config, 0, NULL));
    ESP_ERROR_CHECK(i2s_set_pin(CONFIG_MIC_I2S_CH, &pinIn_config));
    ESP_ERROR_CHECK(i2s_set_clk(CONFIG_MIC_I2S_CH, CONFIG_MIC_SAMPLE_RATE, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_MONO));

    return 0;
}

static int _recode_deinit(void)
{
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_MIC_I2S_CH));
    ESP_LOGW(TAG, "recode deinit");
    return 0;
}

static int _recode_start(module_recode_config_t *config)
{
    ESP_LOGI(TAG, "recode start");

    // Use POSIX and C standard library functions to work with files.
    FILE *fp = NULL;
    int ret = -1;
    int flash_wr_size = 0;
    size_t bytes_read = 0;
    uint32_t wav_size = BYTE_RATE * config->time;
    int32_t *i2s_readraw_buff = (int32_t *)realize_unit_mem_malloc(I2S_SAMPLE_SIZE);

    // First check if file exists before creating a new file.
    struct stat st;
    if (stat(config->path, &st) == 0) {
        // Delete it if it exists
        unlink(config->path);
    }

    // Create new WAV file
    fp = fopen(config->path, "a");
    if (fp == NULL) {
        ESP_LOGE(TAG, "Failed to open file for writing");
        goto exit;
    }

    const wav_header_t wav_header = WAV_HEADER_PCM_DEFAULT(wav_size, CONFIG_MIC_BIT_SAMPLE, CONFIG_MIC_SAMPLE_RATE, NUM_CHANNELS);

    // Write the header to the WAV file
    fwrite(&wav_header, 1, sizeof(wav_header_t), fp);

    ESP_LOGW(TAG, "wav_size : %d", wav_size);

    // Start recording
    while (flash_wr_size < wav_size) {
        i2s_read(CONFIG_MIC_I2S_CH, (char *)i2s_readraw_buff, I2S_SAMPLE_SIZE, &bytes_read, portMAX_DELAY);
        fwrite(i2s_readraw_buff, 1, bytes_read, fp);
        flash_wr_size += bytes_read;
    }

    ret = 0;
    fclose(fp);

exit:
    ESP_LOGI(TAG, "Recording done!");
    realize_unit_mem_free(i2s_readraw_buff);
    i2s_stop(CONFIG_MIC_I2S_CH);
    return ret;
}

static int _recode_stop(void)
{
    i2s_stop(CONFIG_MIC_I2S_CH);
    return 0;
}

static module_recode_t _recode = {
    .init = _recode_init,
    .deinit = _recode_deinit,
    .start = _recode_start,
    .stop = _recode_stop
};

module_recode_t *module_recode_handle(void)
{
    return &_recode;
}
