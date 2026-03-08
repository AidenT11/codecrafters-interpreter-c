#ifndef clox_evaluater_h
#define clox_evaluater_h

#include "common.h"
#include "scanner.h"
#include "value.h"

Value evaluate(Expr *expr);

#endif