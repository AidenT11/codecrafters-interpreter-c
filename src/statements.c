#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "statements.h"

StmtList *init_stmt_list(size_t size){
    StmtList *list = malloc(sizeof(StmtList));
    if (!list) return NULL;

    list->size = size;
    list->count = 0;
    list->stmts = malloc(size * sizeof(Stmt));

    if (!list -> stmts) {
        free(list);
        return NULL;
    }

    return list;
}

bool stmt_list_add(StmtList *stmt_list, Stmt *stmt){
    if (stmt_list->count >= stmt_list->size / 2){
        Stmt **temp_list = realloc(stmt_list->stmts, stmt_list->size + (stmt_list->size >> 1));
        if (temp_list == NULL) {
            return false;
        }
        free(stmt_list->stmts);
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