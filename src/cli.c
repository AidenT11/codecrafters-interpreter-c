#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "cli.h"
#include "scanner.h"

void tokenise(const char* source){
    init_scanner(source);
    
    int line = -1;

    for (;;){
        Token token = scan_token();
        
        disassemble_token(token);

        if (token.type == TOKEN_EOF)
            break;
        if (token.type == TOKEN_ERROR)
            exit(65);
    }
}

void disassemble_token(Token token){
    switch (token.type){
        //Single character tokens
        case TOKEN_LEFT_PAREN: 
            fprintf(stdout, "LEFT_PAREN ( null");
            break;
        case TOKEN_RIGHT_PAREN:
            fprintf(stdout, "RIGHT_PAREN ) null");
            break;
        case TOKEN_LEFT_BRACE:
            fprintf(stdout, "LEFT_BRACE { null");
            break;
        case TOKEN_RIGHT_BRACE:
            fprintf(stdout, "RIGHT_BRACE } null");
            break;
        case TOKEN_COMMA:
            fprintf(stdout, "COMMA , null");
            break;
        case TOKEN_DOT:
            fprintf(stdout, "DOT . null");
            break;
        case TOKEN_MINUS:
            fprintf(stdout, "MINUS - null");
            break;
        case TOKEN_PLUS:
            fprintf(stdout, "PLUS + null");
            break;
        case TOKEN_SEMICOLON:
            fprintf(stdout, "SEMICOLON ; null");
            break;
        case TOKEN_SLASH:
            fprintf(stdout, "SLASH / null");
            break;
        case TOKEN_STAR: 
            fprintf(stdout, "STAR * null");
            break;
        
        //End of file token
        case TOKEN_EOF:
            fprintf(stdout, "EOF  null\n");
            break;
    }
}