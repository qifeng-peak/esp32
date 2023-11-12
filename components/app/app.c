/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:38
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-12 16:13:48
 * @FilePath: \esp32\components\app\app.c
 * @Description: app-lvgl
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include "esp_log.h"

#include "font.h"
#include "spiffs.h"
#include "app.h"
#include "app_handle.h"

static const char *TAG = "app";

typedef struct {
    lv_obj_t *main_cont;
    lv_obj_t *top_flex_cont;
    lv_obj_t *top_left_cont;
    lv_obj_t *top_left_label;
    lv_obj_t *top_right_cont;
    lv_obj_t *top_right_label;

    lv_obj_t *mid_flex_cont;
    lv_obj_t *mid_label;

    lv_obj_t *center_flex_cont;
    lv_obj_t *center_left_cont;
    lv_obj_t *center_left_label;

    lv_obj_t *center_center_cont;
    lv_obj_t *center_img;

    lv_obj_t *center_right_img;
    lv_obj_t *center_right_label;

    lv_obj_t *bottom_flex_cont;
    lv_obj_t *bottom_left_cont;
    lv_obj_t *bottom_left_label;

    lv_obj_t *bottom_center_cont;
    lv_obj_t *bottom_center_label;

    lv_obj_t *bottom_right_cont;
    lv_obj_t *bottom_right_img;
    lv_obj_t *bottom_right_label;
} module_app_lv_t;

static module_app_lv_t _app_lv_cont;

static int _app_init(void)
{
    ESP_LOGW(TAG, "app init.");

    app_handle_init();

    module_font_t *module_font = module_font_handle();
    module_font->init();

    const lv_font_t *font = (const lv_font_t *)module_font->get(MAIN_FONT);
    const lv_font_t *time_font = (const lv_font_t *)module_font->get(TIME_FONT);

    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_border_color(&cont_style, lv_color_hex(0x0A0A0A));
    lv_style_set_pad_row(&cont_style, 0);
    lv_style_set_pad_column(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);
    lv_style_set_layout(&cont_style, LV_LAYOUT_FLEX);
    lv_style_set_flex_main_place(&cont_style, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_cross_place(&cont_style, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_track_place(&cont_style, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_flow(&cont_style, LV_FLEX_FLOW_ROW);

    // 主容器 - flex布局
    _app_lv_cont.main_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(_app_lv_cont.main_cont, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));
    lv_obj_set_align(_app_lv_cont.main_cont, LV_ALIGN_CENTER);
    lv_obj_set_flex_flow(_app_lv_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_style(_app_lv_cont.main_cont, &cont_style, 0);

    // 顶部容器
    _app_lv_cont.top_flex_cont = lv_obj_create(_app_lv_cont.main_cont);
    lv_obj_set_size(_app_lv_cont.top_flex_cont, lv_disp_get_hor_res(NULL), 40);
    lv_obj_add_style(_app_lv_cont.top_flex_cont, &cont_style, 0);

    // 顶部左边容器 - 温度
    _app_lv_cont.top_left_cont = lv_obj_create(_app_lv_cont.top_flex_cont);
    lv_obj_set_size(_app_lv_cont.top_left_cont, 140, 40);
    lv_obj_add_style(_app_lv_cont.top_left_cont, &cont_style, 0);
    lv_obj_set_style_border_width(_app_lv_cont.top_left_cont, 1, 0);
    lv_obj_set_style_border_side(_app_lv_cont.top_left_cont, LV_BORDER_SIDE_RIGHT | LV_BORDER_SIDE_BOTTOM, 0);

    // 顶部左边容器 - 温度 - label
    _app_lv_cont.top_left_label = lv_label_create(_app_lv_cont.top_left_cont);
    lv_label_set_text(_app_lv_cont.top_left_label, "最低温度");
    lv_obj_set_style_text_color(_app_lv_cont.top_left_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.top_left_label, font, 0);

    // 顶部右边容器 - 位置
    _app_lv_cont.top_right_cont = lv_obj_create(_app_lv_cont.top_flex_cont);
    lv_obj_set_size(_app_lv_cont.top_right_cont, 100, 40);
    lv_obj_add_style(_app_lv_cont.top_right_cont, &cont_style, 0);
    lv_obj_set_style_border_width(_app_lv_cont.top_right_cont, 1, 0);
    lv_obj_set_style_border_side(_app_lv_cont.top_right_cont, LV_BORDER_SIDE_BOTTOM, 0);

    // 顶部右边容器 - 位置 - label
    _app_lv_cont.top_right_label = lv_label_create(_app_lv_cont.top_right_cont);
    lv_label_set_text(_app_lv_cont.top_right_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.top_right_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.top_right_label, font, 0);

    // 中间上部分容器
    _app_lv_cont.mid_flex_cont = lv_obj_create(_app_lv_cont.main_cont);
    lv_obj_set_size(_app_lv_cont.mid_flex_cont, lv_disp_get_hor_res(NULL), 80);
    lv_obj_add_style(_app_lv_cont.mid_flex_cont, &cont_style, 0);

    // 中间上部分容器 - 时间
    _app_lv_cont.mid_label = lv_label_create(_app_lv_cont.mid_flex_cont);
    lv_label_set_text(_app_lv_cont.mid_label, "00:00:00");
    lv_obj_set_align(_app_lv_cont.mid_label, LV_ALIGN_CENTER);
    lv_obj_set_style_text_color(_app_lv_cont.mid_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.mid_label, time_font, 0);

    // 中间下部分容器
    _app_lv_cont.center_flex_cont = lv_obj_create(_app_lv_cont.main_cont);
    lv_obj_set_size(_app_lv_cont.center_flex_cont, lv_disp_get_hor_res(NULL), 80);
    lv_obj_add_style(_app_lv_cont.center_flex_cont, &cont_style, 0);
    lv_obj_set_style_pad_column(_app_lv_cont.center_flex_cont, 5, 0);

    // 中间下部分容器 - 左边 - 空气质量
    _app_lv_cont.center_left_cont = lv_obj_create(_app_lv_cont.center_flex_cont);
    lv_obj_set_size(_app_lv_cont.center_left_cont, 55, 30);
    lv_obj_add_style(_app_lv_cont.center_left_cont, &cont_style, 0);
    lv_obj_set_style_bg_color(_app_lv_cont.center_left_cont, lv_color_hex(0xFEB133), 0);
    lv_obj_set_style_radius(_app_lv_cont.center_left_cont, 5, 0);

    // 中间下部分容器 - 左边 - 空气质量 - label
    _app_lv_cont.center_left_label = lv_label_create(_app_lv_cont.center_left_cont);
    lv_label_set_text(_app_lv_cont.center_left_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.center_left_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(_app_lv_cont.center_left_label, font, 0);

    // 中间下部分容器 - 中间
    _app_lv_cont.center_center_cont = lv_obj_create(_app_lv_cont.center_flex_cont);
    lv_obj_set_size(_app_lv_cont.center_center_cont, 80, 80);
    lv_obj_add_style(_app_lv_cont.center_center_cont, &cont_style, 0);

    // 中间下部分容器 - 中间 - 太空人
    LV_IMG_DECLARE(astronaut_img);
    _app_lv_cont.center_img = lv_img_create(_app_lv_cont.center_center_cont);
    lv_img_set_src(_app_lv_cont.center_img, &astronaut_img);
    lv_obj_set_align(_app_lv_cont.center_img, LV_ALIGN_CENTER);

    // 中间下部分容器 - 右边 - 湿度
    LV_IMG_DECLARE(humidity_img);
    _app_lv_cont.center_right_img = lv_img_create(_app_lv_cont.center_flex_cont);
    lv_img_set_src(_app_lv_cont.center_right_img, &humidity_img);
    lv_obj_align(_app_lv_cont.center_right_img, LV_ALIGN_CENTER, 0, 0);

    // 中间下部分容器 - 右边 - 湿度值
    _app_lv_cont.center_right_label = lv_label_create(_app_lv_cont.center_flex_cont);
    lv_label_set_text(_app_lv_cont.center_right_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.center_right_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.center_right_label, font, 0);

    // 底部容器
    _app_lv_cont.bottom_flex_cont = lv_obj_create(_app_lv_cont.main_cont);
    lv_obj_set_size(_app_lv_cont.bottom_flex_cont, lv_disp_get_hor_res(NULL), 40);
    lv_obj_add_style(_app_lv_cont.bottom_flex_cont, &cont_style, 0);

    // 底部容器 - 左边
    _app_lv_cont.bottom_left_cont = lv_obj_create(_app_lv_cont.bottom_flex_cont);
    lv_obj_set_size(_app_lv_cont.bottom_left_cont, 80, 40);
    lv_obj_add_style(_app_lv_cont.bottom_left_cont, &cont_style, 0);
    lv_obj_set_style_border_width(_app_lv_cont.bottom_left_cont, 1, 0);
    lv_obj_set_style_border_side(_app_lv_cont.bottom_left_cont, LV_BORDER_SIDE_TOP | LV_BORDER_SIDE_RIGHT, 0);

    // 底部容器 - 左边 - 星期
    _app_lv_cont.bottom_left_label = lv_label_create(_app_lv_cont.bottom_left_cont);
    lv_label_set_text(_app_lv_cont.bottom_left_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.bottom_left_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.bottom_left_label, font, 0);

    // 底部容器 - 中间
    _app_lv_cont.bottom_center_cont = lv_obj_create(_app_lv_cont.bottom_flex_cont);
    lv_obj_set_size(_app_lv_cont.bottom_center_cont, 80, 40);
    lv_obj_add_style(_app_lv_cont.bottom_center_cont, &cont_style, 0);
    lv_obj_set_style_border_width(_app_lv_cont.bottom_center_cont, 1, 0);
    lv_obj_set_style_border_side(_app_lv_cont.bottom_center_cont, LV_BORDER_SIDE_TOP | LV_BORDER_SIDE_RIGHT, 0);

    // 底部容器 - 中间 - 日期
    _app_lv_cont.bottom_center_label = lv_label_create(_app_lv_cont.bottom_center_cont);
    lv_label_set_text(_app_lv_cont.bottom_center_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.bottom_center_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.bottom_center_label, font, 0);

    // 底部容器 - 右边
    _app_lv_cont.bottom_right_cont = lv_obj_create(_app_lv_cont.bottom_flex_cont);
    lv_obj_set_size(_app_lv_cont.bottom_right_cont, 80, 40);
    lv_obj_add_style(_app_lv_cont.bottom_right_cont, &cont_style, 0);
    lv_obj_set_style_border_width(_app_lv_cont.bottom_right_cont, 1, 0);
    lv_obj_set_style_border_side(_app_lv_cont.bottom_right_cont, LV_BORDER_SIDE_TOP, 0);

    // 中间下部分容器 - 右边 - 湿度
    LV_IMG_DECLARE(temperature_img);
    _app_lv_cont.bottom_right_img = lv_img_create(_app_lv_cont.bottom_right_cont);
    lv_img_set_src(_app_lv_cont.bottom_right_img, &temperature_img);
    lv_obj_align(_app_lv_cont.bottom_right_img, LV_ALIGN_CENTER, 0, 0);

    // 底部容器 - 右边 - 温度
    _app_lv_cont.bottom_right_label = lv_label_create(_app_lv_cont.bottom_right_cont);
    lv_label_set_text(_app_lv_cont.bottom_right_label, "");
    lv_obj_set_style_text_color(_app_lv_cont.bottom_right_label, lv_color_hex(0x0A0A0A), 0);
    lv_obj_set_style_text_font(_app_lv_cont.bottom_right_label, font, 0);

    ESP_LOGW(TAG, "app init finsh.");
    return 0;
}

static int _app_deinit(void)
{
    ESP_LOGW(TAG, "app deinit...");
    return 0;
}

static void _app_updata(app_updata_type_t type, const char *content)
{
    switch (type) {
        case APP_UPDATA_TIME:
            lv_label_set_text(_app_lv_cont.mid_label, content);
            break;
        case APP_UPDATA_WEEK:
            lv_label_set_text(_app_lv_cont.bottom_left_label, content);
            break;
        case APP_UPDATA_CITY:
            lv_label_set_text(_app_lv_cont.top_right_label, content);
            break;
        case APP_UPDATA_DAY:
            lv_label_set_text(_app_lv_cont.bottom_center_label, content);
            break;
        case APP_UPDATA_AIR_QUALITY:
            lv_label_set_text(_app_lv_cont.center_left_label, content);
            break;
        case APP_UPDATA_TEMP:
            lv_label_set_text(_app_lv_cont.bottom_right_label, content);
            break;
        case APP_UPDATA_LOW_TEMP:
            lv_label_set_text(_app_lv_cont.top_left_label, content);
            break;
        case APP_UPDATA_HUM:
            lv_label_set_text(_app_lv_cont.center_right_label, content);
            break;
        default:
            break;
    }
}

static module_app_t _app = {
    .init = _app_init,
    .deinit = _app_deinit,
    .updata = _app_updata
};

module_app_t *module_app_handle(void)
{
    return &_app;
}
