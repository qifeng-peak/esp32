/*
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2024-01-04 11:01:48
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-06 20:34:58
 * @FilePath: \esp32\components\engine\src\nodemcujs_ui.c
 * @Description: 
 * 
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#include "module/gui/gui.h"
#include "module/font/font.h"
#include "nodemcujs_ui.h"

// flex align 映射
static const ui_style_flex_align_t lvgl_style_flex_align_controls[] = {
    { "flex-start",     LV_FLEX_ALIGN_START },
    { "flex-end	",      LV_FLEX_ALIGN_END },
    { "center",         LV_FLEX_ALIGN_CENTER },
    { "stretch",        LV_FLEX_ALIGN_SPACE_EVENLY },
    { "space_around",   LV_FLEX_ALIGN_SPACE_AROUND },
    { "space_between",  LV_FLEX_ALIGN_SPACE_BETWEEN }
};

// flex flow 映射
static const ui_style_flex_flow_t lvgl_style_flex_folw_controls[] = {
    { "row nowrap",             LV_FLEX_FLOW_ROW },
    { "column nowrap",          LV_FLEX_FLOW_COLUMN },
    { "row wrap",               LV_FLEX_FLOW_ROW_WRAP },
    { "column wrap",            LV_FLEX_FLOW_COLUMN_WRAP },
    { "row-reverse nowrap",     LV_FLEX_FLOW_ROW_REVERSE },
    { "column-reverse nowrap",  LV_FLEX_FLOW_COLUMN_REVERSE },
    { "row-reverse wrap",       LV_FLEX_FLOW_ROW_WRAP_REVERSE },
    { "column-reverse wrap",    LV_FLEX_FLOW_COLUMN_WRAP_REVERSE },
};

// 样式操作函数映射
static const ui_lvgl_style_t lvgl_style_controls[] = {
    { "width",             lv_obj_set_style_width,             NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "min-width",         lv_obj_set_style_min_width,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "max-width",         lv_obj_set_style_max_width,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "height",            lv_obj_set_style_height,            NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "min-height",        lv_obj_set_style_min_height,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "max-height",        lv_obj_set_style_max_height,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "x",                 lv_obj_set_style_x,                 NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "y",                 lv_obj_set_style_y,                 NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "transform-width",   lv_obj_set_style_transform_width,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "transform-height",  lv_obj_set_style_transform_height,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "translate-x",       lv_obj_set_style_translate_x,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "translate-y",       lv_obj_set_style_translate_y,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "transform-zoom",    lv_obj_set_style_transform_zoom,    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "transform-angle",   lv_obj_set_style_transform_angle,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "pad-top",           lv_obj_set_style_pad_top,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "pad-bottom",        lv_obj_set_style_pad_bottom,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "pad-left",          lv_obj_set_style_pad_left,          NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "pad-right",         lv_obj_set_style_pad_right,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "pad-row",           lv_obj_set_style_pad_row,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "pad-column",        lv_obj_set_style_pad_column,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "bg-main-stop",      lv_obj_set_style_bg_main_stop,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "bg-grad-stop",      lv_obj_set_style_bg_grad_stop,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    // { "bg-grad",           lv_obj_set_style_bg_grad,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BG_GRAD", "FUNCP_IN_P_INT", "" },
    // { "bg-dither-mode",    lv_obj_set_style_bg_dither_mode,    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "DITHER", "FUNCP_IN_P_INT", "" },
    { "border-width",      lv_obj_set_style_border_width,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "outline-width",     lv_obj_set_style_outline_width,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "outline-pad",       lv_obj_set_style_outline_pad,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "outline-width",     lv_obj_set_style_outline_width,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "shadow-width",      lv_obj_set_style_shadow_width,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "shadow-ofs-x",      lv_obj_set_style_shadow_ofs_x,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "shadow-ofs-y",      lv_obj_set_style_shadow_ofs_y,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "shadow-spread",     lv_obj_set_style_shadow_spread,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "line-width",        lv_obj_set_style_line_width,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "line-dash-width",   lv_obj_set_style_line_dash_width,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "line-dash-gap",     lv_obj_set_style_line_dash_gap,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "arc-width",         lv_obj_set_style_arc_width,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "text-letter-space", lv_obj_set_style_text_letter_space, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "text-line-space",   lv_obj_set_style_text_line_space,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "radius",            lv_obj_set_style_radius,            NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "padding-top",       lv_obj_set_style_pad_top,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "padding-bottom",    lv_obj_set_style_pad_bottom,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "padding-left",      lv_obj_set_style_pad_left,          NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "padding-right",     lv_obj_set_style_pad_right,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "top",               lv_obj_set_style_x,                 NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "left",              lv_obj_set_style_y,                 NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "UNIT", "FUNCP_IN_P_INT", "" },
    { "background-color",  NULL, lv_obj_set_style_bg_color,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "line-color",        NULL, lv_obj_set_style_line_color,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "arc-color",         NULL, lv_obj_set_style_arc_color,      NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "color",             NULL, lv_obj_set_style_text_color,     NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "shadow-color",      NULL, lv_obj_set_style_shadow_color,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "img-recolor",       NULL, lv_obj_set_style_img_recolor,    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "outline-color",     NULL, lv_obj_set_style_outline_color,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "background",        NULL, lv_obj_set_style_bg_color,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "bg-color",          NULL, lv_obj_set_style_bg_color,       NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "bg-grad-color",     NULL, lv_obj_set_style_bg_grad_color,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "bg-img-recolor",    NULL, lv_obj_set_style_bg_img_recolor, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_INT", "" },
    { "border-color",      NULL, lv_obj_set_style_border_color,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "COLOR", "FUNCP_IN_P_C", "" },
    { "shadow-opa",        NULL, NULL, lv_obj_set_style_shadow_opa,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "img-opa",           NULL, NULL, lv_obj_set_style_img_opa,            NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "img-recolor-opa",   NULL, NULL, lv_obj_set_style_img_recolor_opa,    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "line-opa",          NULL, NULL, lv_obj_set_style_line_opa,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "text-opa",          NULL, NULL, lv_obj_set_style_text_opa,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "opa",               NULL, NULL, lv_obj_set_style_opa,                NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "color-filter-opa",  NULL, NULL, lv_obj_set_style_color_filter_opa,   NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "border-opa",        NULL, NULL, lv_obj_set_style_border_opa,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "bg-img-opa",        NULL, NULL, lv_obj_set_style_bg_img_opa,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "bg-img-recolor-opa",NULL, NULL, lv_obj_set_style_bg_img_recolor_opa, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "outline-opa",       NULL, NULL, lv_obj_set_style_outline_opa,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "bg-opa",            NULL, NULL, lv_obj_set_style_bg_opa,             NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "align",             NULL, NULL, lv_obj_set_style_align,              NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "ALIGN", "FUNCP_IN_P_INT", "" },
    { "bg-grad-dir",       NULL, NULL, lv_obj_set_style_bg_grad_dir,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "GRAD_DIR", "FUNCP_IN_P_INT", "" },
    { "border-side",       NULL, NULL, lv_obj_set_style_border_side,        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BORDER_SIDE", "FUNCP_IN_P_INT", "" },
    { "text-decor",        NULL, NULL, lv_obj_set_style_text_decor,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "TEXT_DECOR", "FUNCP_IN_P_INT", "" },
    { "text-align",        NULL, NULL, lv_obj_set_style_text_align,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "TEXT_ALIGN", "FUNCP_IN_P_INT", "" },
    { "blend-mode",        NULL, NULL, lv_obj_set_style_blend_mode,         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BLEND_MODE", "FUNCP_IN_P_INT", "" },
    { "flex-grow",         NULL, NULL, lv_obj_set_style_flex_grow,          NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "base-dir",          NULL, NULL, lv_obj_set_style_base_dir,           NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BASE_DIR", "FUNCP_IN_P_INT", "" },
    { "line-rounded",      NULL, NULL, NULL, lv_obj_set_style_line_rounded, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BOOL", "FUNCP_IN_P_INT", "" },
    { "arc-rounded",       NULL, NULL, NULL, lv_obj_set_style_arc_rounded,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BOOL", "FUNCP_IN_P_INT", "" },
    { "border-post",       NULL, NULL, NULL, lv_obj_set_style_border_post,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BOOL", "FUNCP_IN_P_INT", "" },
    { "clip-corner",       NULL, NULL, NULL, lv_obj_set_style_clip_corner,  NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BOOL", "FUNCP_IN_P_INT", "" },
    { "bg-img-tiled",      NULL, NULL, NULL, lv_obj_set_style_bg_img_tiled, NULL, NULL, NULL, NULL, NULL, NULL, NULL, "BOOL", "FUNCP_IN_P_INT", "" },
    { "flex-main-place",   NULL, NULL, NULL, NULL, lv_obj_set_style_flex_main_place,  NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "cross-place",       NULL, NULL, NULL, NULL, lv_obj_set_style_flex_cross_place, NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "flex-track-place",  NULL, NULL, NULL, NULL, lv_obj_set_style_flex_track_place, NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "justify-content",   NULL, NULL, NULL, NULL, lv_obj_set_style_flex_main_place,  NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "align-items",       NULL, NULL, NULL, NULL, lv_obj_set_style_flex_cross_place, NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "align-content",     NULL, NULL, NULL, NULL, lv_obj_set_style_flex_track_place, NULL, NULL, NULL, NULL, NULL, NULL, "FLEX_ALIGN", "FUNCP_IN_P_INT", "" },
    { "anim-time",         NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_anim_time,  NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "anim-speed",        NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_anim_speed, NULL, NULL, NULL, NULL, NULL, "INTEGER", "FUNCP_IN_P_INT", "" },
    { "display",           NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_layout, NULL, NULL, NULL, NULL, "LAYOUT", "FUNCP_IN_P_INT", "" },
    { "layout",            NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_layout, NULL, NULL, NULL, NULL, "LAYOUT", "FUNCP_IN_P_INT", "" },
    { "bg-img-src",        NULL, NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_bg_img_src,   NULL, NULL, NULL, "IMG_SRC", "FUNCP_IN_P_P", "" },
    { "arc-img-src",       NULL, NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_arc_img_src,  NULL, NULL, NULL, "IMG_SRC", "FUNCP_IN_P_P", "" },
    { "font",              NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_text_font, NULL, NULL, "FONT", "FUNCP_IN_P_P", "" },
    { "flex-flow",         NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_flex_flow, NULL, "FLEX_FLOW", "FUNCP_IN_P_INT", "" },
    { "color-filter-dsc",  NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, lv_obj_set_style_color_filter_dsc, "INTEGER", "FUNCP_IN_P_INT", "" },
};

// lvgl 事件对应的枚举值映射
static const ui_lvgl_event_type_t lvgl_event_controls[] = {
    { "click",                  LV_EVENT_CLICKED },
    { "value-changed",          LV_EVENT_VALUE_CHANGED },
    { "key",                    LV_EVENT_KEY },
    { "pressed",                LV_EVENT_PRESSED },
    { "pressing",               LV_EVENT_PRESSING },
    { "press-lost",             LV_EVENT_PRESS_LOST },
    { "short-clicked",          LV_EVENT_SHORT_CLICKED },
    { "long-pressed",           LV_EVENT_LONG_PRESSED },
    { "long-pressed-repeat",    LV_EVENT_LONG_PRESSED_REPEAT },
    { "released",               LV_EVENT_RELEASED },
    { "scroll-begin",           LV_EVENT_SCROLL_BEGIN },
    { "scroll-end",             LV_EVENT_SCROLL_END },
    { "scroll",                 LV_EVENT_SCROLL },
    { "leave",                  LV_EVENT_LEAVE },
    { "insert",                 LV_EVENT_INSERT },
    { "refresh",                LV_EVENT_REFRESH },
    { "ready",                  LV_EVENT_READY },
    { "cancel",                 LV_EVENT_CANCEL },
    { "size-changed",           LV_EVENT_SIZE_CHANGED },
    { "delete",                 LV_EVENT_DELETE },
    { "style-changed",          LV_EVENT_STYLE_CHANGED },
    { "event-all",              LV_EVENT_ALL },
    { "FOCUSED",                LV_EVENT_FOCUSED },
    { "DEFOCUSED",              LV_EVENT_DEFOCUSED },
    { "GESTURE",                LV_EVENT_GESTURE }
};

// lvgl 控件对应的操作函数映射
static const ui_lvgl_control_t lvgl_controls[] = {
    { "div", lv_obj_create, NULL },
    { "label", lv_label_create, lv_label_set_text },
    { "button", lv_btn_create, NULL }
    // ... 其他控件 ...
};

ui_lvgl_control_t *get_lvgl_control(const char *type)
{
    for (int i = 0; i < sizeof(lvgl_controls) / sizeof(ui_lvgl_control_t); i++) {
        if (strcmp(type, lvgl_controls[i].type) == 0) {
            return (ui_lvgl_control_t *)&lvgl_controls[i];
        }
    }
    return NULL;
}

ui_lvgl_style_t *get_lvgl_style_control(const char *style)
{
    for (int i = 0; i < sizeof(lvgl_style_controls) / sizeof(ui_lvgl_style_t); i++) {
        if (strcmp(style, lvgl_style_controls[i].style) == 0) {
            return (ui_lvgl_style_t *)&lvgl_style_controls[i];
        }
    }
    return NULL;
}

lv_event_code_t get_lvgl_event_type(const char *event)
{
    for (int i = 0; i < sizeof(lvgl_event_controls) / sizeof(ui_lvgl_event_type_t); i++) {
        if (strcmp(event, lvgl_event_controls[i].event) == 0) {
            return lvgl_event_controls[i].code;
        }
    }
    return 0;
}

lv_flex_align_t get_lvgl_style_flex_align(const char *type)
{
    for (int i = 0; i < sizeof(lvgl_style_flex_align_controls) / sizeof(ui_style_flex_align_t); i++) {
        if (strcmp(type, lvgl_style_flex_align_controls[i].type) == 0) {
            return lvgl_style_flex_align_controls[i].align;
        }
    }
    return 0;
}

lv_flex_flow_t get_lvgl_style_flex_flow(const char *type)
{
    for (int i = 0; i < sizeof(lvgl_style_flex_folw_controls) / sizeof(ui_style_flex_flow_t); i++) {
        if (strcmp(type, lvgl_style_flex_folw_controls[i].type) == 0) {
            return lvgl_style_flex_folw_controls[i].flow;
        }
    }
    return 0;
}
