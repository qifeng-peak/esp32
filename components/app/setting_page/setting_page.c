/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:20:56
 * @FilePath: \esp32\components\app\setting_page\setting_page.c
 * @Description: 设置页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module.h"
#include "screen_page.h"
#include "mem_page.h"
#include "setting_page.h"

typedef struct {
    lv_obj_t *main_cont;
} setting_page_cont_t;

typedef struct {
    unsigned long symbol;
    const char *content;
    setting_page_type_t type;
} setting_list_t;

static const char *TAG = "setting page";
static setting_page_cont_t _page_cont;

static setting_list_t _content_list[] = {
    { 0, "< setting", SETTING_UPDATA_BACK },
    { 58895, "screen setting", SETTING_UPDATA_SCREEN },
    { 58933, "about info", SETTING_UPDATA_ABOUT },
    { 58895, "mem info", SETTING_UPDATA_MEM }
};

static void _click_event_cb(lv_event_t *e)
{
    module_t *module = module_get_handle();
    setting_page_type_t type = *(int *)e->user_data;

    ESP_LOGI(TAG, "_click_event_cb type: %d", type);

    switch (type) {
        case SETTING_UPDATA_BACK:
            module->app.setting.deinit();
            module->app.home.init();
            break;

        case SETTING_UPDATA_SCREEN:
            module->app.setting.deinit();
            screen_page_handle()->init();
            break;

        case SETTING_UPDATA_ABOUT:
            break;

        case SETTING_UPDATA_MEM:
            module->app.setting.deinit();
            mem_page_handle()->init();
            break;

        default:
            break;
    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "setting page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGD(TAG, "setting page is init...");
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
    lv_obj_set_style_pad_all(_page_cont.main_cont, 10, 0);
    lv_obj_set_flex_flow(_page_cont.main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_page_cont.main_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_bg_color(_page_cont.main_cont, lv_color_hex(0xD8D8D8), 0);
    lv_obj_set_scrollbar_mode(_page_cont.main_cont, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);

    char symbol[10] = { 0 };
    for (uint8_t i = 0; i < sizeof(_content_list) / sizeof(_content_list[0]); i++) {
        lv_obj_t *cont = lv_btn_create(_page_cont.main_cont);
        lv_obj_set_style_radius(cont, 10, 0);
        lv_obj_add_style(cont, &cont_style, 0);
        lv_obj_add_event_cb(cont, _click_event_cb, LV_EVENT_CLICKED, (void *)(&_content_list[i].type));

        lv_obj_t *label = lv_label_create(cont);
        lv_label_set_text(label, _content_list[i].content);

        if (_content_list[i].type == SETTING_UPDATA_BACK) {
            lv_obj_set_size(cont, 100, 30);
            lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
            lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
            continue;
        }

        lv_obj_set_size(cont, 220, 40);
        lv_obj_set_style_text_color(label, lv_color_hex(0x0A0A0A), 0);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 50, 0);

        memset(symbol, 0, sizeof(symbol));
        module_font->decode(symbol, _content_list[i].symbol);

        label = lv_label_create(cont);
        lv_label_set_text(label, symbol);
        lv_obj_set_style_text_color(label, lv_color_hex(0x0A0A0A), 0);
        lv_obj_set_style_text_font(label, font_icon, 0);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 10, 0);
    }

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGD(TAG, "setting page deinit.");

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

static module_page_t _setting_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *setting_page_handle(void)
{
    return &_setting_page;
}
