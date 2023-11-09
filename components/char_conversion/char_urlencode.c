/*
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 17:11:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:24:33
 * @FilePath: \esp32\components\char_conversion\char_urlencode.c
 * @Description: utf8_url_encode
 *
 * Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

char *utf8_url_encode(char *str)
{
    static const char *HEX_CHARS = "0123456789abcdef";
    char *result = NULL;
    char *p = str;
    int len = strlen(str);
    int i, j;
    result = calloc(len * 3 + 1, 1);
    if (!result) {
        return NULL;
    }

    // Encode each character in the string
    for (i = 0, j = 0; i < len; i++, j++) {
        if (isalnum(*(p + i)) || *(p + i) == '~' || *(p + i) == '-' || *(p + i) == '_' || *(p + i) == '.') {
            *(result + j) = *(p + i);
        } else if (*(p + i) == ' ') {
            *(result + j) = '+';
        } else {
            *(result + j) = '%';
            *(result + ++j) = HEX_CHARS[(*(p + i) >> 4) & 0x0F];
            *(result + ++j) = HEX_CHARS[*(p + i) & 0x0F];
        }
    }
    *(result + j) = '\0';
    return result;
}