#ifndef clox_arguments_h
#define clox_arguments_h

#include "common.h"
#include "statements.h"
#include "value.h"
#include "expressions.h"

typedef struct ArgList ArgList;
typedef struct ValList ValList;

struct ArgList{
    Expr **args;
    size_t count;
    size_t size;
};

struct ValList{
    Value **vals;
    size_t count;
    size_t size;
};

ArgList *init_arg_list(size_t size);
bool arg_list_add(ArgList *arg_list, Expr *arg);
void arg_list_free(ArgList *arg_list);

ValList *init_val_list(size_t size);
bool val_list_add(ValList *val_list, Value *val);
void val_list_free(ValList *val_list);

#endif