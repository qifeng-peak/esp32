/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-05 22:09:36
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-11 17:52:04
 * @FilePath: \esp32\components\module\gui.c
 * @Description: lvgl-module
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "esp_log.h"

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#include "lvgl_helpers.h"

#include "app.h"
#include "gui.h"

static const char *TAG = "gui";
static SemaphoreHandle_t _xGuiSemaphore;

static void _module_gui_tick_task(void *arg)
{
    (void)arg;
    lv_tick_inc(LV_TICK_PERIOD_MS);
}

static void _module_gui_task(void *pvParameter)
{
    (void)pvParameter;
    _xGuiSemaphore = xSemaphoreCreateMutex();

    lv_init();

    /* Initialize SPI or I2C bus used by the drivers */
    lvgl_driver_init();

    /* Initialize draw buffer */
    static lv_disp_draw_buf_t draw_buf_dsc_2;
    static lv_color_t buf_2_1[DISP_BUF_SIZE];
    static lv_color_t buf_2_2[DISP_BUF_SIZE];
    lv_disp_draw_buf_init(&draw_buf_dsc_2, buf_2_1, buf_2_2, DISP_BUF_SIZE);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LV_HOR_RES_MAX;
    disp_drv.ver_res = LV_VER_RES_MAX;
    disp_drv.flush_cb = disp_driver_flush;
    disp_drv.draw_buf = &draw_buf_dsc_2;
    lv_disp_drv_register(&disp_drv);

    /* Create and start a periodic timer interrupt to call lv_tick_inc */
    esp_timer_create_args_t periodic_timer_args = {
        .name = (const char *)"gui",
        .callback = &_module_gui_tick_task
    };
    esp_timer_handle_t periodic_timer;
    ESP_ERROR_CHECK(esp_timer_create(&periodic_timer_args, &periodic_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(periodic_timer, LV_TICK_PERIOD_MS * 1000));

    /* Create the app application */
    module_app_t *app = module_app_handle();
    app->init();

    while (1) {
        /* Delay 1 tick assumes FreeRTOS tick is 10ms */
        vTaskDelay(pdMS_TO_TICKS(10));

        /* Try to take the semaphore, call lvgl related function on success */
        if (pdTRUE == xSemaphoreTake(_xGuiSemaphore, portMAX_DELAY)) {
            lv_task_handler();
            xSemaphoreGive(_xGuiSemaphore);
        }
    }

    vTaskDelete(NULL);
}

static void _module_gui_init(void)
{
    ESP_LOGW(TAG, "gui init...");
    xTaskCreate(_module_gui_task, "_module_gui_task", GUI_THREAD_STACK, NULL, GUI_THREAD_PRIORITY, NULL);
}

static module_gui_t module_gui = {
    .init = _module_gui_init
};

module_gui_t *module_gui_handle(void)
{
    return &module_gui;
}
