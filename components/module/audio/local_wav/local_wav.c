/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 11:04:59
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 12:13:26
 * @FilePath: \esp32\components\module\audio\local_wav\local_wav.c
 * @Description: 
 * 
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "esp_log.h"
#include "../mem/mem.h"
#include "format_wav.h"
#include "local_wav.h"

#define WAVE_HEADER_SIZE    44
#define NUM_CHANNELS        (1) // For mono recording only!
#define I2S_SAMPLE_SIZE     (CONFIG_MIC_BIT_SAMPLE * 1024)

static const char *TAG = "wav audio";

static bool _audio_valid_wav_data(wav_header_t *wav)
{
    if (memcmp(wav->descriptor_chunk.chunk_id, "RIFF", 4) != 0) {
        ESP_LOGE(TAG, "Invlaid data - Not RIFF format");
        return false;
    }
    if (memcmp(wav->descriptor_chunk.chunk_format, "WAVE", 4) != 0) {
        ESP_LOGE(TAG, "Invlaid data - Not Wave file");
        return false;
    }
    if (memcmp(wav->fmt_chunk.subchunk_id, "fmt", 3) != 0) {
        ESP_LOGE(TAG, "Invlaid data - No format section found");
        return false;
    }
    if (memcmp(wav->data_chunk.subchunk_id, "data", 4) != 0) {
        if (memcmp(wav->data_chunk.subchunk_id, "LIST", 4) != 0) {
            ESP_LOGE(TAG, "Invlaid data - data section not found: %s", wav->data_chunk.subchunk_id);
            return false;
        }
    }
    if (wav->fmt_chunk.audio_format != 1) {
        ESP_LOGE(TAG, "Invlaid data - format Id must be 1");
        return false;
    }
    if (wav->fmt_chunk.subchunk_size != 16) {
        ESP_LOGE(TAG, "Invlaid data - format section size must be 16.");
        return false;
    }
    if ((wav->fmt_chunk.num_of_channels != 1) & (wav->fmt_chunk.num_of_channels != 2)) {
        ESP_LOGE(TAG, "Invlaid data - only mono or stereo permitted.");
        return false;
    }
    if (wav->fmt_chunk.sample_rate > 48000) {
        ESP_LOGE(TAG, "Invlaid data - Sample rate cannot be greater than 48000");
        return false;
    }
    if ((wav->fmt_chunk.bits_per_sample != 8) & (wav->fmt_chunk.bits_per_sample != 16)) {
        ESP_LOGE(TAG, "Invlaid data - Only 8 or 16 bits per sample permitted.");
        return false;
    }

    // All looks good, dump the data
    ESP_LOGD(TAG, "Total size : %d", wav->descriptor_chunk.chunk_size);
    ESP_LOGD(TAG, "Format section size : %d", wav->fmt_chunk.subchunk_size);
    ESP_LOGD(TAG, "Wave format : %d", wav->fmt_chunk.audio_format);
    ESP_LOGD(TAG, "Channels : %d", wav->fmt_chunk.num_of_channels);
    ESP_LOGD(TAG, "Sample Rate : %d", wav->fmt_chunk.sample_rate);
    ESP_LOGD(TAG, "Byte Rate : %d", wav->fmt_chunk.byte_rate);
    ESP_LOGD(TAG, "Block Align : %d", wav->fmt_chunk.block_align);
    ESP_LOGD(TAG, "Bits Per Sample : %d", wav->fmt_chunk.bits_per_sample);
    ESP_LOGD(TAG, "Data Size : %d", wav->data_chunk.subchunk_size);
    return true;
}

static int _audio_wapper_init(module_audio_config_t *config)
{
    ESP_LOGW(TAG, "audio play name: %s", config->path);

    FILE *fp = NULL;
    wav_header_t wav_header;
    int ret = -1;
    uint32_t bits_cfg = 0;
    i2s_channel_t channel = I2S_CHANNEL_MONO;
    int sample_rate = 0;

    config->fp = NULL;
    config->content = NULL;
    fp = fopen(config->path, "rb");
    if (fp == NULL) {
        ESP_LOGE(TAG, "Failed to open file (%s) for read.", config->path);
        goto exit;
    }
    config->fp = (void *)fp;

    fread(&wav_header, 1, sizeof(wav_header_t), (FILE *)fp);
    if (!_audio_valid_wav_data(&wav_header)) {
        // 如果是LIST的格式，跳过其wav格式信息
        if (memcmp(wav_header.data_chunk.subchunk_id, "LIST", 4) == 0) {
            fseek(fp, wav_header.data_chunk.subchunk_size + 4, SEEK_CUR);
        }

        ESP_LOGE(TAG, "file (%s) is not wav.", config->path);
        goto exit;
    }

    config->content = (void *)realize_unit_mem_malloc(I2S_SAMPLE_SIZE);
    if (config->content == NULL) {
        ESP_LOGE(TAG, "malloc content fail.");
        goto exit;
    }

    // wav播放需要单声道
    // channel = (frame_info.nChans == 1) ? I2S_CHANNEL_MONO : I2S_CHANNEL_STEREO;

    audio_wapper_i2s_init(sample_rate, bits_cfg);
    i2s_set_clk(CONFIG_SPEAKER_I2S_CH, sample_rate, bits_cfg, channel);

    ret = 0;

exit:
    return ret;
}

static int _audio_wapper_read(module_audio_config_t *config)
{
    size_t bytes_read = 0;

    memset(config->content, 0, I2S_SAMPLE_SIZE);
    bytes_read = fread(config->content, 1, I2S_SAMPLE_SIZE, (FILE *)config->fp);

    return (int)bytes_read;
}

static int _audio_wapper_parse(module_audio_config_t *config)
{
    return 0;
}

static int _audio_wapper_write(module_audio_config_t *config, int length)
{
    size_t write_len = 0;
    i2s_write(CONFIG_SPEAKER_I2S_CH, (int16_t *)config->content, length, &write_len, portMAX_DELAY);
    return 0;
}

static int _audio_wapper_deinit(module_audio_config_t *config)
{
    if (NULL != config->fp) {
        fclose(config->fp);
        config->fp = NULL;
    }

    if (NULL != config->content) {
        realize_unit_mem_free(config->content);
        config->content = NULL;
    }

    audio_wapper_i2s_deinit();
    ESP_LOGW(TAG, "audio deinit");

    return 0;
}

static module_audio_wapper_t _local_wav = {
    .init = _audio_wapper_init,
    .read = _audio_wapper_read,
    .parse = _audio_wapper_parse,
    .write = _audio_wapper_write,
    .deinit = _audio_wapper_deinit
};

module_audio_wapper_t *module_audio_local_wav_handle(void)
{
    return &_local_wav;
}
