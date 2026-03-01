#ifndef clox_cli_h
#define clox_cli_h

#include "common.h"
#include "scanner.h"

void tokenise(const char* source);

void disassemble_token(Token token);

#endif