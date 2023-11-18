/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 09:47:25
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-18 11:05:28
 * @FilePath: \esp32\main\main.c
 * @Description: main 函数
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "module/module.h"

void app_main(void)
{
    module_init();
    module_t *module = module_get_handle();
    module->spiffs.init();
    // module->spiffs.test();

    module->gui.init();
    module->command.init();
}
