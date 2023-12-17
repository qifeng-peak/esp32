/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-12-13 10:54:54
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-17 18:08:25
 * @FilePath: \esp32\components\app\setting_page\screen_page.c
 * @Description: 屏幕设置
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module.h"
#include "screen_page.h"
#include "lvgl_helpers.h"

typedef struct {
    lv_obj_t *main_cont;
} screen_page_cont_t;

static const char *TAG = "screen page";
static screen_page_cont_t _page_cont;

static void _click_event_cb(lv_event_t *e)
{
    module_t *module = module_get_handle();
    screen_page_type_t type = (screen_page_type_t)e->user_data;

    ESP_LOGI(TAG, "_click_event_cb type: %d", type);

    switch (type) {
        case SCREEN_UPDATA_BACK:
            screen_page_handle()->deinit();
            module->app.setting.init();
            break;

        default:
            break;
    }
}

// 滑动事件 - 改变背光值
static void _slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    printf("slider value: %d\n", (int)lv_slider_get_value(slider));

    // 调节背光
    // bckl_handle 这个形参需要保存一下，然后调用
    // disp_backlight_set(bckl_handle, 100);
}

// 创建亮度滑动条
static void _create_slider(lv_obj_t *parent)
{
    /*Create a transition*/
    static const lv_style_prop_t props[] = { LV_STYLE_BG_COLOR, 0 };
    static lv_style_transition_dsc_t transition_dsc;
    lv_style_transition_dsc_init(&transition_dsc, props, lv_anim_path_linear, 300, 0, NULL);

    static lv_style_t style_main;
    static lv_style_t style_indicator;
    static lv_style_t style_pressed_color;
    lv_style_init(&style_main);
    lv_style_set_bg_opa(&style_main, LV_OPA_COVER);
    lv_style_set_bg_color(&style_main, lv_color_hex3(0xbbb));
    lv_style_set_radius(&style_main, LV_RADIUS_CIRCLE);
    lv_style_set_pad_ver(&style_main, -2); /*Makes the indicator larger*/

    lv_style_init(&style_indicator);
    lv_style_set_bg_opa(&style_indicator, LV_OPA_COVER);
    lv_style_set_bg_color(&style_indicator, lv_palette_main(LV_PALETTE_CYAN));
    lv_style_set_radius(&style_indicator, 0);
    lv_style_set_transition(&style_indicator, &transition_dsc);

    lv_style_init(&style_pressed_color);
    lv_style_set_bg_color(&style_pressed_color, lv_palette_darken(LV_PALETTE_CYAN, 2));

    /*Create a slider and add the style*/
    lv_obj_t *slider = lv_slider_create(parent);
    lv_obj_remove_style_all(slider);
    lv_obj_set_size(slider, 50, 200);

    lv_obj_add_style(slider, &style_main, LV_PART_MAIN);
    lv_obj_add_style(slider, &style_indicator, LV_PART_INDICATOR);
    lv_obj_add_style(slider, &style_pressed_color, LV_PART_INDICATOR | LV_STATE_PRESSED);
    lv_obj_add_style(slider, &style_pressed_color, LV_PART_KNOB | LV_STATE_PRESSED);

    lv_obj_add_event_cb(slider, _slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(slider);
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "screen page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGD(TAG, "screen page is init...");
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
    lv_obj_set_style_pad_all(_page_cont.main_cont, 10, 0);
    lv_obj_set_flex_flow(_page_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.main_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_bg_color(_page_cont.main_cont, lv_color_hex(0xD8D8D8), 0);
    lv_obj_set_scrollbar_mode(_page_cont.main_cont, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);

    // 返回按钮
    lv_obj_t *back_cont = lv_btn_create(_page_cont.main_cont);
    lv_obj_set_size(back_cont, 100, 30);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_add_style(back_cont, &cont_style, 0);
    lv_obj_add_event_cb(back_cont, _click_event_cb, LV_EVENT_CLICKED, (void *)SCREEN_UPDATA_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< screen");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    _create_slider(_page_cont.main_cont);

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGD(TAG, "screen page deinit.");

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

static module_page_t _screen_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *screen_page_handle(void)
{
    return &_screen_page;
}
