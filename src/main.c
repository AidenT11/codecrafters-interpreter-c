#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_file_contents(const char *filename);

typedef struct {
    char key;
    const char *token_name;
    const char *value;
} Token;

static Token tokens[] = {
    {'(', "LEFT_PAREN", "null"}, {')', "RIGHT_PAREN", "null"},
    {'{', "LEFT_BRACE", "null"}, {'}', "RIGHT_BRACE", "null"},
    {';', "SEMICOLON", "null"},  {',', "COMMA", "null"},
    {'.', "DOT", "null"},        {'-', "MINUS", "null"},
    {'+', "PLUS", "null"},       {'/', "SLASH", "null"},
    {'*', "STAR", "null"},       {'\0', "EOF", "null"},
};

const Token *find_lexeme(char key);
void scan_file(const char *file_contents);

int main(int argc, char *argv[]) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 3) {
        fprintf(stderr, "Usage: ./your_program tokenize <filename>\n");
        return 1;
    }

    const char *command = argv[1];

    if (strcmp(command, "tokenize") == 0) {
        // You can use print statements as follows for debugging, they'll be visible when running tests.
        fprintf(stderr, "Logs from your program will appear here!\n");
        
        char *file_contents = read_file_contents(argv[2]);

        if (strlen(file_contents) > 0) {
            // fprintf(stderr, "Scanner not implemented\n");
            // exit(1);
            for(int i = 0; i < strlen(file_contents); i++){
                switch (file_contents[i]){
                    case '(':
                        fprintf(stdout, "LEFT_PAREN ( null\n");
                        break;
                    case ')':
                        fprintf(stdout, "RIGHT_PAREN ) null\n");
                        break;
                    case '{':
                        fprintf(stdout, "LEFT_BRACE { null\n");
                        break;
                    case '}':
                        fprintf(stdout, "RIGHT_BRACE } null\n");
                        break;
                    case ',':
                        fprintf(stdout, "COMMA , null\n");
                        break;
                    case '.':
                        fprintf(stdout, "DOT . null\n");
                        break;
                    case '-':
                        fprintf(stdout, "MINUS - null\n");
                        break;
                    case '+':
                        fprintf(stdout, "PLUS + null\n");
                        break;
                    case ';':
                        fprintf(stdout, "SEMICOLON ; null\n");
                        break;
                    case '/':
                        fprintf(stdout, "SLASH / null\n");
                        break;
                    case '*':
                        fprintf(stdout, "STAR * null\n");
                        break;
                    default:
                        fprintf(stderr, "Operator %c not implementated\n", file_contents[i]);
                        exit(65);
                }
            }
        } 
        printf("EOF  null\n"); // Placeholder, replace this line when implementing the scanner
        
        free(file_contents);
    } else {
        fprintf(stderr, "Unknown command: %s\n", command);
        return 1;
    }

    return 0;
}

char *read_file_contents(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error reading file: %s\n", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *file_contents = malloc(file_size + 1);
    if (file_contents == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(file_contents, 1, file_size, file);
    if (bytes_read < file_size) {
        fprintf(stderr, "Error reading file contents\n");
        free(file_contents);
        fclose(file);
        return NULL;
    }

    file_contents[file_size] = '\0';
    fclose(file);

    return file_contents;
}

const Token *find_lexeme(char key){
    for (int i = 0; i < sizeof(tokens) / sizeof(Token); i++){
        if (tokens[i].key == key){
            return &tokens[i];
        }
    }
}

void scan_file(const char *file_contents){
    for (size_t i = 0; i < strlen(file_contents); i++){
        const Token *token = find_lexeme(file_contents[i]);
        if (token != NULL){
            fprintf(stdout, "%s %c %s\n", token->token_name, token->key, token->value);
        }
    }
}