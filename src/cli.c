#include <stdio.h>
#include <stdlib.h>  

#include "common.h"
#include "cli.h"
#include "scanner.h"

void tokenise(const char* source){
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
        
        //Number literal
        case TOKEN_NUMBER:
        {
            char number_string[token.length + 1];
            snprintf(number_string, token.length + 1, "%.*s", token.length, token.start);
            number_string[token.length] = '\0'; 
            double number = strtod(number_string, NULL);
            if (number == (int)number){
                fprintf(stdout, "NUMBER %s %.1lf\n", number_string, number);
            } else {
                fprintf(stdout, "NUMBER %s %s\n", number_string, number_string);
            }
            break;
        }

        //String literal
        case TOKEN_STRING:
            fprintf(stdout, "STRING %.*s %.*s\n", token.length, token.start, token.length - 2, token.start + 1);
            break;
        
        //Error token
        case TOKEN_ERROR:
            fprintf(stderr, "%.*s\n", token.length, token.start);
            break;

        //End of file token
        case TOKEN_EOF:
            fprintf(stdout, "EOF  null\n");
            break;
    }
}