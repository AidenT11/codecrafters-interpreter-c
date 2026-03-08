#include <stdlib.h>
#include <stdio.h>

#include "value.h"
#include "ast.h"

static Value visit_literal_expr(Expr *expr);
static Value visit_grouping_expr(Expr *expr);

Value evaluate(Expr *expr){
    switch (expr->type){
        case EXPR_LITERAL:
            return visit_literal_expr(expr);
        case EXPR_GROUPING:
            return visit_grouping_expr(expr);
    }

    return NIL_VAL;
}

static Value visit_literal_expr(Expr *expr){
    return expr->as.literal;
}

static Value visit_grouping_expr(Expr *expr){
    return evaluate(expr->as.grouping.expression);
}
