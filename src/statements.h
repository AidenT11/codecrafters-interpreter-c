#ifndef clox_statements_h
#define clox_statements_h

#include "common.h"
#include "value.h"
#include "scanner.h"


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

typedef enum{
    STMT_EXPRESSION,
    STMT_PRINT,
    STMT_VAR,
    STMT_BLOCK,
    STMT_IF,
    STMT_WHILE,
} StmtType;

typedef struct Stmt Stmt;
typedef struct Expr Expr;
typedef struct StmtList StmtList;
typedef struct ArgList ArgList;
typedef struct ValList ValList;

struct Stmt{
    StmtType type;
    union{
        struct{
            Expr *expression;
        } expression;
        struct{
            Expr *expression;
        } print;
        struct{
            Expr *initialiser;
            Token name;
        } variable;
        struct{
            StmtList *stmt_list;
        } block;
        struct{
            Expr *condition;
            Stmt *then_branch;
            Stmt *else_branch;
        } if_stmt;
        struct{
            Expr *condition;
            Stmt *body;
        } while_stmt;
    }as;
};

struct StmtList{
    Stmt **stmts;
    size_t count;
    size_t size;
};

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

struct ArgList{
    Expr **args;
    size_t count;
    size_t size;
};

struct ValList{
    Value **vals;
    size_t count;
    size_t size;
};

StmtList *init_stmt_list(size_t size);
bool stmt_list_add(StmtList *stmt_list, Stmt *stmt);
void stmt_list_free(StmtList *stmt_list);

ArgList *init_arg_list(size_t size);
bool arg_list_add(ArgList *arg_list, Expr *arg);
void arg_list_free(ArgList *arg_list);

ValList *init_val_list(size_t size);
bool val_list_add(ValList *val_list, Value *val);
void val_list_free(ValList *val_list);

#endif