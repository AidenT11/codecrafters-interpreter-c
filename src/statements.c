#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "statements.h"

StmtList *init_stmt_list(size_t size){
    StmtList *list = malloc(sizeof(StmtList));
    if (!list) return NULL;

    list->size = size;
    list->count = 0;
    list->stmts = malloc(size * sizeof(Stmt*));

    if (!list -> stmts) {
        free(list);
        return NULL;
    }

    return list;
}

bool stmt_list_add(StmtList *stmt_list, Stmt *stmt){
    if (stmt_list->count >= stmt_list->size / 2){
        Stmt **temp_list = realloc(stmt_list->stmts, (stmt_list->size + (stmt_list->size >> 1)) * sizeof(Stmt*));
        if (temp_list == NULL) {
            return false;
        }
        stmt_list->stmts = temp_list;
    }
    stmt_list->stmts[stmt_list->count] = stmt;
    stmt_list->count++;
    return true;
}

void stmt_list_free(StmtList *stmt_list){
    for (size_t i = 0; i < stmt_list->count; i++){
        free(stmt_list->stmts[i]);
    }

    free(stmt_list->stmts);
    free(stmt_list);
}

ArgList *init_arg_list(size_t size){
    ArgList *list = malloc(sizeof(ArgList));
    if (!list) return NULL;

    list->size = size;
    list->count = 0;
    list->args = malloc(size * sizeof(Expr*));

    if (!list -> args) {
        free(list);
        return NULL;
    }

    return list;
}

bool arg_list_add(ArgList *arg_list, Expr *arg){
    if (arg_list->count >= arg_list->size / 2){
        Expr **temp_list = realloc(arg_list->args, (arg_list->size + (arg_list->size >> 1)) * sizeof(Expr*));
        if (temp_list == NULL) {
            return false;
        }
        arg_list->args = temp_list;
    }
    arg_list->args[arg_list->count] = arg;
    arg_list->count++;
    return true;
}

void arg_list_free(ArgList *arg_list){
    for (size_t i = 0; i < arg_list->count; i++){
        free(arg_list->args[i]);
    }

    free(arg_list->args);
    free(arg_list);
}

ValList *init_val_list(size_t size){
    ValList *list = malloc(sizeof(ValList));
    if (!list) return NULL;

    list->size = size;
    list->count = 0;
    list->vals = malloc(size * sizeof(Value*));

    if (!list -> vals) {
        free(list);
        return NULL;
    }

    return list;
}

bool val_list_add(ValList *val_list, Value *val){
    if (val_list->count >= val_list->size / 2){
        Value **temp_list = realloc(val_list->vals, (val_list->size + (val_list->size >> 1)) * sizeof(Value*));
        if (temp_list == NULL) {
            return false;
        }
        val_list->vals = temp_list;
    }
    val_list->vals[val_list->count] = val;
    val_list->count++;
    return true;
}

void val_list_free(ValList *val_list){
    for (size_t i = 0; i < val_list->count; i++){
        free(val_list->vals[i]);
    }

    free(val_list->vals);
    free(val_list);
}