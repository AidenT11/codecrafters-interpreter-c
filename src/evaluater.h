#ifndef clox_evaluater_h
#define clox_evaluater_h

#include "common.h"
#include "scanner.h"
#include "value.h"

Value evaluate_expression(Expr *expr);
void execute_statement(Stmt *stmt);

void init_environment(size_t size);

#endif