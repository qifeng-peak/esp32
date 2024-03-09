/*
 * @Author: songqifeng songqifeng@gurobot.com
 * @Date: 2024-01-03 17:13:12
 * @LastEditors: unicorn-get-happy unicorn_boy@163.com
 * @LastEditTime: 2024-01-06 22:14:21
 * @FilePath: \esp32\components\engine\src\ui\nodemcujs_xml.c
 * @Description: 
 * 
 * Copyright (c) 2024 by unicorn_boy@163.com, All Rights Reserved. 
 */

#include <sys/unistd.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>

#include "cJSON.h"
#include "mxml.h"

#include "nodemcujs_ui.h"
#include "nodemcujs_xml.h"

static mxml_type_t type_cb(mxml_node_t *node)
{
    const char *type = NULL;

    if ((type = mxmlElementGetAttr(node, "type")) == NULL)
        type = mxmlGetElement(node);

    if (!strcmp(type, "integer"))
        return (MXML_INTEGER);
    else if (!strcmp(type, "opaque") || !strcmp(type, "pre"))
        return (MXML_OPAQUE);
    else if (!strcmp(type, "real"))
        return (MXML_REAL);
    else
        return (MXML_TEXT);
}

static void mxml_sax_cb(mxml_node_t *node, mxml_sax_event_t event, void *data)
{
    switch (event) {
        case MXML_SAX_CDATA:
            printf("type: MXML_SAX_CDATA CDATA 节点，即文本节点的 CDATA 部分\n");
            break;

        case MXML_SAX_COMMENT:
            printf("type: MXML_SAX_COMMENT 注释节点\n");
            break;

        case MXML_SAX_DATA:
            printf("type: MXML_SAX_DATA 普通数据节点，也就是 XML 中的文本节点\n");
            printf("mxmlGetText: %s\n", mxmlGetText(node, NULL));
            break;

        case MXML_SAX_DIRECTIVE:
            printf("type: MXML_SAX_DIRECTIVE 指令节点，也就是 XML 中的处理指令节点，比如 <?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
            break;

        case MXML_SAX_ELEMENT_CLOSE:
            printf("type: MXML_SAX_ELEMENT_CLOSE 元素关闭节点，也就是 XML 中的结束标签\n");
            printf("mxmlGetElement: %s\n", mxmlGetElement(node));
            printf("mxmlElementGetAttr: %s\n", mxmlElementGetAttr(node, "class"));
            break;

        case MXML_SAX_ELEMENT_OPEN:
            printf("type: MXML_SAX_ELEMENT_OPEN 元素打开节点，也就是 XML 中的开始标签。\n");

            const char *cont_name = mxmlGetElement(node);
            printf("mxmlGetElement cont_name: %s\n", cont_name);
            printf("mxmlElementGetAttr: %s\n", mxmlElementGetAttr(node, "class"));
            break;

        default:
            break;
    }
}

void nodemcujs_load_xml(const char *path)
{
    FILE *fp = fopen(path, "r");
    mxml_node_t *root = mxmlSAXLoadFile(NULL, fp, type_cb, mxml_sax_cb, NULL);

    mxmlDelete(root);
    fclose(fp);
}
