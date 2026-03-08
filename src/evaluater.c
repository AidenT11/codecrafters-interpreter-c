#include <stdlib.h>
#include <stdio.h>

#include "value.h"
#include "ast.h"

Value evaluate(Expr *expr){
    switch (expr->type){
        case EXPR_LITERAL:
            return visit_literal_expr(expr);
        case EXPR_GROUPING:
            return visit_grouping_expr(expr);
    }

    return NULL;
}

static Value visit_literal_expr(Expr *expr){
    return expr->as.literal;
}
