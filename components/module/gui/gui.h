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

#define GUI_THREAD_STACK (1024 * 4)
#define GUI_THREAD_PRIORITY (configMAX_PRIORITIES - 6)
#define LV_TICK_PERIOD_MS 5

typedef void (*gui_init_t)(void);
typedef void (*gui_lock_t)(void);
typedef void (*gui_unlock_t)(void);

typedef struct {
    gui_init_t init;
    gui_lock_t lock;
    gui_unlock_t unlock;
} module_gui_t;

module_gui_t *module_gui_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_GUI_H__ */