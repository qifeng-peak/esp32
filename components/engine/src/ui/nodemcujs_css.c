/*
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2024-01-03 17:13:28
 * @LastEditors: songqifeng songqifeng@gurobot.com
 * @LastEditTime: 2024-01-04 21:02:54
 * @FilePath: \esp32\components\engine\src\ui\nodemcujs_css.c
 * @Description:
 *
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>

#include "nodemcujs_ui.h"
#include "nodemcujs_css.h"

#define MAX_LINE_LENGTH 1000

void nodemcujs_set_style_css(cJSON *json, lv_obj_t *obj, const char *attr)
{
    printf(">>>>>>>>>> nodemcujs_set_style_css attr: %s\n", attr);

    char *attr_item = malloc(strlen(attr) + 1);
    sprintf(attr_item, "%s%s", ".", attr);

    cJSON *class = cJSON_GetObjectItem(json, attr_item);
    if (class != NULL && cJSON_IsObject(class)) {
        cJSON *item = class->child;

        while (item != NULL) {
            const char *attrName = item->string;
            printf("attrName = %s\n", attrName);

            // ui_lvgl_style_t *style_func = get_lvgl_style_control(attrName);
            // style_func.
            item = item->next;
        }
    }

    free(attr_item);
}

cJSON *nodemcujs_load_css(const char *path)
{
    cJSON *json = cJSON_CreateObject();
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Failed to open file: %s\n", path);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Remove leading and trailing whitespaces
        char *trimmedLine = strtok(line, " \t\n");
        if (trimmedLine == NULL) {
            continue;
        }

        // Check if the line is a CSS selector
        if (trimmedLine[0] == '.') {
            cJSON *selector = cJSON_CreateObject();
            cJSON_AddItemToObject(json, trimmedLine, selector);

            // Parse the properties inside the selector
            while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
                char *property = strtok(line, ":");
                char *value = strtok(NULL, ";\n");
                if (property == NULL || value == NULL) {
                    break;
                }

                // Remove leading and trailing whitespaces
                char *trimmedProperty = strtok(property, " \t");
                char *trimmedValue = strtok(value, " \t");
                if (trimmedProperty == NULL || trimmedValue == NULL) {
                    break;
                }

                // Add the property-value pair to the selector object
                cJSON_AddStringToObject(selector, trimmedProperty, trimmedValue);
            }
        }
    }

    fclose(file);
    return json;
}
