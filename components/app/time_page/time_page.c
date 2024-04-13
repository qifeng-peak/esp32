/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-27 20:14:06
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-12-30 11:25:33
 * @FilePath: \esp32\components\app\time_page\time_page.c
 * @Description: 首屏展示
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module.h"
#include "time_page.h"

typedef struct {
    lv_obj_t *main_cont;
} time_page_cont_t;

static const char *TAG = "time page";
static time_page_cont_t _page_cont;

static void _event_cb(lv_event_t *e)
{
    ESP_LOGW(TAG, "event click.");
    module_t *module = module_get_handle();
    module->app.time.deinit();
    module->app.home.init();
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "time page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGE(TAG, "time page is init.");
        return -1;
    }

    static lv_style_t cont_style;
    lv_style_init(&cont_style);
    lv_style_set_pad_all(&cont_style, 0);
    lv_style_set_bg_color(&cont_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_opa(&cont_style, LV_OPA_COVER);
    lv_style_set_border_width(&cont_style, 0);
    lv_style_set_radius(&cont_style, 0);

    module_t *module = module_get_handle();

    module->gui.lock();
    _page_cont.main_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(_page_cont.main_cont, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));
    lv_obj_set_align(_page_cont.main_cont, LV_ALIGN_CENTER);
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);
    lv_obj_add_event_cb(_page_cont.main_cont, _event_cb, LV_EVENT_CLICKED, NULL);
    module->gui.unlock();

    module->gui.lock();
    lv_obj_t *img = lv_img_create(_page_cont.main_cont);
    lv_img_set_src(img, "F:/week/Monday.png");
    lv_obj_set_size(img, 240, 240);
    lv_obj_add_style(img, &cont_style, 0);
    module->gui.unlock();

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

static module_page_t _time_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *time_page_handle(void)
{
    return &_time_page;
}
