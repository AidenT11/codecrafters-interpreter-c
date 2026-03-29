#include <stdlib.h>
#include <stdio.h>

#include "ast.h"
#include "object.h"
#include "scanner.h"
#include "value.h"
#include "statements.h"
#include "arguments.h"

typedef struct {
    Token current;
    Token previous;
} Parser;

Parser parser;

static Expr *make_literal_expr(Value value){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_LITERAL;
    expr->as.literal = value;

    return expr;
}

static Expr *make_grouping_expr(Expr *expression){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_GROUPING;
    expr->as.grouping.expression = expression;

    return expr;
}

static Expr *make_unary_expr(Token operator, Expr *expression){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_UNARY;
    expr->as.unary.operator = operator;
    expr->as.unary.expression = expression;

    return expr;
}

static Expr *make_binary_expr(Expr *expression_left, Token operator, Expr *expression_right){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_BINARY;
    expr->as.binary.expression_left = expression_left;
    expr->as.binary.operator = operator;
    expr->as.binary.expression_right = expression_right;

    return expr;
}

static Expr *make_logical_expr(Expr *expression_left, Token operator, Expr *expression_right){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_LOGICAL;
    expr->as.logical.expression_left = expression_left;
    expr->as.logical.operator = operator;
    expr->as.logical.expression_right = expression_right;

    return expr;
}

static Expr *make_call_expr(Expr *callee, Token paren, ArgList *arguments){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_CALL;
    expr->as.call.callee = callee;
    expr->as.call.paren = paren;
    expr->as.call.arguments = arguments;

    return expr;
}

static Expr *make_variable_expr(Token name){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_VARIABLE;
    expr->as.variable.name = name;

    return expr;
}

static Expr *make_assignment_expr(Token name, Expr *expression){
    Expr *expr = malloc(sizeof(Expr));

    expr->type = EXPR_ASSIGNMENT;
    expr->as.assignment.name = name;
    expr->as.assignment.expression = expression;

    return expr;
}

static Stmt *make_print_stmt(Expr *expression){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_PRINT;
    stmt->as.print.expression = expression;

    return stmt;
}

static Stmt *make_expression_stmt(Expr *expression){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_EXPRESSION;
    stmt->as.expression.expression = expression;

    return stmt;
}

static Stmt *make_variable_stmt(Token name, Expr *initialiser){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_VAR;
    stmt->as.variable.initialiser = initialiser;
    stmt->as.variable.name = name;

    return stmt;
}

static Stmt *make_block_stmt(StmtList *stmt_list){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_BLOCK;
    stmt->as.block.stmt_list = stmt_list;

    return stmt;
}

static Stmt *make_if_stmt(Expr *condition, Stmt *then_branch, Stmt *else_branch){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_IF;
    stmt->as.if_stmt.condition = condition;
    stmt->as.if_stmt.then_branch = then_branch;
    stmt->as.if_stmt.else_branch = else_branch;

    return stmt;
}

static Stmt *make_while_stmt(Expr *condition, Stmt *body){
    Stmt *stmt = malloc(sizeof(Stmt));

    stmt->type = STMT_WHILE;
    stmt->as.while_stmt.condition = condition;
    stmt->as.while_stmt.body = body;

    return stmt;
}

static Expr *expression();
static Expr *or();
static Expr *and();
static Expr *assignment();
static Expr *equality();
static Expr *comparison();
static Expr *term();
static Expr *factor();
static Expr *unary();
static Expr *call();
static Expr *finish_call(Expr *callee);
static Expr *primary();

static Stmt *program();
static Stmt *declaration();
static Stmt *statement();
static Stmt *print_statement();
static Stmt *expression_statement();
static Stmt *block_statement();
static Stmt *var_declaration();
static Stmt *if_statement();
static Stmt *while_statement();
static Stmt *for_statement();

static void error(Token token, const char *message, int code);

static bool is_at_end(){
    return parser.current.type == TOKEN_EOF;
}

static Token advance() {
    parser.previous = parser.current;

    if(!is_at_end())
        parser.current = scan_token();

    return parser.previous;
}

static Token peek(){
    return parser.current;
}

static bool check(TokenType type){
    if (is_at_end())
        return false;
    
    return peek().type == type;
}

static bool match(TokenType type){
    if (check(type)){
        advance();
        return true;
    }

    return false;
}

void init_parser(){
    advance();
}

static Token consume(TokenType type, const char *message, int code){
    if (check(type)) return advance();

    error(peek(), message, code);
}

static void error(Token token, const char *message, int code){
    fprintf(stderr, "[line %d] Error at '%.*s': %s", token.line, token.length, token.start, message);
    exit(code);
}

static void synchronise(){
    advance();

    while (!is_at_end()){
        if (parser.previous.type == TOKEN_SEMICOLON) return;

        switch (peek().type){
            case TOKEN_CLASS:
            case TOKEN_FUN:
            case TOKEN_VAR:
            case TOKEN_FOR:
            case TOKEN_IF:
            case TOKEN_WHILE:
            case TOKEN_PRINT:
            case TOKEN_RETURN:
                return;
        }

        advance();
    }
}

Expr *parse_expression(){
    advance();

    return expression();
}

Stmt *parse_statement(){
    if (is_at_end()) exit(0);

    return program();
}

//expression -> equality
static Expr *expression(){
    return assignment();
}

static Expr *assignment(){
    Expr *expr = or();

    if (match(TOKEN_EQUAL)){
        Token equals = parser.previous;
        Expr *value = assignment();

        if (expr->type == EXPR_VARIABLE){
            Token name = expr->as.variable.name;

            return make_assignment_expr(name, value);
        }

        error(equals, "Invalid assignment target.", 70);
    }

    return expr;
}

static Expr *or(){
    Expr *expr = and();

    while (match(TOKEN_OR)){
        Token operator = parser.previous;
        Expr *expr_right = and();
        expr = make_logical_expr(expr, operator, expr_right);
    }

    return expr;
}

static Expr *and(){
    Expr *expr = equality();

    while (match(TOKEN_AND)){
        Token operator = parser.previous;
        Expr *expr_right = equality();
        expr = make_logical_expr(expr, operator, expr_right);
    }

    return expr;
}

//equality -> comparison ( ( "!=" | "==" ) comparison )*
static Expr *equality(){
    Expr *expr = comparison();

    while (match(TOKEN_BANG_EQUAL) || match(TOKEN_EQUAL_EQUAL)){
        Token operator = parser.previous;
        Expr *expr_right = comparison();
        expr = make_binary_expr(expr, operator, expr_right);
    }

    return expr;
}

//comparison -> term ( ( ">" | ">=" | "<" | "<=" ) term )*
static Expr *comparison(){
    Expr *expr = term();

    while (match(TOKEN_GREATER) || match(TOKEN_GREATER_EQUAL) || match(TOKEN_LESS) || match(TOKEN_LESS_EQUAL)){
        Token operator = parser.previous;
        Expr *expr_right = term();
        expr = make_binary_expr(expr, operator, expr_right);
    }

    return expr;
}

//term -> factor ( ( "-" | "+" ) factor )*
static Expr *term(){
    Expr *expr = factor();

    while (match(TOKEN_MINUS) || match(TOKEN_PLUS)){
        Token operator = parser.previous;
        Expr *expr_right = factor();
        expr = make_binary_expr(expr, operator, expr_right);
    }

    return expr;
}

//factor -> unary ( ( "/" | "*" ) unary )*
static Expr *factor(){
    Expr *expr = unary();

    while (match(TOKEN_SLASH) || match(TOKEN_STAR)){
        Token operator = parser.previous;
        Expr *expr_right = unary();
        expr = make_binary_expr(expr, operator, expr_right);
    }

    return expr;
}

//unary -> ( "!" | "-" ) unary | primary
static Expr *unary(){
    if (match(TOKEN_BANG) || match(TOKEN_MINUS)){
        Token operator = parser.previous;
        Expr *expr = unary();
        return make_unary_expr(operator, expr);
    }

    return call();
}

static Expr *finish_call(Expr *callee){
    ArgList *arguments = init_arg_list(4);
    if (!check(TOKEN_RIGHT_PAREN)){
        do{
            if (arguments->size >= 255){
                error(peek(), "Can't have more than 255 arguments.", 65);
            }
            arg_list_add(arguments, expression());
        } while(match(TOKEN_COMMA));
    }

    Token paren = consume(TOKEN_RIGHT_PAREN, "Expect ')' .", 65);

    return make_call_expr(callee, paren, arguments);
}

static Expr *call(){
    Expr *expr = primary();

    while (true){
        if (match(TOKEN_LEFT_PAREN)){
            expr = finish_call(expr);
        } else {
            break;
        }
    }

    return expr;
}

//primary -> "nil" | "false" | "true" | NUMBER | STRING | "(" EXPRESSION ")"
static Expr *primary(){
    if (match(TOKEN_NIL)) return make_literal_expr(NIL_VAL(parser.previous.line));

    if (match(TOKEN_FALSE)) return make_literal_expr(BOOL_VAL(false, parser.previous.line));
    
    if (match(TOKEN_TRUE)) return make_literal_expr(BOOL_VAL(true, parser.previous.line));

    if (match(TOKEN_NUMBER)){
        double num = strtod(parser.previous.start, NULL);
        return make_literal_expr(NUMBER_VAL(num, parser.previous.line));
    }

    if (match(TOKEN_STRING))
        return make_literal_expr(OBJ_VAL(copy_string(parser.previous.start + 1, parser.previous.length - 2), parser.previous.line));

    if (match(TOKEN_IDENTIFIER)) return make_variable_expr(parser.previous);

    if (match(TOKEN_LEFT_PAREN)){
        Expr *expr = expression();
        consume(TOKEN_RIGHT_PAREN, "Expect ')' after expression.", 65);
        return make_grouping_expr(expr);
    }

    error(peek(), "Expect expression.", 65);
}

static Stmt *program(){
    return declaration();
}

static Stmt *declaration(){
    if (match(TOKEN_VAR)) return var_declaration();

    return statement();
}

static Stmt *statement(){
    if (match(TOKEN_FOR)) return for_statement();
    if (match(TOKEN_IF)) return if_statement();
    if (match(TOKEN_PRINT)) return print_statement();
    if (match(TOKEN_WHILE)) return while_statement();
    if (match(TOKEN_LEFT_BRACE)) return block_statement();

    return expression_statement();
}

static Stmt *var_declaration(){
    Token name = consume(TOKEN_IDENTIFIER, "Expect variable name.", 70);

    Expr *initialiser = NULL;
    if (match(TOKEN_EQUAL)) initialiser = expression();

    consume(TOKEN_SEMICOLON, "Expect ';' after variable declaration.", 70);

    return make_variable_stmt(name, initialiser);
}

static Stmt *print_statement(){
    Expr *expr = expression();

    consume(TOKEN_SEMICOLON, "Expect ';' after value.", 70);

    return make_print_stmt(expr);
}

static Stmt *expression_statement(){
    Expr *expr = expression();

    consume(TOKEN_SEMICOLON, "Expect ';' after value.", 70);

    return make_expression_stmt(expr);
}

static Stmt *block_statement(){
    StmtList *stmt_list = init_stmt_list(16);

    while (!check(TOKEN_RIGHT_BRACE) && !is_at_end()){
        stmt_list_add(stmt_list, declaration());
    }

    consume(TOKEN_RIGHT_BRACE, "Expect '}' .", 65);

    return make_block_stmt(stmt_list);
}

static Stmt *if_statement(){
    consume(TOKEN_LEFT_PAREN, "Expect '(' .", 65);
    Expr *condition = expression();
    consume(TOKEN_RIGHT_PAREN, "Expect ')' .", 65);

    Stmt *then_branch = statement();
    Stmt *else_branch = NULL;

    if (match(TOKEN_ELSE)){
        else_branch = statement();
    }

    return make_if_stmt(condition, then_branch, else_branch);
}

static Stmt *while_statement(){
    consume(TOKEN_LEFT_PAREN, "Expect '(' .", 65);
    Expr *condition = expression();
    consume(TOKEN_RIGHT_PAREN, "Expect ')' .", 65);

    Stmt *body = statement();

    return make_while_stmt(condition, body);
}

static Stmt *for_statement(){
    consume(TOKEN_LEFT_PAREN, "Expect '(' .", 65);
    
    Stmt *initialiser;
    
    if (match(TOKEN_SEMICOLON)){
        initialiser = NULL;
    } else if (match(TOKEN_VAR)){
        initialiser = var_declaration();
    } else {
        initialiser = expression_statement();
    }

    Expr *condition = NULL;

    if (!check(TOKEN_SEMICOLON)){
        condition = expression();
    }
    consume(TOKEN_SEMICOLON, "Expect ';' .", 65);

    Expr *increment = NULL;
    if (!check(TOKEN_RIGHT_PAREN)){
        increment = expression();
    }
    consume(TOKEN_RIGHT_PAREN, "Expect ')' .", 65);

    Stmt *body = statement();

    if (increment != NULL){
        StmtList *stmt_list = init_stmt_list(2);

        stmt_list_add(stmt_list, body);
        stmt_list_add(stmt_list, make_expression_stmt(increment));
        body = make_block_stmt(stmt_list);
    }

    if (condition == NULL) condition = make_literal_expr(BOOL_VAL(true, parser.previous.line));

    body = make_while_stmt(condition, body);

    if (initialiser != NULL){
        StmtList *init_block = init_stmt_list(2);

        stmt_list_add(init_block, initialiser);
        stmt_list_add(init_block, body);

        body = make_block_stmt(init_block);
    }

    return body;
}

void free_statement(Stmt *stmt){
    free(stmt);
}

void free_expression(Expr *expr){
    free(expr);
}