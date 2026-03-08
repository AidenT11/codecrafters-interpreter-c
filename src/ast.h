#ifndef clox_ast_h
#define clox_ast_h

#include "common.h"
#include "scanner.h"
#include "value.h"

typedef enum{
    EXPR_LITERAL,
    EXPR_GROUPING,
    EXPR_UNARY,
    EXPR_BINARY,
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
    } as;
};

Expr *make_literal_expr(Value value);
Expr *make_grouping_expr(Expr* expression);
Expr *make_unary_expr(Token operator, Expr *expression);
Expr *make_binary_expr(Expr *expression_left, Token operator, Expr *expression_right);

void free_expression(Expr* expr);

Expr *parse_expression();

#endif