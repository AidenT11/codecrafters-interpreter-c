#ifndef clox_statements_h
#define clox_statements_h

#include "common.h"
#include "value.h"
#include "ast.h"

typedef struct Stmt Stmt;
typedef struct StmtList StmtList;

typedef enum{
    STMT_EXPRESSION,
    STMT_PRINT,
    STMT_VAR
} StmtType;

struct Stmt{
    StmtType type;
    Expr *expression;
    Token name;
};

struct StmtList{
    Stmt **stmts;
    size_t count;
    size_t size;
};

#endif