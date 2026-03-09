#ifndef clox_cli_h
#define clox_cli_h

#include "scanner.h"
#include "common.h"
#include "ast.h"
#include "value.h"
#include "object.h"

void tokenise(const char *source);
void parse(const char *source);
void evaluate(const char *source);
void interpret(const char *source);

void disassemble_token(Token token);
void disassemble_expression(Expr *expr);
void disassemble_operator(Token operator);

#endif