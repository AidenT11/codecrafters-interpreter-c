#include <stdio.h>
#include <stdlib.h>  

#include "cli.h"
#include "scanner.h"
#include "ast.h"
#include "object.h"
#include "evaluater.h"

void tokenise(const char *source){
    init_scanner(source);
    
    bool error_occured = false;

    for (;;){
        Token token = scan_token();
        
        disassemble_token(token);

        if (token.type == TOKEN_EOF)
            break;
        if (token.type == TOKEN_ERROR)
            error_occured = true;
    }

    if (error_occured)
        exit(65);
}

void parse(const char *source){
    init_scanner(source);

    Expr* expr = parse_expression();

    disassemble_expression(expr);

    free_expression(expr);
}

void evaluate(const char *source){
    init_scanner(source);

    Expr *expr = parse_expression();

    Value value = evaluate_expression(expr);

    evaluate_value(value);

    free_expression(expr);
}

void interpret(const char *source){
    init_scanner(source);
    init_parser();
    init_environment(32);

    for (;;){
        Stmt *stmt = parse_statement();

        execute_statement(stmt);

        free_statement(stmt);
    }
}

void disassemble_token(Token token){
    switch (token.type){
        //Single character tokens
        case TOKEN_LEFT_PAREN: 
            fprintf(stdout, "LEFT_PAREN ( null\n");
            break;
        case TOKEN_RIGHT_PAREN:
            fprintf(stdout, "RIGHT_PAREN ) null\n");
            break;
        case TOKEN_LEFT_BRACE:
            fprintf(stdout, "LEFT_BRACE { null\n");
            break;
        case TOKEN_RIGHT_BRACE:
            fprintf(stdout, "RIGHT_BRACE } null\n");
            break;
        case TOKEN_COMMA:
            fprintf(stdout, "COMMA , null\n");
            break;
        case TOKEN_DOT:
            fprintf(stdout, "DOT . null\n");
            break;
        case TOKEN_MINUS:
            fprintf(stdout, "MINUS - null\n");
            break;
        case TOKEN_PLUS:
            fprintf(stdout, "PLUS + null\n");
            break;
        case TOKEN_SEMICOLON:
            fprintf(stdout, "SEMICOLON ; null\n");
            break;
        case TOKEN_SLASH:
            fprintf(stdout, "SLASH / null\n");
            break;
        case TOKEN_STAR: 
            fprintf(stdout, "STAR * null\n");
            break;
        case TOKEN_BANG:
            fprintf(stdout, "BANG ! null\n");
            break;
        case TOKEN_EQUAL:
            fprintf(stdout, "EQUAL = null\n");
            break;
        case TOKEN_GREATER:
            fprintf(stdout, "GREATER > null\n");
            break;
        case TOKEN_LESS:
            fprintf(stdout, "LESS < null\n");
            break;

        //Double character tokens
        case TOKEN_BANG_EQUAL:
            fprintf(stdout, "BANG_EQUAL != null\n");
            break;
        case TOKEN_EQUAL_EQUAL:
            fprintf(stdout, "EQUAL_EQUAL == null\n");
            break;
        case TOKEN_GREATER_EQUAL:
            fprintf(stdout, "GREATER_EQUAL >= null\n");
            break;
        case TOKEN_LESS_EQUAL:
            fprintf(stdout, "LESS_EQUAL <= null\n");
            break;

        //Reserved keywords
        case TOKEN_AND:
            fprintf(stdout, "AND and null\n");
            break;
        case TOKEN_CLASS:
            fprintf(stdout, "CLASS class null\n");
            break;
        case TOKEN_ELSE:
            fprintf(stdout, "ELSE else null\n");
            break;
        case TOKEN_FALSE:
            fprintf(stdout, "FALSE false null\n");
            break;
        case TOKEN_FOR:
            fprintf(stdout, "FOR for null\n");
            break;
        case TOKEN_FUN:
            fprintf(stdout, "FUN fun null\n");
            break;
        case TOKEN_IF:
            fprintf(stdout, "IF if null\n");
            break;
        case TOKEN_NIL:
            fprintf(stdout, "NIL nil null\n");
            break;
        case TOKEN_OR:
            fprintf(stdout, "OR or null\n");
            break;
        case TOKEN_PRINT:
            fprintf(stdout, "PRINT print null\n");
            break;
        case TOKEN_RETURN:
            fprintf(stdout, "RETURN return null\n");
            break;
        case TOKEN_SUPER:
            fprintf(stdout, "SUPER super null\n");
            break;
        case TOKEN_THIS:
            fprintf(stdout, "THIS this null\n");
            break;
        case TOKEN_TRUE:
            fprintf(stdout, "TRUE true null\n");
            break;
        case TOKEN_VAR:
            fprintf(stdout, "VAR var null\n");
            break;
        case TOKEN_WHILE:
            fprintf(stdout, "WHILE while null\n");
            break;
        
        //Number literal
        case TOKEN_NUMBER:
        {
            char number_string[token.length + 1];
            snprintf(number_string, token.length + 1, "%.*s", token.length, token.start);
            number_string[token.length] = '\0'; 
            double number = strtod(number_string, NULL);
            if (number == (int)number){
                fprintf(stdout, "NUMBER %s %.1f\n", number_string, number);
            } else {
                int i = token.length - 1;
                while (number_string[i] == '0') i--;
                number_string[i+1] = '\0';
                fprintf(stdout, "NUMBER %.*s %s\n", token.length, token.start, number_string);
            }
            break;
        }

        //String literal
        case TOKEN_STRING:
            fprintf(stdout, "STRING %.*s %.*s\n", token.length, token.start, token.length - 2, token.start + 1);
            break;

        //Identifier
        case TOKEN_IDENTIFIER:
            fprintf(stdout, "IDENTIFIER %.*s null\n", token.length, token.start);
            break;
        
        //Error token
        case TOKEN_ERROR:
            fprintf(stderr, "[line %d] Error: %.*s\n", token.line, token.length, token.start);
            break;

        //End of file token
        case TOKEN_EOF:
            fprintf(stdout, "EOF  null\n");
            break;
    }
}

void disassemble_expression(Expr *expr){
    switch(expr->type){
        case EXPR_LITERAL:
            print_value(expr->as.literal);
            break;
        case EXPR_GROUPING:
            fprintf(stdout, "(group ");
            disassemble_expression(expr->as.grouping.expression);
            fprintf(stdout, ")");
            break;
        case EXPR_UNARY:
            fprintf(stdout, "(");
            disassemble_operator(expr->as.unary.operator);
            disassemble_expression(expr->as.unary.expression);
            fprintf(stdout, ")");
            break;
        case EXPR_BINARY:
            fprintf(stdout, "(");
            disassemble_operator(expr->as.binary.operator);
            disassemble_expression(expr->as.binary.expression_left);
            fprintf(stdout, " ");
            disassemble_expression(expr->as.binary.expression_right);
            fprintf(stdout, ")");
            break;
    }
}

void disassemble_operator(Token operator){
    switch (operator.type){
        case TOKEN_BANG:
            fprintf(stdout, "! ");
            break;
        case TOKEN_MINUS:
            fprintf(stdout, "- ");
            break;
        case TOKEN_SLASH:
            fprintf(stdout, "/ ");
            break;
        case TOKEN_STAR:
            fprintf(stdout, "* ");
            break;
        case TOKEN_PLUS:
            fprintf(stdout, "+ ");
            break;
        case TOKEN_GREATER:
            fprintf(stdout, "> ");
            break;
        case TOKEN_GREATER_EQUAL:
            fprintf(stdout, ">= ");
            break;
        case TOKEN_LESS:
            fprintf(stdout, "< ");
            break;
        case TOKEN_LESS_EQUAL:
            fprintf(stdout, "<= ");
            break;
        case TOKEN_BANG_EQUAL:
            fprintf(stdout, "!= ");
            break;
        case TOKEN_EQUAL_EQUAL:
            fprintf(stdout, "== ");
            break;
    }
}