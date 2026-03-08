#include <stdio.h>
#include <string.h>

#include "memory.h"
#include "object.h"
#include "value.h"

static Obj *allocate_object(size_t size, ObjType type){
    Obj *object = (Obj*)reallocate(NULL, 0, size);
    object->type = type;
    return object;
}

#define ALLOCATE_OBJ(type, object_type) \
    (type*)allocate_object(sizeof(type), object_type)

static ObjString* allocate_string(char* chars, int length){
    ObjString *string = ALLOCATE_OBJ(ObjString, OBJ_STRING);
    string->length = length;
    string->chars = chars;
    return string;
}

ObjString *copy_string(const char* chars, int length){
    char *heap_chars = ALLOCATE(char, length + 1);
    memcpy(heap_chars, chars, length);
    heap_chars[length] = '\0';
    return allocate_string(heap_chars, length);
}

ObjString *concat_strings(const char *chars_one, const char *chars_two){
    size_t const chars_one_len = strlen(chars_one);
    size_t const chars_two_len = strlen(chars_two);
    char *heap_chars = ALLOCATE(char, chars_one_len + chars_two_len + 1);
    memcpy(heap_chars, chars_one, chars_one_len);
    memcpy(heap_chars + chars_one_len, chars_two, chars_two_len);
    heap_chars[chars_one_len + chars_two_len] = '\0';
    return allocate_string(heap_chars, chars_one_len + chars_two_len);
}

void print_object(Value value){
    switch(OBJ_TYPE(value)){
        case OBJ_STRING:
            fprintf(stdout, "%s", AS_CSTRING(value));
            break;
    }
}