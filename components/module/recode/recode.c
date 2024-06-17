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

static int _recode_init(uint32_t sample_rate, i2s_bits_per_sample_t bits_per_sample)
{
    ESP_LOGW(TAG, "recode init");

    // Set the I2S configuration for the microphone (INMP441)
    i2s_config_t i2sIn_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_RX,
        .sample_rate = sample_rate,
        .bits_per_sample = bits_per_sample,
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
    ESP_ERROR_CHECK(i2s_set_clk(CONFIG_MIC_I2S_CH, sample_rate, bits_per_sample, I2S_CHANNEL_MONO));
    ESP_ERROR_CHECK(i2s_zero_dma_buffer(CONFIG_MIC_I2S_CH));

    return 0;
}

// digital to analog：麦克风输入为digital code(binary)， 需要将编码转换成相应的电压值才能播放
static void _recode_i2s_adc_data_scale(uint8_t *output, uint8_t *input, uint32_t len)
{
    uint32_t j = 0;
    uint32_t dac_value = 0;
    // 一个采样点是2byte，每2个byte
    for (int i = 0; i < len; i += 2) {
        dac_value = ((((uint16_t)(input[i + 1] & 0xf) << 8) | ((input[i + 0]))));
        output[j++] = 0;
        output[j++] = dac_value * 256 / 4096;
    }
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
    uint8_t *i2s_write_buff = NULL;
    char *i2s_read_buff = NULL;

    i2s_read_buff = (char *)realize_unit_mem_malloc(I2S_SAMPLE_SIZE);
    if (i2s_read_buff == NULL) {
        ESP_LOGE(TAG, "Failed to malloc read buff.");
        goto exit;
    }

    i2s_write_buff = (uint8_t *)realize_unit_mem_malloc(I2S_SAMPLE_SIZE);
    if (i2s_write_buff == NULL) {
        ESP_LOGE(TAG, "Failed to malloc write buff.");
        goto exit;
    }

    // Create new WAV file
    fp = fopen(config->path, "w");
    if (fp == NULL) {
        ESP_LOGE(TAG, "Failed to open file for writing");
        goto exit;
    }

    const wav_header_t wav_header = WAV_HEADER_PCM_DEFAULT(wav_size, CONFIG_MIC_BIT_SAMPLE, CONFIG_MIC_SAMPLE_RATE, NUM_CHANNELS);

    // Write the header to the WAV file
    fwrite(&wav_header, 1, sizeof(wav_header_t), fp);
    ESP_LOGW(TAG, "wav_size : %d", wav_size);

    _recode_init(config->rate, config->bits);
    vTaskDelay(pdMS_TO_TICKS(100));

    // Start recording
    while (flash_wr_size < wav_size) {
        i2s_read(CONFIG_MIC_I2S_CH, (void *)i2s_read_buff, I2S_SAMPLE_SIZE, &bytes_read, portMAX_DELAY);
        _recode_i2s_adc_data_scale(i2s_write_buff, (uint8_t *)i2s_read_buff, I2S_SAMPLE_SIZE);
        fwrite(i2s_read_buff, 1, bytes_read, fp);
        flash_wr_size += bytes_read;
    }

    ret = 0;

    i2s_zero_dma_buffer(CONFIG_MIC_I2S_CH);
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_MIC_I2S_CH));

exit:
    ESP_LOGI(TAG, "Recording done!");

    if (NULL != fp)             fclose(fp);
    if (NULL != i2s_read_buff)  realize_unit_mem_free(i2s_read_buff);
    if (NULL != i2s_write_buff) realize_unit_mem_free(i2s_write_buff);

    return ret;
}

static int _recode_stop(void)
{
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_MIC_I2S_CH));
    ESP_LOGW(TAG, "recode deinit");
    return 0;
}

static module_recode_t _recode = {
    .start = _recode_start,
    .stop = _recode_stop
};

module_recode_t *module_recode_handle(void)
{
    return &_recode;
}
