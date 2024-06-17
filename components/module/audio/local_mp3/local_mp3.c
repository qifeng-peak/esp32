/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-05-18 11:04:59
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-05-18 12:13:56
 * @FilePath: \esp32\components\module\audio\local_mp3\local_mp3.c
 * @Description:
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "../mem/mem.h"
#include "helix/pub/mp3dec.h"
#include "local_mp3.h"

typedef struct {
    char header[3];     /*!< Always "ID3" */
    char ver;           /*!< Version, equals to3 if ID3V2.3 */
    char revision;      /*!< Revision, should be 0 */
    char flag;          /*!< Flag byte, use Bit[7..5] only */
    char size[4];       /*!< TAG size */
} __attribute__((packed)) mp3_id3_header_t;

typedef struct {
    void *read_buffer;
    void *output_buffer;
    int bytes_left;
    MP3FrameInfo frame;
    HMP3Decoder decoder;
} local_mp3_content_t;

const char *TAG = "local mp3";

static int _audio_wapper_init(module_audio_config_t *config)
{
    FILE *fp = NULL;
    local_mp3_content_t *mp3_content = NULL;

    config->fp = NULL;
    config->content = NULL;

    fp = fopen(config->path, "rb");
    if (fp == NULL) {
        ESP_LOGE(TAG, "Failed to open file (%s) for read.", config->path);
        goto exit;
    }
    config->fp = (void *)fp;

    mp3_content->decoder = MP3InitDecoder();
    if (NULL == mp3_content->decoder) {
        ESP_LOGE(TAG, "Failed create MP3 decoder");
        goto exit;
    }

    mp3_content = (local_mp3_content_t *)realize_unit_mem_malloc(sizeof(local_mp3_content_t));
    mp3_content->read_buffer = (uint8_t *)realize_unit_mem_malloc(MAINBUF_SIZE);
    mp3_content->output_buffer = (uint8_t *)realize_unit_mem_malloc(1152 * sizeof(int16_t) * 2);
    if (mp3_content == NULL || mp3_content->read_buffer == NULL || mp3_content->output_buffer == NULL) {
        ESP_LOGE(TAG, "Failed malloc buffer fail.");
        goto exit;
    }

    config->content = (void *)mp3_content;

    /* Get ID3 head */
    mp3_id3_header_t tag;
    if (sizeof(mp3_id3_header_t) == fread(&tag, 1, sizeof(mp3_id3_header_t), fp)) {
        if (memcmp("ID3", (const void *)&tag, sizeof(tag.header)) == 0) {
            int tag_len =
                ((tag.size[0] & 0x7F) << 21) +
                ((tag.size[1] & 0x7F) << 14) +
                ((tag.size[2] & 0x7F) << 7) +
                ((tag.size[3] & 0x7F) << 0);
            fseek(fp, tag_len - sizeof(mp3_id3_header_t), SEEK_SET);
        } else {
            /* Not ID3 header */
            fseek(fp, 0, SEEK_SET);
        }
    }

exit:
    return 0;
}

static int _audio_wapper_read(module_audio_config_t *config)
{
    size_t bytes_read = 0;
    local_mp3_content_t *mp3_content = config->content;
    unsigned char *read_ptr = mp3_content->read_buffer;

    /* Read `mainDataBegin` size to RAM */
    if (mp3_content->bytes_left < MAINBUF_SIZE) {
        memmove(mp3_content->read_buffer, read_ptr, mp3_content->bytes_left);
        bytes_read = fread(mp3_content->read_buffer + mp3_content->bytes_left, 1,
                           MAINBUF_SIZE - mp3_content->bytes_left, (FILE *)config->fp);
        if (bytes_read == 0) {
            ESP_LOGE(TAG, "No data read from strorage device");
            goto exit;
        }
        mp3_content->bytes_left = mp3_content->bytes_left + bytes_read;
        read_ptr = mp3_content->read_buffer;
    }

exit:
    return bytes_read;
}

static int _audio_wapper_parse(module_audio_config_t *config)
{
    uint32_t bits_cfg = 0;
    i2s_channel_t channel = I2S_CHANNEL_MONO;
    static int sample_rate = 0;
    local_mp3_content_t *mp3_content = config->content;
    unsigned char *read_ptr = mp3_content->read_buffer;

    /* Find MP3 sync word from read buffer */
    int offset = MP3FindSyncWord(mp3_content->read_buffer, MAINBUF_SIZE);
    if (offset >= 0) {
        read_ptr += offset;         /*!< Data start point */
        mp3_content->bytes_left -= offset;       /*!< In buffer */
        int mp3_dec_err = MP3Decode(mp3_content->decoder, &read_ptr, &mp3_content->bytes_left,
                                    (int16_t *)mp3_content->output_buffer, 0);
        if (mp3_dec_err != ERR_MP3_NONE) {
            ESP_LOGE(TAG, "Can't decode MP3 frame");
            goto exit;
        }

        /* Get MP3 frame info and configure I2S clock */
        MP3GetLastFrameInfo(mp3_content->decoder, &mp3_content->frame);

        // if mono, convert to stereo as es8311 requires stereo input
        // even though it is mono output
        if (mp3_content->frame.nChans == 1) {
            size_t new_output_sample_count = mp3_content->frame.outputSamps * 2;

            // convert from back to front to allow conversion in-place
            int16_t *out = (int16_t *)mp3_content->output_buffer + new_output_sample_count;
            int16_t *in = (int16_t *)mp3_content->output_buffer + mp3_content->frame.outputSamps;
            size_t samples = mp3_content->frame.outputSamps;
            while (samples) {
                // write right channel
                *out = *in;
                out--;

                // write left channel
                *out = *in;
                out--;

                // move input buffer back and decrement samples
                in--;
                samples--;
            }

            // adjust channels to 2
            mp3_content->frame.nChans = 2;

            // recalculate output sample count as its calculated by (channels * samples per frame)
            mp3_content->frame.outputSamps = new_output_sample_count;
        }

        /* Configure I2S clock if sample rate changed. Always reconfigure at first frame */
        if (sample_rate != mp3_content->frame.samprate) {
            sample_rate = mp3_content->frame.samprate;
            bits_cfg = mp3_content->frame.bitsPerSample;
            channel = (mp3_content->frame.nChans == 1) ? I2S_CHANNEL_MONO : I2S_CHANNEL_STEREO;

            audio_wapper_i2s_init(sample_rate, bits_cfg);
            i2s_set_clk(CONFIG_SPEAKER_I2S_CH, sample_rate, bits_cfg, channel);
            vTaskDelay(pdMS_TO_TICKS(100));
            ESP_LOGI(TAG, "set i2s_set_clk");
        }
    } else {
        /* Sync word not found in frame. Try to read next frame */
        ESP_LOGE(TAG, "MP3 sync word not found");
        mp3_content->bytes_left = 0;
    }

exit:
    return 0;
}

static int _audio_wapper_write(module_audio_config_t *config, int length)
{
    size_t bytes_read, output_size = 0;
    local_mp3_content_t *mp3_content = config->content;

    output_size = mp3_content->frame.outputSamps * mp3_content->frame.nChans;
    i2s_write(CONFIG_SPEAKER_I2S_CH, mp3_content->output_buffer, output_size, &bytes_read, portMAX_DELAY);

    return 0;
}

static int _audio_wapper_deinit(module_audio_config_t *config)
{
    local_mp3_content_t *mp3_content = config->content;

    if (NULL != config->fp) {
        fclose(config->fp);
        config->fp = NULL;
    }

    if (NULL != config->content) {
        if (mp3_content->read_buffer != NULL) realize_unit_mem_free(mp3_content->read_buffer);
        if (mp3_content->output_buffer != NULL) realize_unit_mem_free(mp3_content->output_buffer);
        realize_unit_mem_free(mp3_content);
        config->content = NULL;
    }

    if (NULL != mp3_content->decoder) {
        MP3FreeDecoder(mp3_content->decoder);
        mp3_content->decoder = NULL;
    }

    audio_wapper_i2s_deinit();
    ESP_LOGW(TAG, "audio deinit");

    return 0;
}

static module_audio_wapper_t _local_mp3 = {
    .init = _audio_wapper_init,
    .read = _audio_wapper_read,
    .parse = _audio_wapper_parse,
    .write = _audio_wapper_write,
    .deinit = _audio_wapper_deinit
};

module_audio_wapper_t *module_audio_local_mp3_handle(void)
{
    return &_local_mp3;
}
