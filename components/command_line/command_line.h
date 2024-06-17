/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-17 16:47:11
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-17 16:48:29
 * @FilePath: \esp32\components\command_line\command_line.h
 * @Description: console 命令行 - 头文件
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __COMMAND_LINE_H__
#define __COMMAND_LINE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "esp_console.h"

typedef void (*command_init_t)(void);
typedef void (*command_deinit_t)(void);
typedef void (*command_on_t)(const char *command, const char *help, const char *hint, esp_console_cmd_func_t func);

typedef struct {
    command_init_t init;
    command_deinit_t deinit;
    command_on_t command_register;
} module_command_t;

module_command_t *module_command_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __COMMAND_LINE_H__ */
