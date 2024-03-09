/*** 
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2024-01-04 11:00:46
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-04 14:18:56
 * @FilePath: \esp32\components\engine\src\nodemcujs_ui.h
 * @Description: 
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */
#ifndef __NODEMCUJS_UI_H__
#define __NODEMCUJS_UI_H__

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

/* ***************************************ui 操作*************************************** */
typedef struct {
    const char *type;
    lv_obj_t *(*create)(lv_obj_t *parent);
    void (*set_text)(lv_obj_t *obj, const char *text);
    // ... 其他操作函数 ...
} ui_lvgl_control_t;

typedef struct {
    const char *event;
    lv_event_code_t code;
} ui_lvgl_event_type_t;

/* ***************************************样式属性*************************************** */
typedef struct {
    const char *style;
    void (*coord)(struct _lv_obj_t *obj, lv_coord_t value, lv_style_selector_t selector);
    void (*color)(struct _lv_obj_t *obj, lv_color_t value, lv_style_selector_t selector);
    void (*opa)(struct _lv_obj_t *obj, uint8_t value, lv_style_selector_t selector);
    void (*ibool)(struct _lv_obj_t *obj, bool value, lv_style_selector_t selector);
    void (*flex_align)(struct _lv_obj_t *obj, lv_flex_align_t value, lv_style_selector_t selector);
    void (*other_32)(struct _lv_obj_t *obj, uint32_t value, lv_style_selector_t selector);
    void (*other_16)(struct _lv_obj_t *obj, uint16_t value, lv_style_selector_t selector);
    void (*src)(struct _lv_obj_t *obj, const void *value, lv_style_selector_t selector);
    void (*font)(struct _lv_obj_t *obj, const lv_font_t *value, lv_style_selector_t selector);
    void (*flex_flow)(struct _lv_obj_t *obj, lv_flex_flow_t value, lv_style_selector_t selector);
    void (*filter)(struct _lv_obj_t *obj, const lv_color_filter_dsc_t *value, lv_style_selector_t selector);
    const char *value_type;
    const char *fun_type;
    const char *desc;
} ui_lvgl_style_t;

typedef struct {
    const char *type;
    lv_state_t selector;
} ui_style_selector_t;

typedef struct {
    const char *type;
    lv_flex_align_t align;
} ui_style_flex_align_t;

typedef struct {
    const char *type;
    lv_flex_flow_t flow;
} ui_style_flex_flow_t;

ui_lvgl_control_t *get_lvgl_control(const char *type);
ui_lvgl_style_t *get_lvgl_style_control(const char *style);
lv_event_code_t get_lvgl_event_type(const char *event);
lv_flex_align_t get_lvgl_style_flex_align(const char *type);
lv_flex_flow_t get_lvgl_style_flex_flow(const char *type);

#endif /* __NODEMCUJS_UI_H__ */
