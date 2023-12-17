/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 23:04:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:24:36
 * @FilePath: \esp32\components\app\wifi_page\wifi_page.c
 * @Description: wifi页面
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module.h"
#include "wifi_page.h"

typedef struct {
    lv_obj_t *main_cont;
    lv_obj_t *wifi_cont;
    lv_obj_t *wifi_connect_cont;
} wifi_page_cont_t;

static const char *TAG = "wifi page";
static wifi_page_cont_t _page_cont;

static void _wifi_cont_click_cb(lv_event_t *e);

static void _ta_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *ta = lv_event_get_target(e);
    lv_obj_t *kb = lv_event_get_user_data(e);
    if (code == LV_EVENT_FOCUSED) {
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }

    if (code == LV_EVENT_DEFOCUSED) {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

static void _create_keybord(void)
{
    lv_obj_t *child = NULL;
    while ((child = lv_obj_get_child(_page_cont.main_cont, 0)) != NULL) {
        lv_obj_t *next_child = lv_obj_get_child(_page_cont.main_cont, 0);
        lv_obj_del(child);
        child = next_child;
    }

    // 无效化父容器，以便重绘
    lv_obj_invalidate(_page_cont.main_cont);

    // 返回容器
    lv_obj_t *back_cont = lv_btn_create(_page_cont.main_cont);
    lv_obj_set_size(back_cont, 130, 30);
    lv_obj_set_style_pad_all(back_cont, 0, 0);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_set_style_bg_color(back_cont, lv_color_hex(0xFFFFFF), 0);
    lv_obj_add_event_cb(back_cont, _wifi_cont_click_cb, LV_EVENT_CLICKED, (void *)WIFI_UPDATA_KEYBORD_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< wifi keybord");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *ta = lv_textarea_create(_page_cont.main_cont);
    lv_textarea_set_placeholder_text(ta, "input your password");
    lv_obj_set_size(ta, 200, 40);

    lv_obj_t *kb = lv_keyboard_create(_page_cont.main_cont);
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);

    lv_obj_add_event_cb(ta, _ta_event_cb, LV_EVENT_ALL, kb);
    lv_keyboard_set_textarea(kb, ta);
}

static void _wifi_cont_click_cb(lv_event_t *e)
{
    module_t *module = module_get_handle();
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    wifi_page_type_t type = (wifi_page_type_t)e->user_data;

    ESP_LOGI(TAG, "code = %d", code);
    if (code == LV_EVENT_VALUE_CHANGED) {
        ESP_LOGI(TAG, "State: %s\n", lv_obj_has_state(obj, LV_STATE_CHECKED) ? "On" : "Off");
    } else if (code == LV_EVENT_CLICKED) {
        if (type == WIFI_UPDATA_BACK) {
            module->app.wifi.deinit();
            module->app.home.init();
        } else if (type == WIFI_UPDATA_CONNECT) {
            _create_keybord();
        } else if (type == WIFI_UPDATA_KEYBORD_BACK) {
            module->app.wifi.deinit();
            module->app.wifi.init();
        }

    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "wifi page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGE(TAG, "wifi page is init.");
        return -1;
    }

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
    lv_obj_set_flex_flow(_page_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.main_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_top(_page_cont.main_cont, 10, 0);
    lv_obj_set_style_pad_bottom(_page_cont.main_cont, 10, 0);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);
    lv_obj_set_style_bg_color(_page_cont.main_cont, lv_color_hex(0xD8D8D8), 0);
    lv_obj_set_scrollbar_mode(_page_cont.main_cont, LV_SCROLLBAR_MODE_OFF);

    // 返回容器
    lv_obj_t *back_cont = lv_btn_create(_page_cont.main_cont);
    lv_obj_set_size(back_cont, 100, 30);
    lv_obj_add_style(back_cont, &cont_style, 0);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_add_event_cb(back_cont, _wifi_cont_click_cb, LV_EVENT_CLICKED, (void *)WIFI_UPDATA_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< wifi net");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    // wifi 容器
    _page_cont.wifi_cont = lv_obj_create(_page_cont.main_cont);
    lv_obj_set_size(_page_cont.wifi_cont, 220, 40);
    lv_obj_set_style_radius(_page_cont.wifi_cont, 10, 0);
    lv_obj_add_style(_page_cont.wifi_cont, &cont_style, 0);

    label = lv_label_create(_page_cont.wifi_cont);
    lv_label_set_text(label, "WLAN");
    lv_obj_align(label, LV_ALIGN_LEFT_MID, 10, 0);

    // wifi 容器 - 开关
    lv_obj_t *btn_switch = lv_switch_create(_page_cont.wifi_cont);
    lv_obj_align(btn_switch, LV_ALIGN_RIGHT_MID, -10, 0);
    lv_obj_add_event_cb(btn_switch, _wifi_cont_click_cb, LV_EVENT_VALUE_CHANGED, NULL);

    // 已连接的容器
    _page_cont.wifi_connect_cont = lv_obj_create(_page_cont.main_cont);
    lv_obj_set_size(_page_cont.wifi_connect_cont, 220, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(_page_cont.wifi_connect_cont, LV_OPA_0, 0);
    lv_obj_set_flex_flow(_page_cont.wifi_connect_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.wifi_connect_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_style(_page_cont.wifi_connect_cont, &cont_style, 0);

    uint8_t wifi_connect = 1;
    uint8_t wifi_list_cnt = 4;
    for (uint8_t i = 0; i < wifi_list_cnt; i++) {
        lv_obj_t *create_main = _page_cont.main_cont;
        if (wifi_connect && i == 0) {
            create_main = _page_cont.wifi_connect_cont;
            label = lv_label_create(create_main);
            lv_label_set_text(label, "is connect WLAN");
        } else if ((wifi_connect && i == 1) || (!wifi_connect && i == 0)) {
            label = lv_label_create(create_main);
            lv_label_set_text(label, "is useless WLAN");
        }

        lv_obj_t *wifi_cont = lv_obj_create(create_main);
        lv_obj_set_size(wifi_cont, 220, 40);
        lv_obj_set_style_radius(wifi_cont, 10, 0);
        lv_obj_add_style(wifi_cont, &cont_style, 0);
        lv_obj_add_event_cb(wifi_cont, _wifi_cont_click_cb, LV_EVENT_CLICKED, (void *)WIFI_UPDATA_CONNECT);

        label = lv_label_create(wifi_cont);
        lv_label_set_text(label, "guli");
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 10, 0);
    }

    return 0;
}

static int _page_deinit(void)
{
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

}

static module_page_t _wifi_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *wifi_page_handle(void)
{
    return &_wifi_page;
}
