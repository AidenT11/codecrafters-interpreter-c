#ifndef clox_ast_h
#define clox_ast_h

#include "common.h"
#include "scanner.h"

typedef enum{
    EXPR_LITERAL,
    EXPR_GROUPING,
} ExprType;

typedef struct Expr Expr;

struct Expr{
    ExprType type;
    union{
        Value literal;
        struct{
            Expr *expression;
        } grouping;
    } as;
};

#endif