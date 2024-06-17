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
    uint32_t rate;
    uint32_t bits;
    int time;
} module_recode_config_t;

typedef int (*recode_start_t)(module_recode_config_t *config);
typedef int (*recode_stop_t)(void);

typedef struct {
    recode_start_t start;
    recode_stop_t stop;
} module_recode_t;

module_recode_t *module_recode_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_RECODE_H__ */
