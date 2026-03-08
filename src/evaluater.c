#include <stdlib.h>
#include <stdio.h>

#include "value.h"
#include "ast.h"

static Value visit_literal_expr(Expr *expr);

Value evaluate(Expr *expr){
    switch (expr->type){
        case EXPR_LITERAL:
            return visit_literal_expr(expr);
    }

    return NULL;
}

static Value visit_literal_expr(Expr *expr){
    return expr->as.literal;
}
