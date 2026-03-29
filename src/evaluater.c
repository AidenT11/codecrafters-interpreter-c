#include <stdlib.h>
#include <stdio.h>

#include "value.h"
#include "object.h"
#include "ast.h"
#include "environment.h"

static Value visit_literal_expr(Expr *expr);
static Value visit_grouping_expr(Expr *expr);
static Value visit_unary_expr(Expr *expr);
static Value visit_binary_expr(Expr *expr);
static Value visit_var_expr(Expr *expr);
static Value visit_assignment_expr(Expr *expr);
static Value visit_logical_expr(Expr *expr);
static Value visit_call_expr(Expr *expr);

static void visit_expression_statement(Stmt *stmt);
static void visit_print_statement(Stmt *stmt);
static void visit_var_statement(Stmt *stmt);
static void visit_block_statement(Stmt *stmt);
static void visit_if_statement(Stmt *stmt);
static void visit_while_statement(Stmt *stmt);

static void execute_block(StmtList *stmt_list, VarHashTable *temp_environment);

VarHashTable* environment;

void init_environment(size_t size){
    environment = init_var_table(size);
}

static void error(size_t line, const char *message){
    fprintf(stderr, "%s\n[line %d]", message, line);
    exit(70);
}

static Value is_truthy(Value value){
    if (IS_NIL(value)) return BOOL_VAL(false, value.line);
    if (IS_BOOL(value)) return BOOL_VAL(AS_BOOL(value), value.line);
    return BOOL_VAL(true, value.line);
}

void execute_statement(Stmt *stmt){
    switch(stmt->type){
        case STMT_PRINT:
            visit_print_statement(stmt);
            break;
        case STMT_EXPRESSION:
            visit_expression_statement(stmt);
            break;
        case STMT_VAR:
            visit_var_statement(stmt);
            break;
        case STMT_BLOCK:
            visit_block_statement(stmt);
            break;
        case STMT_IF:
            visit_if_statement(stmt);
            break;
        case STMT_WHILE:
            visit_while_statement(stmt);
            break;
    }
}

Value evaluate_expression(Expr *expr){
    switch(expr->type){
        case EXPR_LITERAL:
            return visit_literal_expr(expr);
        case EXPR_GROUPING:
            return visit_grouping_expr(expr);
        case EXPR_UNARY:
            return visit_unary_expr(expr);
        case EXPR_BINARY:
            return visit_binary_expr(expr);
        case EXPR_VARIABLE:
            return visit_var_expr(expr);
        case EXPR_ASSIGNMENT:
            return visit_assignment_expr(expr);
        case EXPR_LOGICAL:
            return visit_logical_expr(expr);
        case EXPR_CALL:
            return visit_call_expr(expr);
    }

    return NIL_VAL(0);
}

static Value visit_literal_expr(Expr *expr){
    return expr->as.literal;
}

static Value visit_grouping_expr(Expr *expr){
    return evaluate_expression(expr->as.grouping.expression);
}

static Value visit_unary_expr(Expr *expr){
    Value right = evaluate_expression(expr->as.unary.expression);

    switch (expr->as.unary.operator.type){
        case TOKEN_MINUS:
            if (IS_NUMBER(right)) return NUMBER_VAL(-AS_NUMBER(right), right.line);
            error(right.line, "Operand must be a number.");
        case TOKEN_BANG:
            return BOOL_VAL(!AS_BOOL(is_truthy(right)), right.line);
    }

    return NIL_VAL(0);
}

static Value visit_binary_expr(Expr *expr){
    Value left = evaluate_expression(expr->as.binary.expression_left);
    Value right = evaluate_expression(expr->as.binary.expression_right);

    switch (expr->as.binary.operator.type){
        case TOKEN_MINUS:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return NUMBER_VAL(AS_NUMBER(left) - AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_SLASH:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return NUMBER_VAL(AS_NUMBER(left) / AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_STAR:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return NUMBER_VAL(AS_NUMBER(left) * AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_PLUS:
            if (IS_NUMBER(left) && IS_NUMBER(right)){
                return NUMBER_VAL(AS_NUMBER(left) + AS_NUMBER(right), left.line);
            }

            if (IS_OBJ(left) && IS_OBJ(right)){
                return OBJ_VAL(concat_strings(AS_CSTRING(left), AS_CSTRING(right)), left.line);
            }

            error(left.line, "Operands must be two numbers or two strings.");
        case TOKEN_GREATER:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return BOOL_VAL(AS_NUMBER(left) > AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_GREATER_EQUAL:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return BOOL_VAL(AS_NUMBER(left) >= AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_LESS:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return BOOL_VAL(AS_NUMBER(left) < AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_LESS_EQUAL:
            if (IS_NUMBER(left) && IS_NUMBER(right)) return BOOL_VAL(AS_NUMBER(left) <= AS_NUMBER(right), left.line);
            error(left.line, "Operands must be numbers.");
        case TOKEN_BANG_EQUAL:
            return BOOL_VAL(!values_equal(left, right), left.line);
        case TOKEN_EQUAL_EQUAL:
            return BOOL_VAL(values_equal(left, right), left.line);
    }

    return NIL_VAL(0);
}

static Value visit_var_expr(Expr *expr){
    char *lookup_name = malloc(expr->as.variable.name.length + 1);
    sprintf(lookup_name, "%.*s", expr->as.variable.name.length, expr->as.variable.name.start);   
    Var *var = var_table_lookup(environment, lookup_name);

    if (var == NULL){
        char *message = malloc(256);
        snprintf(message, 256, "Unexpected variable '%s'", lookup_name);
        error(expr->as.variable.name.line, message);
    }

    return var->value;
}

static Value visit_assignment_expr(Expr *expr){
    Value value = evaluate_expression(expr->as.assignment.expression);

    char *assign_name = malloc(expr->as.assignment.name.length + 1);
    sprintf(assign_name, "%.*s", expr->as.assignment.name.length, expr->as.assignment.name.start);

    Var *var = var_table_lookup(environment, assign_name);

    if (var == NULL){
        char *message = malloc(256);
        snprintf(message, 256, "Undefined variable '%s'", assign_name);
        error(expr->as.assignment.name.line, message);
    }

    var->value = value;
    var->name = assign_name;
    
    var_table_assign(environment, var);

    return value;
}

static Value visit_logical_expr(Expr *expr){
    Value left = evaluate_expression(expr->as.logical.expression_left);

    if (expr->as.logical.operator.type == TOKEN_OR){
        if (AS_BOOL(is_truthy(left))) return left;
    } else {
        if (!AS_BOOL(is_truthy(left))) return left;
    }

    return evaluate_expression(expr->as.logical.expression_right);
}

static Value visit_call_expr(Expr *expr){
    Value callee = evaluate_expression(expr->as.call.callee);

    ValList arguments = init_val_list(expr->as.call.arguments->size);

    for (size_t i = 0; i < expr->as.call.arguments->count){
        val_list_add(arguments, expr->as.call.arguments->args[i]);
    }

    LoxCallable function = {callee};

    return function_call(function, arguments);
}

static void visit_expression_statement(Stmt *stmt){
    evaluate_expression(stmt->as.expression.expression);
}

static void visit_print_statement(Stmt *stmt){
    Value value = evaluate_expression(stmt->as.print.expression);
    evaluate_value(value);
    fprintf(stdout, "\n");
}

static void visit_block_statement(Stmt *stmt){
    VarHashTable *env = init_var_table(32);
    execute_block(stmt->as.block.stmt_list, env);
    free_var_table(env);
}

static void visit_var_statement(Stmt *stmt){
    Value value = NIL_VAL(stmt->as.variable.name.line);

    if (stmt->as.variable.initialiser != NULL){
        value = evaluate_expression(stmt->as.variable.initialiser);
    }

    Var *var = malloc(sizeof(Var));

    var->value = value;
    var->name = malloc(stmt->as.variable.name.length + 1);
    sprintf(var->name, "%.*s", stmt->as.variable.name.length, stmt->as.variable.name.start);

    var_table_insert(environment, var);
}

static void visit_if_statement(Stmt *stmt){
    if (AS_BOOL(is_truthy(evaluate_expression(stmt->as.if_stmt.condition)))){
        execute_statement(stmt->as.if_stmt.then_branch);
    } else if (stmt->as.if_stmt.else_branch != NULL){
        execute_statement(stmt->as.if_stmt.else_branch);
    }
}

static void visit_while_statement(Stmt *stmt){
    while (AS_BOOL(is_truthy(evaluate_expression(stmt->as.while_stmt.condition)))){
        execute_statement(stmt->as.while_stmt.body);
    }
}

static void execute_block(StmtList *stmt_list, VarHashTable *temp_environment){
    temp_environment->enclosing = environment;
    VarHashTable *previous = environment;
    environment = temp_environment;
    for (size_t i = 0; i < stmt_list->count; i++){
        execute_statement(stmt_list->stmts[i]);
    }

    environment = previous;
}