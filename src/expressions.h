#ifndef clox_expressions_h
#define clox_expressions_h

#include "common.h"
#include "arguments.h"

typedef enum{
    EXPR_LITERAL,
    EXPR_GROUPING,
    EXPR_UNARY,
    EXPR_BINARY,
    EXPR_VARIABLE,
    EXPR_ASSIGNMENT,
    EXPR_LOGICAL,
    EXPR_CALL,
} ExprType;

typedef struct Expr Expr;

struct Expr{
    ExprType type;
    union{
        Value literal;
        struct{
            Expr *expression;
        } grouping;
        struct{
            Token operator;
            Expr *expression;
        } unary;
        struct{
            Expr *expression_left;
            Token operator;
            Expr *expression_right;
        } binary;
        struct{
            Token name;
        } variable;
        struct{
            Token name;
            Expr *expression;
        } assignment;
        struct{
            Expr *expression_left;
            Token operator;
            Expr *expression_right;
        } logical;
        struct{
            Expr *callee;
            Token paren;
            ArgList *arguments;
        } call;
    } as;
};

#endif