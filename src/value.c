#include <stdio.h>
#include <string.h>

#include "value.h"
#include "object.h"

void print_value(Value value){
    switch(value.type){
        case VAL_BOOL:
            fprintf(stdout, AS_BOOL(value) ? "true" : "false");
            break;
        case VAL_NIL:
            fprintf(stdout, "nil");
            break;
        case VAL_NUMBER:
            double num = AS_NUMBER(value);
            if (num == (int)num)
                fprintf(stdout, "%.1lf", num);
            else
                fprintf(stdout, "%g", num);
            break;
        case VAL_OBJ:
            print_object(value);
            break;
    }
}

void evaluate_value(Value value){
    switch(value.type){
        case VAL_BOOL:
            fprintf(stdout, AS_BOOL(value) ? "true" : "false");
            break;
        case VAL_NIL:
            fprintf(stdout, "nil");
            break;
        case VAL_NUMBER:
            double num = AS_NUMBER(value);
            if (num == (int)num)
                fprintf(stdout, "%d", (int)num);
            else
                fprintf(stdout, "%g", num);
            break;
        case VAL_OBJ:
            print_object(value);
            break;
    }
}

bool values_equal(Value a, Value b){
    if (a.type != b.type) return false;
    switch(a.type){
        case VAL_BOOL: return AS_BOOL(a) == AS_BOOL(b);
        case VAL_NIL: return true;
        case VAL_NUMBER: return AS_NUMBER(a) == AS_NUMBER(b);
        case VAL_OBJ:{
            ObjString* a_string = AS_STRING(a);
            ObjString* b_string = AS_STRING(b);
            return a_string->length == b_string->length && memcmp(a_string->chars, b_string->chars, a_string->length) == 0;
        }
        default: return false;
    }
}