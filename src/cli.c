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
        case TOKEN_RIGHT_PAREN:
        case TOKEN_LEFT_BRACE:
        case TOKEN_RIGHT_BRACE:
        case TOKEN_COMMA:
        case TOKEN_DOT:
        case TOKEN_MINUS:
        case TOKEN_PLUS:
        case TOKEN_SEMICOLON:
        case TOKEN_SLASH:
        case TOKEN_STAR: 
            fprintf(stdout, "%s %.*s null\n", token.type, token.length, token.start);
            break;
    }
}