#ifndef clox_loxcallable_h
#define clox_loxcallable_h

#include "common.h"
#include "statements.h"
#include "arguments.h"
#include "value.h"

typedef struct LoxCallable LoxCallable;

struct{
    Value callee;
}LoxCallable

Value function_call(LoxCallable function, ValList *arguments);

#endif