#ifndef clox_environment_h
#define clox_environment_h

#include "common.h"
#include "value.h"

typedef struct VarHashTable VarHashTable;
typedef struct Var Var;

struct VarHashTable{
    Var **vars;
    size_t count;
    size_t size;
    VarHashTable *enclosing;
};

struct Var{
    char *name;
    Value value;
};

VarHashTable *init_var_table(size_t size);

bool var_table_insert(VarHashTable *var_table, Var *var);
bool var_table_assign(VarHashTable *var_table, Var *var);
Var *var_table_lookup(VarHashTable *var_table, const char *name);
Var *var_table_delete(VarHashTable *var_table, const char *name);

void free_var_table(VarHashTable *var_table);

#endif