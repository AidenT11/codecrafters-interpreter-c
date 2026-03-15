#ifndef clox_ast_h
#define clox_ast_h

#include "common.h"
#include "scanner.h"
#include "value.h"
#include "statements.h"

void init_parser();

void free_statement(Stmt *stmt);
void free_expression(Expr* expr);

Expr *parse_expression();
Stmt *parse_statement();

#endif