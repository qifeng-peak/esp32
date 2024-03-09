/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-01-01 12:09:18
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-11 20:23:47
 * @FilePath: \esp32\components\engine\src\modules\nodemcujs_module_ui.c
 * @Description: 用来实现 JavaScript 与 C函数之间的绑定
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "esp_log.h"
#include "nodemcujs_def.h"
#include "nodemcujs_string.h"
#include "nodemcujs_binding.h"
#include "nodemcujs_ui.h"
#include "module/gui/gui.h"
#include "module/font/font.h"

static const char *TAG = "engine ui";

static void lv_event_cb(lv_event_t *event)
{
    lv_event_code_t code = lv_event_get_code(event);
    jerry_value_t js_func = (jerry_value_t)lv_event_get_user_data(event);

    if (!js_func)
        return;

    jerry_value_t args[] = {
        jerry_create_number(code)
    };
    jerry_call_function(js_func, jerry_create_undefined(), args, 1);
}

JS_FUNCTION(createDom)
{
    nodemcujs_string_t dom_type = JS_GET_ARG(1, string);
    ui_lvgl_control_t *control = get_lvgl_control(dom_type.data);

    lv_obj_t *create_dom = NULL;
    module_gui_t *gui = module_gui_handle();

    if (jerry_value_is_null(jargv[0])) {
        /* 处理 undefined/null 的情况, 在主容器上创建控件 */
        ESP_LOGD(TAG, "create on lv_scr_act...");

        gui->lock();
        create_dom = control->create(lv_scr_act());
        gui->unlock();
    } else {
        /* 处理其他值的情况，在其父容器上创建 */
        ESP_LOGD(TAG, "create on parent...");

        lv_obj_t *parent_dom = NULL;
        bool has_p = jerry_get_object_native_pointer(jargv[0], (void **)&parent_dom, NULL);
        if (!has_p) {
            return jerry_create_error(JERRY_ERROR_REFERENCE, (jerry_char_t *)"The parent obj is undefiend");
        }

        gui->lock();
        create_dom = control->create(parent_dom);
        gui->unlock();
    }

    ESP_LOGD(TAG, "C send Pointer = %p", create_dom);

    nodemcujs_string_destroy(&dom_type);

    jerry_set_object_native_pointer(jthis, (void *)create_dom, NULL);
    return jerry_create_undefined();
}

JS_FUNCTION(setDomAttr)
{
    lv_obj_t *obj = NULL;
    bool has_p = jerry_get_object_native_pointer(jthis, (void **)&obj, NULL);
    if (!has_p) {
        return jerry_create_error(JERRY_ERROR_REFERENCE, (jerry_char_t *)"setDomAttr parent obj is undefiend");
    }

    nodemcujs_string_t type = JS_GET_ARG(0, string);
    nodemcujs_string_t attr = JS_GET_ARG(1, string);

    ESP_LOGD(TAG, "setDomAttr C recv Pointer = %p, type = %s, attr = %s", obj, type.data, attr.data);

    if (strcmp(type.data, "text") == 0) {
        ui_lvgl_control_t *label_control = get_lvgl_control("label");
        module_gui_t *gui = module_gui_handle();

        gui->lock();
        label_control->set_text(obj, attr.data);
        gui->unlock();
    }

    nodemcujs_string_destroy(&type);
    nodemcujs_string_destroy(&attr);
    return jerry_create_undefined();
}

JS_FUNCTION(setDomStyle)
{
    lv_obj_t *obj = NULL;
    bool has_p = jerry_get_object_native_pointer(jthis, (void **)&obj, NULL);
    if (!has_p) {
        return jerry_create_error(JERRY_ERROR_REFERENCE, (jerry_char_t *)"setDomStyle parent obj is undefiend");
    }

    nodemcujs_string_t type = JS_GET_ARG(0, string);
    nodemcujs_string_t value = {
        .data = NULL,
        .size = 0
    };
    if (jerry_value_is_string(jargv[1])) {
        value = JS_GET_ARG(1, string);
    }

    int selector_enum = JS_GET_ARG(2, number);
    ui_lvgl_style_t *style_control = get_lvgl_style_control(type.data);

    ESP_LOGD(TAG, "setDomStyle C recv Pointer = %p, type = %s, selector_enum = %d", obj, type.data, selector_enum);

    module_gui_t *gui = module_gui_handle();
    gui->lock();

    if (style_control->coord != NULL) {
        ESP_LOGD(TAG, "coord control...");
        style_control->coord(obj, JS_GET_ARG(1, number), selector_enum);
    } else if (style_control->color != NULL) {
        ESP_LOGD(TAG, "color control...");
        uint32_t color_hex = (uint32_t)strtoul(value.data + 1, NULL, 16);
        style_control->color(obj, lv_color_hex(color_hex), selector_enum);
    } else if (style_control->opa != NULL) {
        ESP_LOGD(TAG, "opa control...");
        style_control->opa(obj, JS_GET_ARG(1, number), selector_enum);
    } else if (style_control->ibool != NULL) {
        ESP_LOGD(TAG, "ibool control...");
        style_control->ibool(obj, JS_GET_ARG(1, boolean), selector_enum);
    } else if (style_control->flex_align != NULL) {
        ESP_LOGD(TAG, "flex_align control...");
        lv_flex_align_t align = get_lvgl_style_flex_align(type.data);
        style_control->flex_align(obj, align, selector_enum);
    } else if (style_control->other_32 != NULL) {
        ESP_LOGD(TAG, "other_32 control...");
        style_control->other_32(obj, (uint32_t)JS_GET_ARG(1, number), selector_enum);
    } else if (style_control->other_16 != NULL) {
        ESP_LOGD(TAG, "other_16 control...");
        style_control->other_16(obj, (uint16_t)JS_GET_ARG(1, number), selector_enum);
    } else if (style_control->src != NULL) {
        ESP_LOGD(TAG, "src control...");
        style_control->src(obj, value.data, selector_enum);
    } else if (style_control->font != NULL) {
        ESP_LOGD(TAG, "font control...");
        module_font_t *module_font = module_font_handle();
        lv_font_t *font = (lv_font_t *)module_font->get(JS_GET_ARG(1, number));
        style_control->font(obj, font, selector_enum);
    } else if (style_control->flex_flow != NULL) {
        ESP_LOGD(TAG, "flex_flow control...");
        lv_flex_flow_t flow = get_lvgl_style_flex_flow(type.data);
        style_control->flex_flow(obj, flow, selector_enum);
    } else if (style_control->filter != NULL) {
        ESP_LOGD(TAG, "filter control...");
        // style_control->filter(obj, value, selector_enum);
    }
    gui->unlock();

    nodemcujs_string_destroy(&value);
    return jerry_create_undefined();
}

JS_FUNCTION(setDomEvent)
{
    lv_obj_t *obj = NULL;
    bool has_p = jerry_get_object_native_pointer(jthis, (void **)&obj, NULL);
    if (!has_p) {
        return jerry_create_error(JERRY_ERROR_REFERENCE, (jerry_char_t *)"delDom parent obj is undefiend");
    }

    nodemcujs_string_t evnet_type = JS_GET_ARG(0, string);
    lv_event_code_t code = get_lvgl_event_type(evnet_type.data);

    jerry_value_t js_func = JS_GET_ARG(1, function);
    jerry_value_t event_cb = jerry_acquire_value(js_func);

    ESP_LOGD(TAG, "C recv Pointer = %p, evnet_type = %s, code = %d", obj, evnet_type.data, code);

    lv_obj_add_event_cb(obj, lv_event_cb, code, (void *)event_cb);
    return jerry_create_undefined();
}

JS_FUNCTION(delDom)
{
    lv_obj_t *obj = NULL;
    bool has_p = jerry_get_object_native_pointer(jthis, (void **)&obj, NULL);
    if (!has_p) {
        return jerry_create_error(JERRY_ERROR_REFERENCE, (jerry_char_t *)"delDom parent obj is undefiend");
    }

    lv_obj_del(obj);
    return jerry_create_undefined();
}

jerry_value_t nodemcujs_module_init_ui()
{
    jerry_value_t ui = jerry_create_object();
    jerry_value_t jui = jerry_create_external_function(createDom);
    jerry_value_t prototype = jerry_create_object();

    nodemcujs_jval_set_method(prototype, "setDomAttr", setDomAttr);
    nodemcujs_jval_set_method(prototype, "setDomStyle", setDomStyle);
    nodemcujs_jval_set_method(prototype, "setDomEvent", setDomEvent);
    nodemcujs_jval_set_method(prototype, "delDom", delDom);
    nodemcujs_jval_set_property_jval(jui, "prototype", prototype);
    nodemcujs_jval_set_property_jval(ui, "createDom", jui);

    jerry_release_value(prototype);
    jerry_release_value(jui);
    return ui;
}
