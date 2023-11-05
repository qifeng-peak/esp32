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

#define GUI_THREAD_STACK (1024 * 8)
#define GUI_THREAD_PRIORITY (5)
#define LV_TICK_PERIOD_MS 1

class ModuleGui {
  private:
  public:
    ModuleGui();
    ~ModuleGui(){};

    void init();
};

extern ModuleGui gui;

#endif /* __MODULE_GUI_H__ */