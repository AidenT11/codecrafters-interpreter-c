#ifndef clox_evaluater_h
#define clox_evaluater_h

#include "common.h"
#include "scanner.h"
#include "value.h"

Value evaluate_expression(Expr *expr);
void execute_statement(Stmt *stmt);

static Value visit_literal_expr(Expr *expr);
static Value visit_grouping_expr(Expr *expr);
static Value visit_unary_expr(Expr *expr);
static Value visit_binary_expr(Expr *expr);

#endif