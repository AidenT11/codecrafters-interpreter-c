#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "environment.h"
#include "value.h"

VarHashTable *init_var_table(size_t size){
    VarHashTable *table = malloc(sizeof(VarHashTable));
    if (!table) return NULL;

    table->size = size;
    table->count = 0;
    table->vars = calloc(size, sizeof(Var));
    table->enclosing = NULL;

    if (!table -> vars) {
        free(table);
        return NULL;
    }

    return table;
}

static VarHashTable *var_table_rehash(VarHashTable *var_table);

static bool is_prime(size_t n){
    size_t i = 2;

    while (i * i <= n){
        if (n % i == 0) return false;

        i++;
    }

    return true;
}

static size_t next_prime(size_t n){
    while (!is_prime(n)) n++;
    return n;
}

static size_t var_table_hash(const char *name, size_t size){
    size_t str_length = strlen(name);
    size_t hash_value = 0;
    size_t multiplier = 23;
    for (int i = 0; i < str_length; i++){
        hash_value += name[i] * (multiplier);
        multiplier = multiplier * (i+1);
    }
    hash_value %= size;
    return hash_value;
}


bool var_table_insert(VarHashTable *var_table, Var *var){
    if (var == NULL) return false;

    if (var_table->count >= (var_table->size / 3) * 2){
        VarHashTable *rehashed = var_table_rehash(var_table);
        if (rehashed){
            free(var_table->vars);
            var_table->vars = rehashed->vars;
            var_table->size = rehashed->size;
            var_table->count = rehashed->count;
            free(rehashed);
        }
    }

    size_t index = var_table_hash(var->name, var_table->size);

    if (var_table->vars[index] == NULL){
        var_table->vars[index] = var;
        var_table->count++;
        return true;
    } else if (strcmp(var_table->vars[index]->name, var->name) == 0){
        var_table->vars[index]->value = var->value;
        return true;
    } else {
        for (size_t i = 1; i < var_table->size; i++){
            size_t check_index = (index + i) % var_table->size;

            if (var_table->vars[check_index] == NULL){
                var_table->vars[check_index] = var;
                var_table->count++;
                return true;
            } else if (strcmp(var_table->vars[check_index]->name, var->name) == 0){
                var_table->vars[check_index]->value = var->value;
                return true;
            }
        }
    }

    return false;
}

static VarHashTable *var_table_rehash(VarHashTable *var_table){
    size_t new_size = next_prime(var_table->size * 2);

    VarHashTable *new_table = malloc(sizeof(VarHashTable));
    if (!new_table) return NULL;

    new_table->size = new_size;
    new_table->count = 0;
    new_table->vars = calloc(new_size, sizeof(Var)) ;

    if (!new_table -> vars) {
        free(new_table);
        return NULL;
    }

    for (size_t i = 0; i < var_table->size; i++){
        if (var_table->vars[i] != NULL) var_table_insert(new_table, var_table->vars[i]);
    }

    return new_table;
}

Var *var_table_lookup(VarHashTable *var_table, const char *name){
    size_t index = var_table_hash(name, var_table->size);

    if (var_table->vars[index] != NULL){
        if (strcmp(var_table->vars[index]->name, name) == 0){
            return var_table->vars[index];
        } else {
            for (size_t i = 1; i < var_table->size; i++){
                size_t check_index = (index + i) % var_table->size;

                if (var_table->vars[check_index] == NULL){
                    break;
                } else if (strcmp(var_table->vars[check_index]->name, name) == 0){
                    return var_table->vars[check_index];
                }
            }
        }
    }
    
    if (var_table->enclosing !=  NULL){
        return var_table_lookup(var_table->enclosing, name); 
    }

    return NULL;
}

Var *var_table_delete(VarHashTable *var_table, const char *name){
    size_t index = var_table_hash(name, var_table->size);

    if (var_table->vars[index] == NULL){
        return NULL;
    } else if (strcmp(var_table->vars[index]->name, name) == 0){
        Var *var = var_table->vars[index];
        var_table->vars[index] = NULL;
        var_table->count--;
        return var;
    } else {
        for (size_t i = 1; i < var_table->size; i++){
            size_t check_index = (index + i) % var_table->size;

            if (var_table->vars[check_index] == NULL){
                return NULL;
            } else if (strcmp(var_table->vars[check_index]->name, name) == 0){
                Var *var = var_table->vars[check_index];
                var_table->vars[check_index] = NULL;
                var_table->count--;
                return var;
            }
        }
    }

    return NULL;
}

bool var_table_assign(VarHashTable *var_table, Var *var){
    if (var == NULL) return false;

    size_t index = var_table_hash(var->name, var_table->size);

    if (var_table->vars[index] != NULL){
        if (strcmp(var_table->vars[index]->name, var->name) == 0){
            var_table->vars[index]->value = var->value;
            return true;
        } else {
            for (size_t i = 1; i < var_table->size; i++){
                size_t check_index = (index + i) % var_table->size;

                if (var_table->vars[check_index] == NULL){
                    break;
                } else if (strcmp(var_table->vars[check_index]->name, var->name) == 0){
                    var_table->vars[check_index]->value = var->value;
                    return true;
                }
            }
        }
    }

    if (var_table->enclosing != NULL){
        return var_table_assign(var_table->enclosing, var);
    }

    return false;
}

void free_var_table(VarHashTable *var_table){
    for (size_t i = 0; i < var_table->size; i++){
        if (var_table->vars[i] != NULL) free(var_table->vars[i]);
    }
    free(var_table->vars);
    free(var_table);
}