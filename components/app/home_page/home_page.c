/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 23:04:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-14 15:30:46
 * @FilePath: \esp32\components\app\home_page\home_page.c
 * @Description: 首页
 * 
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved. 
 */

#include <stdio.h>
#include "module.h"
#include "home_page.h"

typedef struct {
    const char *tab_names[2];
    lv_obj_t *tab[2];
    lv_obj_t *tab_cont[2][2];
    home_page_type_t type[2][2];
} home_page_tab_cont_t;

typedef struct {
    lv_obj_t *tabview;
    home_page_tab_cont_t *cont;
} home_page_cont_t;

static home_page_tab_cont_t _tab_cont = {
    .tab_names = { "Tab 1", "Tab 2" },
    .type = {
        { HOME_UPDATA_WEATHER, HOME_UPDATA_WIFI },
        { HOME_UPDATA_MP3, HOME_UPDATA_SETTING }
    }
};

static const char *TAG = "home page";
static home_page_cont_t _page_cont = {
    .cont = &_tab_cont
};

static void _tabview_gesture_cb(lv_event_t *e)
{
    ESP_LOGI(TAG, "_tabview_gesture_cb code: %d", e->code);
}

static void _click_cont_cb(lv_event_t *e)
{
    module_t *module = module_get_handle();
    home_page_type_t type = *(int *)e->user_data;

    ESP_LOGI(TAG, "_click_cont_cb user_data: %d", type);

    switch (type) {
        case HOME_UPDATA_WIFI:
            module->app.home.deinit();
            module->app.wifi.init();
            break;

        case HOME_UPDATA_WEATHER:
            module->app.home.deinit();
            module->app.weather.init();
            break;

        case HOME_UPDATA_MP3:
            module->app.home.deinit();
            module->app.mp3.init();
            break;

        case HOME_UPDATA_SETTING:
            module->app.home.deinit();
            module->app.setting.init();
            break;

        default:
            break;
    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "home page init");
    if (_page_cont.tabview != NULL) {
        ESP_LOGD(TAG, "home page is init...");
        return -1;
    }

    lv_obj_t *label = NULL;
    char content[50] = { 0 };
    char symbol[10] = { 0 };

    module_font_t *module_font = module_font_handle();
    lv_font_t *font_icon = (lv_font_t *)module_font->get(FONT_ICON);

    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_outline_width(&cont_style, 0);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);

    static lv_style_t label_style;
    lv_style_init(&label_style);
    lv_style_set_text_color(&label_style, lv_color_hex(0xFFFFFF));
    lv_style_set_text_line_space(&label_style, 5);
    lv_style_set_text_align(&label_style, LV_TEXT_ALIGN_CENTER);

    // 主容器 - tabview
    _page_cont.tabview = lv_tabview_create(lv_scr_act(), LV_DIR_BOTTOM, 0);
    lv_obj_set_size(_page_cont.tabview, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));

    // 循环创建tab, 每个tab有两个容器
    for (uint8_t i = 0; i < sizeof(_page_cont.cont->tab_names) / sizeof(_page_cont.cont->tab_names[0]); i++) {
        _page_cont.cont->tab[i] = lv_tabview_add_tab(_page_cont.tabview, _page_cont.cont->tab_names[i]);
        lv_obj_set_flex_flow(_page_cont.cont->tab[i], LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(_page_cont.cont->tab[i], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_row(_page_cont.cont->tab[i], 10, 0);
        lv_obj_add_style(_page_cont.cont->tab[i], &cont_style, 0);

        for (uint8_t j = 0; j < sizeof(_page_cont.cont->tab_cont) / sizeof(_page_cont.cont->tab_cont[0]); j++) {
            _page_cont.cont->tab_cont[i][j] = lv_obj_create(_page_cont.cont->tab[i]);
            lv_obj_set_size(_page_cont.cont->tab_cont[i][j], 220, 130);
            lv_obj_set_style_bg_color(_page_cont.cont->tab_cont[i][j], lv_color_hex(0xD8D8D8), 0);
            lv_obj_set_style_radius(_page_cont.cont->tab_cont[i][j], 10, 0);
            lv_obj_add_event_cb(_page_cont.cont->tab_cont[i][j], _click_cont_cb, LV_EVENT_CLICKED, (void *)&_page_cont.cont->type[i][j]);
            lv_obj_add_style(_page_cont.cont->tab_cont[i][j], &cont_style, 0);

            switch (_page_cont.cont->type[i][j]) {
                case HOME_UPDATA_WEATHER:
                    lv_obj_set_style_bg_color(_page_cont.cont->tab_cont[i][j], lv_color_hex(0x242424), 0);

                    // 日期 - 地理位置
                    label = lv_label_create(_page_cont.cont->tab_cont[i][j]);
                    memset(symbol, 0, sizeof(symbol));
                    module_font->decode(symbol, 58961);
                    sprintf(content, "%s%s%s", "Monday,May 5\n", LV_SYMBOL_OK, " shenzhen");
                    lv_label_set_text(label, content);
                    lv_obj_add_style(label, &label_style, 0);
                    lv_obj_align(label, LV_ALIGN_BOTTOM_MID, -50, -15);

                    // 温度
                    label = lv_label_create(_page_cont.cont->tab_cont[i][j]);
                    lv_label_set_text(label, "25°");
                    lv_obj_add_style(label, &label_style, 0);
                    lv_obj_set_style_text_font(label, font_icon, 0);
                    lv_obj_align(label, LV_ALIGN_TOP_MID, -50, 10);

                    // 天气
                    lv_obj_t *cont = lv_obj_create(_page_cont.cont->tab_cont[i][j]);
                    lv_obj_set_size(cont, 100, 130);
                    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
                    lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
                    lv_obj_set_style_bg_color(cont, lv_color_hex(0x4cb2ac), 0);
                    lv_obj_set_align(cont, LV_ALIGN_RIGHT_MID);

                    label = lv_label_create(cont);
                    memset(symbol, 0, sizeof(symbol));
                    module_font->decode(symbol, 58880);
                    lv_label_set_text(label, symbol);
                    lv_obj_add_style(label, &label_style, 0);
                    lv_obj_set_style_text_font(label, font_icon, 0);

                    label = lv_label_create(cont);
                    lv_label_set_text(label, "Cloudy");
                    lv_obj_add_style(label, &label_style, 0);
                    break;

                case HOME_UPDATA_WIFI:
                    lv_obj_set_flex_flow(_page_cont.cont->tab_cont[i][j], LV_FLEX_FLOW_ROW);
                    lv_obj_set_flex_align(_page_cont.cont->tab_cont[i][j], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
                    lv_obj_set_style_pad_column(_page_cont.cont->tab_cont[i][j], 30, 0);

                    lv_obj_t *img = lv_img_create(_page_cont.cont->tab_cont[i][j]);
                    lv_img_set_src(img, "F:/wifi.png");
                    lv_obj_set_size(img, 64, 64);

                    label = lv_label_create(_page_cont.cont->tab_cont[i][j]);
                    lv_label_set_text(label, "WIFI");
                    lv_obj_add_style(label, &label_style, 0);
                    break;

                case HOME_UPDATA_MP3:
                    lv_obj_set_flex_flow(_page_cont.cont->tab_cont[i][j], LV_FLEX_FLOW_ROW);
                    lv_obj_set_flex_align(_page_cont.cont->tab_cont[i][j], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
                    lv_obj_set_style_pad_column(_page_cont.cont->tab_cont[i][j], 30, 0);

                    lv_obj_t *img1 = lv_img_create(_page_cont.cont->tab_cont[i][j]);
                    lv_img_set_src(img1, "F:/mp3.png");
                    lv_obj_set_size(img1, 64, 64);

                    label = lv_label_create(_page_cont.cont->tab_cont[i][j]);
                    lv_label_set_text(label, "Mp3");
                    lv_obj_add_style(label, &label_style, 0);
                    break;

                case HOME_UPDATA_SETTING:
                    lv_obj_set_flex_flow(_page_cont.cont->tab_cont[i][j], LV_FLEX_FLOW_ROW);
                    lv_obj_set_flex_align(_page_cont.cont->tab_cont[i][j], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
                    lv_obj_set_style_pad_column(_page_cont.cont->tab_cont[i][j], 30, 0);

                    lv_obj_t *img2 = lv_img_create(_page_cont.cont->tab_cont[i][j]);
                    lv_img_set_src(img2, "F:/setting.png");
                    lv_obj_set_size(img2, 64, 64);

                    label = lv_label_create(_page_cont.cont->tab_cont[i][j]);
                    lv_label_set_text(label, "Setting");
                    lv_obj_add_style(label, &label_style, 0);
                    break;

                default:
                    break;
            }
        }
    }

    // 监听滑动事件
    lv_obj_add_event_cb(_page_cont.tabview, _tabview_gesture_cb, LV_EVENT_VALUE_CHANGED, NULL);

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGI(TAG, "home_page_deinit");

    int ret = -1;
    if (_page_cont.tabview != NULL) {
        lv_obj_del(_page_cont.tabview);
        _page_cont.tabview = NULL;
        ret = 0;
    }

    return ret;
}

static void _page_updata(int type, const char *content)
{
    ESP_LOGI(TAG, "home_page_updata type: %d", type);
}

static module_page_t _home_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *home_page_handle(void)
{
    return &_home_page;
}