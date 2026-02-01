#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char *read_file_contents(const char *filename);

typedef struct {
    const char *key;
    const char *token_name;
    const char *value;
} Token;

static Token tokens[] = {
    {"(", "LEFT_PAREN", "null"}, {")", "RIGHT_PAREN", "null"},
    {"{", "LEFT_BRACE", "null"}, {"}", "RIGHT_BRACE", "null"},
    {";", "SEMICOLON", "null"},  {",", "COMMA", "null"},
    {".", "DOT", "null"},        {"-", "MINUS", "null"},
    {"+", "PLUS", "null"},       {"/", "SLASH", "null"},
    {"=", "EQUAL", "null"},      {"==", "EQUAL_EQUAL", "null"},
    {">", "GREATER", "null"},    {">=", "GREATER_EQUAL", "null"},
    {"<", "LESS", "null"},       {"<=", "LESS_EQUAL", "null"},
    {"!", "BANG", "null"},       {"!=", "BANG_EQUAL", "null"},
    {"*", "STAR", "null"},       {"and", "AND", "null"},
    {"class", "CLASS", "null"},  {"else", "ELSE", "null"},
    {"false", "FALSE", "null"},  {"for", "FOR", "null"},
    {"fun", "FUN", "null"},      {"if", "IF", "null"},
    {"nil", "NIL", "null"},      {"or", "OR", "null"},
    {"print", "PRINT", "null"},  {"return", "RETURN", "null"},
    {"super", "SUPER", "null"},  {"this", "THIS", "null"},
    {"true", "TRUE", "null"},    {"var", "VAR", "null"},
    {"while", "WHILE", "null"},
};

const Token *find_lexeme(const char *key);
int scan_file(const char *file_contents);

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

        int error_val = 0;

        if (strlen(file_contents) > 0) {
            // fprintf(stderr, "Scanner not implemented\n");
            // exit(1);
            error_val = scan_file(file_contents);
        }
        fprintf(stdout, "EOF  null\n");

        free(file_contents);

        if (error_val == 65){
            return 65;
        }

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

const Token *find_lexeme(const char *key){
    for (int i = 0; i < sizeof(tokens) / sizeof(Token); i++){
        if (strcmp(tokens[i].key, key) == 0){
            return &tokens[i];
        }
    }
    return NULL;
}

void scan_string_literal(const char *file_contents, size_t *pos, size_t len, uint line_num, uint *return_val){
    const uint buffer_len = 1024;
    char buffer[buffer_len];
    uint i = 0;
    (*pos)++;

    while (file_contents[*pos] != '\"'){
        if (*pos >= len){
            fprintf(stderr, "[line %d] Error: Unterminated string.\n", line_num);
            *return_val = 65;
            return;
        }
        if (i >= buffer_len - 1){
            fprintf(stderr, "[line %d] Error: String too long.\n", line_num);
            *return_val = 65;
            return;
        }
        buffer[i] = file_contents[*pos];
        i++;
        (*pos)++;
    }
    
    buffer[i] = '\0';
    fprintf(stdout, "STRING \"%s\" %s\n", buffer, buffer);
    return;
}

int scan_file(const char *file_contents){
    uint line_num = 1;
    uint ret = 0;
    const uint buffer_len = 1024;
    size_t len = strlen(file_contents);

    for (size_t i = 0; i < len; i++){
        const Token *token = NULL;
        char temp_string[3] = {file_contents[i], '\0', '\0'};

        if (file_contents[i] != '\n'){

            if (file_contents[i] == '/' && file_contents[i + 1] == '/'){
                while (i < len && file_contents[i] != '\n'){
                    i++;
                }
                line_num++;
                continue;
            }

            if (file_contents[i] == ' ' || file_contents[i] == '\t'){
                continue;
            }

            if (file_contents[i] == '\"'){
                char buffer[buffer_len];
                int j = 0;
                i++;

                while (file_contents[i] != '\"'){
                    if (i >= len){
                        fprintf(stderr, "[line %d] Error: Unterminated string.\n", line_num);
                        ret = 65;
                        break;
                    }
                    if (j >= buffer_len - 1){
                        fprintf(stderr, "[line %d] Error: String too long.\n", line_num);
                        ret = 65;
                        break;
                    }
                    buffer[j] = file_contents[i];
                    j++;
                    i++;
                }

                if (i >= len){
                    continue;
                }
                
                buffer[j] = '\0';

                char key[j+3];
                key[0] = '\"';
                strncpy(key + 1, buffer, j);
                key[j+1] = '\"';
                key[j+2] = '\0';
                fprintf(stdout, "STRING %s %s\n", key, buffer);
                continue;
            }

            if (isalpha(file_contents[i]) != 0 || file_contents[i] == '_'){
                char buffer[buffer_len];
                buffer[0] = file_contents[i];
                i++;
                int j = 1;
                while (isalpha(file_contents[i]) != 0 || file_contents[i] == '_' || isdigit(file_contents[i]) != 0){
                    if (i >= len){
                        break;
                    }
                    buffer[j] = file_contents[i];
                    i++;
                    j++;
                }

                buffer[j] = '\0';
                token = find_lexeme(buffer);
                if (token != NULL){
                    fprintf(stdout, "%s %s %s\n", token->token_name, token->key, token->value);
                } else {
                    fprintf(stdout, "IDENTIFIER %s null\n", buffer);
                }
                i--;
                continue;
            }

            if (isdigit(file_contents[i]) != 0){
                    char buffer[buffer_len];
                    bool decimal = false;
                    buffer[0] = file_contents[i];
                    int j = 1;
                    int decimal_count = 0;
                    i++;
                while (isdigit(file_contents[i]) != 0 || file_contents[i] == '.'){
                    if (i >= len){
                        break;
                    }
                    if (file_contents[i] == '.'){
                        if (decimal == true){
                            break;
                        } else {
                            decimal = true;
                        }
                    }
                    if (decimal == true && file_contents[i] != '.'){
                        decimal_count++;
                    }
                    buffer[j] = file_contents[i];
                    j++;
                    i++;
                }
                if (decimal == true){
                    int k = j - 1;
                    while (buffer[k] == '0'){
                        decimal_count--;
                        k--;
                    }
                }
                if (decimal_count == 0){
                    decimal_count = 1;
                }
                buffer[j] = '\0';
                double value = atof(buffer);
                fprintf(stdout, "NUMBER %s %.*f\n", buffer, decimal_count, value);
                i--;
                continue;
            }

            if (i < len - 1 && 
                (file_contents[i] == '=' || file_contents[i] == '!' || 
                 file_contents[i] == '>' || file_contents[i] == '<')){
                
                temp_string[1] = file_contents[i + 1];
                token = find_lexeme(temp_string);

                if (token != NULL) {
                    i++;
                } else {
                    temp_string[1] = '\0';
                    token = find_lexeme(temp_string);
                }    
            } else {
                token = find_lexeme(temp_string);
            }

            if (token != NULL){
                fprintf(stdout, "%s %s %s\n", token->token_name, token->key, token->value);
            } else {
                fprintf(stderr, "[line %d] Error: Unexpected character: %c\n", line_num, file_contents[i]);
                ret = 65;
            }
        } else {
            line_num++;
        }
    }
    return ret;
}       