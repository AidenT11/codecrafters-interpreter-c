#include <stdlib.h>
#include <stdio.h>

#include "value.h"
#include "ast.h"

static Value visit_literal_expr(Expr *expr);
static Value visit_grouping_expr(Expr *expr);
static Value visit_unary_expr(Expr *expr);

static Value is_truthy(Value value);

Value evaluate(Expr *expr){
    switch (expr->type){
        case EXPR_LITERAL:
            return visit_literal_expr(expr);
        case EXPR_GROUPING:
            return visit_grouping_expr(expr);
        case EXPR_UNARY:
            return visit_unary_expr(expr);
    }

    return NIL_VAL;
}

static Value visit_literal_expr(Expr *expr){
    return expr->as.literal;
}

static Value visit_grouping_expr(Expr *expr){
    return evaluate(expr->as.grouping.expression);
}

static Value visit_unary_expr(Expr *expr){
    Value right = evaluate(expr->as.unary.expression);

    switch(expr->as.unary.operator.type){
        case TOKEN_MINUS:
            return NUMBER_VAL(-AS_NUMBER(right));
        case TOKEN_BANG:
            return BOOL_VAL(!AS_BOOL(is_truthy(Value value)));
    }

    return NIL_VAL;
}

static Value is_truthy(Value value){
    if (IS_NIL(value)) return BOOL_VAL(true);
    if (IS_BOOL(value)) return BOOL_VAL(!AS_BOOL(value));
    return BOOL_VAL(true);
}