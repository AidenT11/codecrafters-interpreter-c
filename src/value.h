#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef struct Obj Obj;
typedef struct ObjString ObjString;

typedef enum{
    VAL_BOOL,
    VAL_NIL,
    VAL_NUMBER,
    VAL_OBJ
} ValueType;

typedef struct{
    ValueType type;
    int line;
    union{
        bool boolean;
        double number;
        Obj* obj;
    } as;
} Value;

bool values_equal(Value a, Value b);
void print_value(Value value);
void evaluate_value(Value value);

#define IS_BOOL(value)       ((value).type == VAL_BOOL)
#define IS_NIL(value)        ((value).type == VAL_NIL)
#define IS_NUMBER(value)     ((value).type == VAL_NUMBER)
#define IS_OBJ(value)        ((value).type == VAL_OBJ)

#define AS_BOOL(value)       ((value).as.boolean)
#define AS_NUMBER(value)     ((value).as.number)
#define AS_OBJ(value)        ((value).as.obj)

#define BOOL_VAL(value, line)      ((Value){VAL_BOOL, line, {.boolean = value}})
#define NIL_VAL(line)              ((Value){VAL_NIL, line, {.number = 0}})
#define NUMBER_VAL(value, line)    ((Value){VAL_NUMBER, line, {.number = value}})
#define OBJ_VAL(object, line)      ((Value){VAL_OBJ, line, {.obj = (Obj*)object}})

#endif