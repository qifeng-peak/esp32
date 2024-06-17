/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-14 15:12:31
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-19 21:01:56
 * @FilePath: \esp32\components\app\mp3_page\mp3_page.c
 * @Description: mp3 page
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include "module.h"
#include "mp3_page.h"

// lvgl容器列表
typedef struct {
    lv_obj_t *main_cont;
    lv_obj_t *list_cont;
} mp3_page_cont_t;

// 文件枚举值
typedef enum {
    MP3_FILE_NOMAL,
    MP3_FILE_DIR,
    MP3_FILE_MUSIC
} mp3_file_type_t;

// 文件列表结构体
typedef struct {
    char *name;
    char *path;
    mp3_file_type_t type;
} mp3_file_list_t;

#define MAX_FILE_LIST 15    // 最大文件列表数量

static const char *TAG = "mp3 page";
static mp3_page_cont_t _page_cont;
static mp3_file_list_t *_mp3_file_list = NULL;
static uint32_t _num_files = 0;

static void _click_event_cb(lv_event_t *e)
{
    mp3_page_type_t type = (mp3_page_type_t)e->user_data;
    module_t *module = module_get_handle();

    if (type == MP3_UPDATA_BACK) {
        module->app.mp3.deinit();
        module->app.home.init();
    }
}

static void _list_click_event_cb(lv_event_t *e)
{
    int index = (mp3_page_type_t)e->user_data;
    ESP_LOGI(TAG, "_list_click_event_cb index: %d", index);

    module_t *module = module_get_handle();
    module->audio.play(_mp3_file_list[index].path);
}

static void _list_directory(const char *path)
{
    ESP_LOGW(TAG, "read list start path: %s", path);

    DIR *dir = opendir(path);
    if (!dir) {
        ESP_LOGE(TAG, "Failed to open directory %s", path);
        return;
    }

    struct dirent *entry;
    int ret = 0;
    char cur_path[512] = { 0 };

    while ((entry = readdir(dir)) != NULL && _num_files < MAX_FILE_LIST) {
        ret = 0;

        if (entry->d_type == DT_REG) {
            ret = 1;
        } else if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                ret = 1;
            }
        }

        if (!ret) {
            continue;
        }

        // 文件名
        _mp3_file_list[_num_files].name = (char *)malloc(strlen(entry->d_name) + 1);
        strcpy(_mp3_file_list[_num_files].name, entry->d_name);

        // 文件路径
        memset(cur_path, 0, sizeof(cur_path));
        sprintf(cur_path, "%s/%s", path, entry->d_name);
        _mp3_file_list[_num_files].path = (char *)malloc(strlen(cur_path) + 1);
        strcpy(_mp3_file_list[_num_files].path, cur_path);

        // 文件类型
        if (strstr(entry->d_name, ".wav") == 0) {
            _mp3_file_list[_num_files].type = MP3_FILE_MUSIC;
        } else {
            _mp3_file_list[_num_files].type = (entry->d_type == DT_REG) ? MP3_FILE_NOMAL : MP3_FILE_DIR;
        }

        ESP_LOGD(TAG, "read name:%s,%s", entry->d_name, _mp3_file_list[_num_files].name);

        _num_files++;
    }

    ESP_LOGW(TAG, "read list num: %d", _num_files);
    closedir(dir);
}

static void _create_file_cont(lv_obj_t *parent, mp3_file_list_t *list, int list_cnt)
{
    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);

    module_font_t *module_font = module_font_handle();
    lv_font_t *font_main = (lv_font_t *)module_font->get(FONT_MAIN);

    for (uint32_t i = 0; i < list_cnt; i++) {
        lv_obj_t *cont = lv_btn_create(parent);
        lv_obj_set_size(cont, 220, 40);
        lv_obj_set_style_radius(cont, 10, 0);
        lv_obj_add_style(cont, &cont_style, 0);
        lv_obj_add_event_cb(cont, _list_click_event_cb, LV_EVENT_CLICKED, (void *)i);

        lv_obj_t *label = lv_label_create(cont);
        lv_label_set_text(label, list[i].name);
        lv_obj_set_style_text_font(label, font_main, 0);
        lv_obj_set_style_text_color(label, lv_color_hex(0x000000), 0);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 10, 0);
    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "mp3 page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGD(TAG, "mp3 page is init...");
        return -1;
    }

    _mp3_file_list = (mp3_file_list_t *)malloc(MAX_FILE_LIST * sizeof(mp3_file_list_t));

    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0x2A2A2A));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);

    // 主容器
    _page_cont.main_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(_page_cont.main_cont, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));
    lv_obj_set_align(_page_cont.main_cont, LV_ALIGN_CENTER);
    lv_obj_set_style_pad_all(_page_cont.main_cont, 10, 0);
    lv_obj_set_flex_flow(_page_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.main_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_bg_color(_page_cont.main_cont, lv_color_hex(0xD8D8D8), 0);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);

    // 返回按钮
    lv_obj_t *back_cont = lv_btn_create(_page_cont.main_cont);
    lv_obj_set_size(back_cont, 100, 30);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_set_style_bg_color(back_cont, lv_color_hex(0xFFFFFF), 0);
    lv_obj_add_style(back_cont, &cont_style, 0);
    lv_obj_add_event_cb(back_cont, _click_event_cb, LV_EVENT_CLICKED, (void *)MP3_UPDATA_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< mp3");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    // 文件列表
    _page_cont.list_cont = lv_obj_create(_page_cont.main_cont);
    lv_obj_set_size(_page_cont.list_cont, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(_page_cont.list_cont, LV_OPA_0, 0);
    lv_obj_set_flex_flow(_page_cont.list_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.list_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_style(_page_cont.list_cont, &cont_style, 0);

    // 读取文件目录信息
    _list_directory(SDSPI_PATH "/mp3");
    _create_file_cont(_page_cont.list_cont, _mp3_file_list, _num_files);

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGD(TAG, "mp3 page deinit.");

    if (_page_cont.main_cont != NULL) {
        lv_obj_del(_page_cont.main_cont);
        _page_cont.main_cont = NULL;
    }

    // 释放MP3列表
    if (_mp3_file_list != NULL) {
        for (int i = 0; i < _num_files; i++) {
            if (_mp3_file_list[i].name != NULL) {
                free(_mp3_file_list[i].name);
                _mp3_file_list[i].name = NULL;
            }

            if (_mp3_file_list[i].path != NULL) {
                free(_mp3_file_list[i].path);
                _mp3_file_list[i].path = NULL;
            }
        }
        free(_mp3_file_list);
        _mp3_file_list = NULL;
    }

    _num_files = 0;
    return 0;
}

static void _page_updata(int type, const char *content)
{

}

static module_page_t _mp3_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *mp3_page_handle(void)
{
    return &_mp3_page;
}
