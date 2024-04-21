/***
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2024-04-19 21:09:33
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-04-19 21:16:56
 * @FilePath: \esp32\components\module\websocket\module_websocket.h
 * @Description: websocket
 * @
 * @Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#ifndef __MODULE_WEBSOCKET_H__
#define __MODULE_WEBSOCKET_H__

#ifdef __cplusplus
extern "C" {
#endif

#define MODULE_WEBSOCKET_THREAD_STACK (1024 * 5)
#define MODULE_WEBSOCKET_THREAD_PRIORITY (configMAX_PRIORITIES - 5)

typedef enum {
    MODULE_WEBSOCKET_SEND_DATA,
    MODULE_WEBSOCKET_CONNECT,
    MODULE_WEBSOCKET_DISCONNECT
} module_websocket_msg_type_t;

typedef struct {
    module_websocket_msg_type_t type;
    char *data;
    int data_len;
} module_websocket_msg_t;

typedef int (*websocket_connect_t)(void);
typedef int (*websocket_disconnect_t)(void);
typedef int (*websocket_send_t)(module_websocket_msg_t *msg);

typedef struct {
    websocket_connect_t connect;
    websocket_disconnect_t disconnect;
    websocket_send_t send;
} module_websocket_t;

module_websocket_t *module_websocket_handle(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODULE_WEBSOCKET_H__ */
