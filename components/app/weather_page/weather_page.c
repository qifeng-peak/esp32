/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 23:04:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:10:12
 * @FilePath: \esp32\components\app\weather_page\weather_page.c
 * @Description: 天气页面
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include "module.h"
#include "weather_page.h"

typedef struct {
    lv_obj_t *main_cont;
} weather_page_cont_t;

static const char *TAG = "weather page";
static weather_page_cont_t _page_cont;

static weather_updata_t _weather_updates[] = {
    {58880, "Monday", "May 1", 25},
    {58881, "Tuesday", "May 2", 28},
    {58882, "Wednesday", "May 3", 23},
    {58883, "Thursday", "May 4", 20},
    {58884, "Friday", "May 5", 16},
    {58885, "Saturday", "May 6", 15},
    {58886, "Sunday", "May 7", 30}
};

static void _click_event_cb(lv_event_t *e)
{
    module_t *module = module_get_handle();
    weather_page_type_t type = (weather_page_type_t)e->user_data;

    ESP_LOGI(TAG, "_click_event_cb type: %d", type);

    switch (type) {
        case WEATHER_UPDATA_BACK:
            module->app.weather.deinit();
            module->app.home.init();
            break;

        default:
            break;
    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "weather page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGD(TAG, "weather page is init...");
        return -1;
    }

    module_font_t *module_font = module_font_handle();
    lv_font_t *font_icon = (lv_font_t *)module_font->get(FONT_ICON);

    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);

    // 主容器
    _page_cont.main_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(_page_cont.main_cont, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));
    lv_obj_set_align(_page_cont.main_cont, LV_ALIGN_CENTER);
    lv_obj_set_scrollbar_mode(_page_cont.main_cont, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(_page_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.main_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(_page_cont.main_cont, 0, 0);
    lv_obj_set_style_pad_column(_page_cont.main_cont, 0, 0);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);

    lv_obj_t *weather_cont = lv_obj_create(_page_cont.main_cont);
    lv_obj_set_size(weather_cont, lv_disp_get_hor_res(NULL), 200);
    lv_obj_add_style(weather_cont, &cont_style, 0);

    // 返回按钮
    lv_obj_t *back_cont = lv_btn_create(weather_cont);
    lv_obj_set_size(back_cont, 100, 30);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_set_style_bg_color(back_cont, lv_color_hex(0xFFFFFF), 0);
    lv_obj_add_style(back_cont, &cont_style, 0);
    lv_obj_align(back_cont, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_add_event_cb(back_cont, _click_event_cb, LV_EVENT_CLICKED, (void *)WEATHER_UPDATA_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< weather");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    char content[50] = { 0 };
    char symbol[10] = { 0 };
    for (int i = 0; i < sizeof(_weather_updates) / sizeof(_weather_updates[0]); i++) {
        lv_obj_t *cont = lv_obj_create(_page_cont.main_cont);
        lv_obj_set_size(cont, lv_disp_get_hor_res(NULL), 40);
        lv_obj_set_style_bg_color(cont, lv_color_hex(0x242424), 0);
        lv_obj_set_style_border_width(cont, 1, 0);
        lv_obj_set_style_border_color(cont, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_border_side(cont, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_add_style(cont, &cont_style, 0);

        // 将Unicode编码转换成utf-8编码
        memset(symbol, 0, sizeof(symbol));
        module_font->decode(symbol, _weather_updates[i].symbol);

        lv_obj_t *label = lv_label_create(cont);
        lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
        lv_label_set_text(label, symbol);
        lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(label, font_icon, 0);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 5, 0);

        label = lv_label_create(cont);
        lv_label_set_recolor(label, true);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 55, 0);

        memset(content, 0, sizeof(content));
        sprintf(content, "#FFFFFF %s |# #4eb2ac %s#", _weather_updates[i].week, _weather_updates[i].day);
        lv_label_set_text(label, content);

        label = lv_label_create(cont);
        lv_label_set_recolor(label, true);
        lv_obj_align(label, LV_ALIGN_RIGHT_MID, -7, 0);

        memset(content, 0, sizeof(content));
        sprintf(content, "#acad76 %d°#", _weather_updates[i].temp);
        lv_label_set_text(label, content);
    }

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGD(TAG, "weather page deinit.");

    int ret = -1;
    if (_page_cont.main_cont != NULL) {
        lv_obj_del(_page_cont.main_cont);
        _page_cont.main_cont = NULL;
        ret = 0;
    }

    return ret;
}

static void _page_updata(int type, const char *content)
{
    if (_page_cont.main_cont == NULL) {
        ESP_LOGD(TAG, "weather page is not init...");
        return;
    }
}

static module_page_t _page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *weather_page_handle(void)
{
    return &_page;
}
