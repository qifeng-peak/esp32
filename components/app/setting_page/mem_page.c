/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-09 21:20:42
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 21:20:56
 * @FilePath: \esp32\components\app\mem_page\mem_page.c
 * @Description: 内存页面
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module.h"
#include "mem_page.h"

typedef struct {
    lv_obj_t *main_cont;
    lv_coord_t *ser1_array;
    lv_coord_t *ser2_array;
} mem_page_cont_t;

static const char *TAG = "mem page";
static mem_page_cont_t _page_cont;

static void _draw_event_cb(lv_event_t *e)
{
    mem_page_type_t type = (mem_page_type_t)e->user_data;
    module_t *module = module_get_handle();

    if (type == MEM_UPDATA_BACK) {
        mem_page_handle()->deinit();
        module->app.home.init();
    } else if (type == MEM_UPDATA_CHART) {
        lv_obj_draw_part_dsc_t *dsc = lv_event_get_draw_part_dsc(e);
        if (!lv_obj_draw_part_check_type(dsc, &lv_chart_class, LV_CHART_DRAW_PART_TICK_LABEL)) return;

        if (dsc->id == LV_CHART_AXIS_PRIMARY_X && dsc->text) {
            const char *month[] = { "gui", "wifi", "sntp", "app", "IDLE" };
            lv_snprintf(dsc->text, dsc->text_length, "%s", month[dsc->value]);
        }
    }
}

static int _page_init(void)
{
    ESP_LOGD(TAG, "mem page init.");
    if (_page_cont.main_cont != NULL) {
        ESP_LOGD(TAG, "mem page is init...");
        return -1;
    }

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
    lv_obj_add_style(_page_cont.main_cont, &cont_style, 0);

    // 返回按钮
    lv_obj_t *back_cont = lv_btn_create(_page_cont.main_cont);
    lv_obj_set_size(back_cont, 100, 30);
    lv_obj_set_style_radius(back_cont, 10, 0);
    lv_obj_set_style_bg_color(back_cont, lv_color_hex(0xFFFFFF), 0);
    lv_obj_add_style(back_cont, &cont_style, 0);
    lv_obj_add_event_cb(back_cont, _draw_event_cb, LV_EVENT_CLICKED, (void *)MEM_UPDATA_BACK);

    lv_obj_t *label = lv_label_create(back_cont);
    lv_label_set_text(label, "< mem info");
    lv_obj_set_style_text_color(label, lv_color_hex(0x2D54F0), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *chart = lv_chart_create(_page_cont.main_cont);
    lv_obj_set_size(chart, 220, 200);
    lv_obj_set_style_bg_opa(chart, LV_OPA_0, 0);
    lv_obj_add_style(chart, &cont_style, 0);
    lv_chart_set_type(chart, LV_CHART_TYPE_BAR);
    lv_chart_set_point_count(chart, 5);
    lv_obj_add_event_cb(chart, _draw_event_cb, LV_EVENT_DRAW_PART_BEGIN, (void *)MEM_UPDATA_CHART);

    lv_chart_set_axis_tick(chart, LV_CHART_AXIS_PRIMARY_X, 10, 5, 5, 2, true, 50);
    lv_chart_set_zoom_x(chart, 350);

    lv_chart_series_t *ser1 = lv_chart_add_series(chart, lv_color_hex(0xFFFFFF), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_series_t *ser2 = lv_chart_add_series(chart, lv_color_hex(0x4eb2ac), LV_CHART_AXIS_SECONDARY_Y);

    _page_cont.ser1_array = lv_chart_get_y_array(chart, ser1);
    _page_cont.ser1_array[0] = 31;
    _page_cont.ser1_array[1] = 66;
    _page_cont.ser1_array[2] = 10;
    _page_cont.ser1_array[3] = 89;
    _page_cont.ser1_array[4] = 63;

    _page_cont.ser2_array = lv_chart_get_y_array(chart, ser2);
    _page_cont.ser2_array[0] = 92;
    _page_cont.ser2_array[1] = 71;
    _page_cont.ser2_array[2] = 61;
    _page_cont.ser2_array[3] = 15;
    _page_cont.ser2_array[4] = 21;

    lv_chart_refresh(chart);

    return 0;
}

static int _page_deinit(void)
{
    ESP_LOGD(TAG, "mem page deinit.");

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

static module_page_t _mem_page = {
    .init = _page_init,
    .deinit = _page_deinit,
    .updata = _page_updata
};

module_page_t *mem_page_handle(void)
{
    return &_mem_page;
}
