/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 10:52:15
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-05 14:58:19
 * @FilePath: \esp32\components\module\gui.h
 * @Description: lvgl-module 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_GUI_H__
#define __MODULE_GUI_H__

#ifdef __cplusplus
extern "C" {
#endif

#define GUI_THREAD_STACK (1024 * 5)
#define GUI_THREAD_PRIORITY (tskIDLE_PRIORITY + 5)
#define LV_TICK_PERIOD_MS 1

typedef void (*gui_init_t)(void);

typedef struct {
    gui_init_t init;
} module_gui_t;

module_gui_t *module_gui_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_GUI_H__ */