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
    EXPR_VARIABLE,
    EXPR_ASSIGNMENT,
} ExprType;

typedef enum{
    STMT_EXPRESSION,
    STMT_PRINT,
    STMT_VAR
} StmtType;

typedef struct Expr Expr;
typedef struct Stmt Stmt;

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
    } as;
};

struct Stmt{
    StmtType type;
    Expr *expression;
    Token name;
};

Expr *make_literal_expr(Value value);
Expr *make_grouping_expr(Expr* expression);
Expr *make_unary_expr(Token operator, Expr *expression);
Expr *make_binary_expr(Expr *expression_left, Token operator, Expr *expression_right);
Expr *make_variable_expr(Token name);
Stmt *make_print_stmt(Expr *expression);
Stmt *make_expression_stmt(Token name, Expr *expression);
Stmt *make_variable_expr(Token name, Expr* initialiser);

void init_parser();

void free_statement(Stmt *stmt);
void free_expression(Expr* expr);

Expr *parse_expression();
Stmt *parse_statement();

#endif