#ifndef __NODEMCUJS_MODULE_H__
#define __NODEMCUJS_MODULE_H__

#include "jerryscript.h"

typedef jerry_value_t(*register_func)();

typedef struct {
    const char *name;
    register_func fn_register;
} nodemcujs_module_t;

typedef struct {
    jerry_value_t jmodule;
} nodemcujs_module_objects_t;

extern const unsigned nodemcujs_modules_count;
extern const nodemcujs_module_t nodemcujs_modules[];
extern nodemcujs_module_objects_t nodemcujs_module_objects[];
extern jerry_value_t nodemcujs_module_get(const char *name);

#endif /* __NODEMCUJS_MODULE_H__ */
