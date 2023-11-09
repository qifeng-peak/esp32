/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 17:11:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:24:20
 * @FilePath: \esp32\components\char_conversion\char_urldecode.c
 * @Description: utf8_url_decode
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int is_hex_digit(char c)
{
    return (c >= '0' && c <= '9') ||
        (c >= 'a' && c <= 'f') ||
        (c >= 'A' && c <= 'F');
}

char *utf8_url_decode(char *str)
{
    char *result = NULL;
    char *p = str;
    int len = strlen(str);
    int i, j;
    result = calloc(len + 1, 1);
    if (!result) {
        return NULL;
    }
    // Decode each character in the string
    for (i = 0, j = 0; i < len; i++, j++) {
        if (*(p + i) == '+') {
            *(result + j) = ' ';
        } else if (*(p + i) == '%') {
            i++;
            if (i < len && is_hex_digit(*(p + i))) {
                char *endptr = NULL;
                *(result + j) = strtoul(p + i, &endptr, 16);
                i += endptr - (p + i) - 1;
            } else {
                *(result + j) = '%'; // Invalid encoding
            }
        } else {
            *(result + j) = *(p + i);
        }
    }
    *(result + j) = '\0';
    return result;
}