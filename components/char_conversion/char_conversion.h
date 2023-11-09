/*** 
 * @Author: unicorn-get-happy unicorn_boy@163.com
 * @Date: 2023-11-08 17:11:29
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2023-11-09 20:23:51
 * @FilePath: \esp32\components\char_conversion\char_conversion.h
 * @Description: 字符转换utf8,unicode,gb2312
 * @
 * @Copyright (c) 2023 by unicorn_boy@163.com, All Rights Reserved. 
 */

#ifndef _CHAR_CONVERSION_H_
#define _CHAR_CONVERSION_H_

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

int utf8ToUnicodeChar(unsigned char *ch, int *unicode);

int utf8ToUnicode(unsigned short *unicode_str,
                    int unicode_str_size,
                    unsigned char *utf8_str);

int gb2312ToUtf8(char *ptDestText,
                    int  nDestLength,
                    char *ptSrcText,
                    int  nSrcLength);

int utf8ToGb2312(char *gb2312_str,
                    int len_gb2312,
                    char *utf8_str,
                    int len_utf8);

char *utf8_url_encode(const char *input);
char *utf8_url_decode(const char *input);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* _CHAR_CONVERSION_H_ */
