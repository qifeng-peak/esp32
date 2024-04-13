/*** 
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-12 20:59:10
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-12 21:12:51
 * @FilePath: \esp32\components\module\recode\recode.h
 * @Description: 
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef __MODULE_RECODE_H__
#define __MODULE_RECODE_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char *path;
    int rate;
    int time;
} module_recode_config_t;

typedef int (*recode_init_t)(void);
typedef int (*recode_deinit_t)(void);
typedef int (*recode_start_t)(module_recode_config_t *config);
typedef int (*recode_stop_t)(void);
typedef int (*recode_play_t)(const char *name);

typedef struct {
    recode_init_t init;
    recode_deinit_t deinit;
    recode_start_t start;
    recode_stop_t stop;
    recode_play_t play;
} module_recode_t;

module_recode_t *module_recode_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_RECODE_H__ */
