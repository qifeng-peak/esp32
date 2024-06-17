/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 12:30:02
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 12:47:31
 * @FilePath: \esp32\components\module\audio\audio_wapper.c
 * @Description: 
 * 
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#define I2S_CONFIG_DEFAULT() { \
    .mode                   = I2S_MODE_MASTER | I2S_MODE_TX, \
    .sample_rate            = sample_rate, \
    .bits_per_sample        = bits_per_sample, \
    .channel_format         = I2S_CHANNEL_FMT_ONLY_LEFT, \
    .communication_format   = I2S_COMM_FORMAT_STAND_I2S, \
    .intr_alloc_flags       = ESP_INTR_FLAG_LEVEL1, \
    .dma_buf_count          = 8, \
    .dma_buf_len            = 1024, \
    .use_apll               = false, \
    .tx_desc_auto_clear     = true, \
    .fixed_mclk             = 0, \
    .mclk_multiple          = I2S_MCLK_MULTIPLE_DEFAULT, \
    .bits_per_chan          = bits_per_sample, \
}

#include "audio_wapper.h"

int audio_wapper_i2s_init(uint32_t sample_rate, i2s_bits_per_sample_t bits_per_sample)
{
    // Set the I2S configuration for the microphone (MAX98357)
    i2s_config_t i2sOut_config = I2S_CONFIG_DEFAULT();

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
    ESP_ERROR_CHECK(i2s_zero_dma_buffer(CONFIG_SPEAKER_I2S_CH));

    return 0;
}

int audio_wapper_i2s_deinit(void)
{
    /* This will prevent from sending dumy data to audio decoder */
    i2s_zero_dma_buffer(CONFIG_SPEAKER_I2S_CH);
    ESP_ERROR_CHECK(i2s_driver_uninstall(CONFIG_SPEAKER_I2S_CH));

    return 0;
}
