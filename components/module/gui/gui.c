/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-24 23:04:00
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-01-03 17:10:43
 * @FilePath: \esp32\components\module\gui\gui.c
 * @Description: lvgl-module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_heap_caps.h"
#include "esp_log.h"

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#include "lvgl_helpers.h"

#include "app.h"
#include "module/font/font.h"
#include "engine.h"
#include "gui.h"

#define USE_JS_ENGINE_RUN_APP 0     // 是否使用js引擎运行app

static const char *TAG = "module gui";
static SemaphoreHandle_t _gui_semaphore = NULL;

static void _module_gui_tick_task(void *arg)
{
    (void)arg;
    lv_tick_inc(LV_TICK_PERIOD_MS);
}

static void _module_gui_task(void *pvParameter)
{
    (void)pvParameter;
    _gui_semaphore = xSemaphoreCreateMutex();

    lv_init();

    /* Initialize SPI or I2C bus used by the drivers */
    lvgl_driver_init();

    /* Initialize draw buffer */
    static lv_disp_draw_buf_t draw_buf_dsc_2;
    lv_color_t *buf_2_1 = heap_caps_malloc(DISP_BUF_SIZE * sizeof(lv_color_t), MALLOC_CAP_DMA);
    assert(buf_2_1);
    lv_color_t *buf_2_2 = heap_caps_malloc(DISP_BUF_SIZE * sizeof(lv_color_t), MALLOC_CAP_DMA);
    assert(buf_2_2);
    lv_disp_draw_buf_init(&draw_buf_dsc_2, buf_2_1, buf_2_2, DISP_BUF_SIZE);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LV_HOR_RES_MAX;
    disp_drv.ver_res = LV_VER_RES_MAX;
    disp_drv.flush_cb = disp_driver_flush;
    disp_drv.draw_buf = &draw_buf_dsc_2;
    lv_disp_drv_register(&disp_drv);

    /* Initialize touch driver */
#ifdef CONFIG_LV_I2C_TOUCH
    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.read_cb = touch_driver_read;
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    lv_indev_drv_register(&indev_drv);
#endif

    /* Create and start a periodic timer interrupt to call lv_tick_inc */
    esp_timer_create_args_t periodic_timer_args = {
        .name = TAG,
        .callback = &_module_gui_tick_task
    };
    esp_timer_handle_t periodic_timer;
    ESP_ERROR_CHECK(esp_timer_create(&periodic_timer_args, &periodic_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(periodic_timer, LV_TICK_PERIOD_MS * 1000));

    /* Create the app application */
    module_font_t *font = module_font_handle();
    font->init(FONT_TIME);
    vTaskDelay(pdMS_TO_TICKS(10));
    font->init(FONT_MAIN);
    vTaskDelay(pdMS_TO_TICKS(10));
    font->init(FONT_ICON);
    vTaskDelay(pdMS_TO_TICKS(10));

#if USE_JS_ENGINE_RUN_APP
    /* Initialize engine */
    engine_t *engine = engine_get_handle();
    engine->init();
#else
    /* nomal lvgl app */
    module_app_t *app = module_app_handle();
    app->init();
#endif

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(10));

        if (pdTRUE == xSemaphoreTake(_gui_semaphore, portMAX_DELAY)) {
            lv_task_handler();
            xSemaphoreGive(_gui_semaphore);
        }
    }

    heap_caps_free(buf_2_1);
    heap_caps_free(buf_2_2);
    vTaskDelete(NULL);
}

static void _module_gui_init(void)
{
    ESP_LOGW(TAG, "gui init...");
    xTaskCreate(_module_gui_task, TAG, GUI_THREAD_STACK, NULL, GUI_THREAD_PRIORITY, NULL);
}

static int _module_gui_lock(void)
{
    return xSemaphoreTake(_gui_semaphore, portMAX_DELAY);
}

static int _module_gui_unlock(void)
{
    return xSemaphoreGive(_gui_semaphore);
}

static module_gui_t _module_gui = {
    .init = _module_gui_init,
    .lock = _module_gui_lock,
    .unlock = _module_gui_unlock
};

module_gui_t *module_gui_handle(void)
{
    return &_module_gui;
}
