/*
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2023-12-20 15:37:04
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-01-07 15:51:42
 * @FilePath: \esp32\components\engine\engine.c
 * @Description:
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

#include "jerryscript.h"
#include "jerryscript-port.h"
#include "jerryscript-ext/handler.h"

#include "nodemcujs_module.h"
#include "nodemcujs_binding.h"
#include "nodemcujs_js.h"
#include "nodemcujs_def.h"

#include "module/mem/mem.h"
#include "engine.h"

extern void jerry_port_default_set_current_context(jerry_context_t *context_p);
extern jerry_context_t *jerry_port_get_current_context(void);

#define QUEUE_LENGTH 10

static QueueHandle_t xQueue;
static const char *TAG = "engine";

static void *_context_alloc(size_t size, void *cb_data_p)
{
    (void)cb_data_p;
    return malloc(size);
}

static bool _js_run()
{
    bool throws = false;
    jerry_value_t jmain = nodemcujs_jhelper_eval("nodemcujs.js", strlen("nodemcujs.js"),
        nodemcujs_s, nodemcujs_l, false, &throws);

    if (throws) {
        jerry_value_t error = jerry_get_value_from_error(jmain, false);
        jerry_value_t message = jerry_value_to_string(error);
        jerry_size_t size = jerry_get_string_size(message);
        jerry_char_t buffer[size];
        jerry_string_to_utf8_char_buffer(message, buffer, size);
        buffer[size] = '\0';

        ESP_LOGE(TAG, "js run Script Error: %s\n", (char *)buffer);
        jerry_release_value(error);
        jerry_release_value(message);
    }

    jerry_release_value(jmain);
    return !throws;
}

static void _engine_msg_free(engine_msg_t *msg)
{
    if (msg->eval != NULL) {
        free(msg->eval);
    }
}

static void _engine_task(void *pvParameter)
{
    (void)pvParameter;

    xQueue = xQueueCreate(QUEUE_LENGTH, sizeof(engine_msg_t));
    if (xQueue == NULL) {
        printf("Failed to create queue\n");
        vTaskDelete(NULL);
        return;
    }

    /* JERRY_ENABLE_EXTERNAL_CONTEXT */
    jerry_context_t *content = jerry_create_context(CONFIG_MEM_HEAP_AREA_SIZE, _context_alloc, NULL);
    jerry_port_default_set_current_context(content);

    /* Initialize engine */
    jerry_init(JERRY_INIT_EMPTY);

    /* Initialize process */
    const jerry_value_t global = jerry_get_global_object();
    const jerry_value_t process = nodemcujs_module_get("process");
    nodemcujs_jval_set_property_jval(global, "process", process);
    jerry_release_value(global);

    vTaskDelay(pdMS_TO_TICKS(10));
    _js_run();

    engine_msg_t msg;
    while (1) {
        if (xQueueReceive(xQueue, &msg, portMAX_DELAY) == pdTRUE) {
            ESP_LOGI(TAG, "Received %s from queue", msg.eval);

            _engine_msg_free(&msg);
        }
    }
}

static void _engine_init(void)
{
    ESP_LOGI(TAG, "engine init...");

    xTaskCreate(_engine_task, "engine", ENGINE_THREAD_STACK, NULL, ENGINE_THREAD_PRIORITY, NULL);
}

static void _engine_deinit(void)
{
    ESP_LOGI(TAG, "engine deinit...");

    jerry_cleanup();
    free(jerry_port_get_current_context());
    vQueueDelete(xQueue);
    vTaskDelete(NULL);
}

static void _engine_send(engine_msg_t *msg)
{
    if (xQueue == NULL) {
        ESP_LOGE(TAG, "xQueue is no create.");
        return;
    }

    if (xQueueSend(xQueue, msg, portMAX_DELAY) == pdTRUE) {
        ESP_LOGI(TAG, "Sent succ to queue.");
    }
}

static engine_t _engine = {
    .init = _engine_init,
    .deinit = _engine_deinit,
    .send = _engine_send
};

engine_t *engine_get_handle(void)
{
    return &_engine;
}
