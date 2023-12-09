/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 09:47:25
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-24 13:43:42
 * @FilePath: \esp32\main\main.c
 * @Description: main 函数
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include "module.h"

static int sys_used_cmd(int argc, char **argv)
{
    char *CPU_RunInfo;

    CPU_RunInfo = malloc(512);
    if (CPU_RunInfo == NULL) {
        printf("内存申请失败\r\n");
    }
    memset(CPU_RunInfo, 0, 512);

    vTaskGetRunTimeStats((char *)CPU_RunInfo);

    printf("任务名          运行计数      利用率\r\n");
    printf("%s", CPU_RunInfo);
    printf("---------------------------------------------\r\n\n");
    free(CPU_RunInfo);

    return 0;
}

void app_main(void)
{
    module_init();
    module_t *module = module_get_handle();
    module->wifi.init();
    module->spiffs.init();
    // module->spiffs.test();

    module->gui.init();
    module->command.init();
    module->command.command_register("sys_used", "获取各任务的cpu使用率", NULL, sys_used_cmd);
}
