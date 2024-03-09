/*** 
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2024-01-03 17:13:33
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-04 21:08:16
 * @FilePath: \esp32\components\engine\src\ui\nodemcujs_css.h
 * @Description: 
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef __NODEMCUJS_CSS_H__
#define __NODEMCUJS_CSS_H__

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#include "cJSON.h"

void nodemcujs_set_style_css(cJSON *json, lv_obj_t *obj, const char *attr);
cJSON *nodemcujs_load_css(const char *path);

#endif /* __NODEMCUJS_CSS_H__ */
