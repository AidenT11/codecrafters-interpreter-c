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

typedef struct {
    Token *tokens;
    size_t count;
    size_t size;
} Token_Array;

typedef struct {
    enum { Literal, Grouping } type;
    union {
        const char *left;
        Token operator;
        const char *right;
    } parts;
} Expr;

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

Token *find_lexeme(const char *key);
int scan_file(const char *file_contents, Token_Array *token_array);

Token_Array* innit_token_array();
void add_token_array(Token_Array *token_array, Token token);
void free_token_array(Token_Array *token_array); 

Expr* primary(Token token, int *i);

int main(int argc, char *argv[]) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 3) {
        fprintf(stderr, "Usage: ./your_program tokenize <filename>\n");
        return 1;
    }

    const char *command = argv[1];

    Token_Array *token_array = innit_token_array();
    char *file_contents = read_file_contents(argv[2]);
    int error_val = scan_file(file_contents, token_array);

    if (strcmp(command, "tokenize") == 0) {
        // You can use print statements as follows for debugging, they'll be visible when running tests.
        fprintf(stderr, "Logs from your program will appear here!\n");

        if (strlen(file_contents) > 0) {
            // fprintf(stderr, "Scanner not implemented\n");
            // exit(1);
            for (int i = 0; i < token_array -> count; i++){
                fprintf(stdout, "%s %s %s\n", token_array -> tokens[i].token_name, token_array -> tokens[i].key,
                    token_array -> tokens[i].value);
            }
            free_token_array(token_array);
        }
        fprintf(stdout, "EOF  null\n");

        free(file_contents);

        if (error_val == 65){
            return 65;
        }
    } else if (strcmp(command, "parse") == 0){
        //Implement parsing
        for (int i = 0; i < token_array -> count; i++){
            Token token = token_array -> tokens[i];
            Expr* expression = primary(token, &i);
            if (expression == NULL){
                continue;
            }
            
            if (expression -> type == Literal){
                fprintf(stdout, "%s\n", expression -> parts.left);
            } else if (expression -> type == Grouping){
                if (strcmp(expression -> parts.operator.token_name, "TRUE") == 0 || strcmp(expression -> parts.operator.token_name, "FALSE") == 0 || 
                    strcmp(expression -> parts.operator.token_name, "NIL") == 0){
                    fprintf(stdout, "%s %s %s\n", expression -> parts.left, expression -> parts.operator.key, expression -> parts.right);
                } else if (strcmp(expression -> parts.operator.token_name, "NUMBER") == 0 || strcmp(expression -> parts.operator.token_name, "STRING") == 0){
                    fprintf(stdout, "%s %s %s\n", expression -> parts.left, expression -> parts.operator.value, expression -> parts.right);
                }
            }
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

Token *find_lexeme(const char *key){
    for (int i = 0; i < sizeof(tokens) / sizeof(Token); i++){
        if (strcmp(tokens[i].key, key) == 0){
            return &tokens[i];
        }
    }
    return NULL;
}

void scan_string_literal(const char *file_contents, Token_Array *token_array, size_t *pos, size_t len, uint line_num, uint *return_val){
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

    Token token;
    token.token_name = strdup("STRING");
    token.value = strdup(buffer);

    size_t key_len = strlen(buffer) + 3;
    char *temp_key = malloc(key_len);
    snprintf(temp_key, key_len, "\"%s\"", buffer);
    token.key = temp_key;

    add_token_array(token_array, token);
    //fprintf(stdout, "STRING \"%s\" %s\n", buffer, buffer);
}

void scan_identifier(const char *file_contents, Token_Array *token_array, size_t *pos, size_t len){
    const uint buffer_len = 1024;
    char buffer[buffer_len];
    uint i = 0;

    while (isalpha(file_contents[*pos]) != 0 || file_contents[*pos] == '_' || isdigit(file_contents[*pos]) != 0){
        if (*pos >= len){
            break;
        }
        buffer[i] = file_contents[*pos];
        (*pos)++;
        i++;
    }

    buffer[i] = '\0';
    Token *temp_token = find_lexeme(buffer);
    if (temp_token != NULL){
        add_token_array(token_array, *temp_token);
        //fprintf(stdout, "%s %s %s\n", temp_token->token_name, temp_token->key, temp_token->value);
    } else {
        Token token;
        token.token_name = strdup("IDENTIFIER");
        token.key = strdup(buffer);
        token.value = strdup("null");
        add_token_array(token_array, token);
        //fprintf(stdout, "IDENTIFIER %s null\n", buffer);
    }
    (*pos)--;
}

void scan_number_literal(const char *file_contents, Token_Array *token_array, size_t *pos, size_t len){
    const uint buffer_len = 1024;
    char buffer[buffer_len];
    uint i = 0;
    bool decimal = false;
    uint decimal_count = 0;

    while (isdigit(file_contents[*pos]) != 0 || file_contents[*pos] == '.'){
        if (i >= len){
            break;
        }
        if (file_contents[*pos] == '.'){
            if (decimal == true){
                break;
            } else {
                decimal = true;
            }
        }
        if (decimal == true && file_contents[*pos] != '.'){
            decimal_count++;
        }
        buffer[i] = file_contents[*pos];
        i++;
        (*pos)++;
    }
    if (file_contents[(*pos) - 1] == '.'){
        i--;
        decimal = false;
    }
    if (decimal == true){
        int k = i - 1;
        while (buffer[k] == '0'){
            decimal_count--;
            k--;
        }
    }
    if (decimal_count == 0){
        decimal_count = 1;
    }
    buffer[i] = '\0';

    double value = atof(buffer);

    Token token;
    token.token_name = strdup("NUMBER");
    token.key = strdup(buffer);

    uint value_len = snprintf(NULL, 0, "%.*f", decimal_count, value) + 1;
    char *temp_value = malloc(value_len);
    snprintf(temp_value, value_len, "%.*f", decimal_count, value);
    token.value = temp_value;

    add_token_array(token_array, token);
    //fprintf(stdout, "NUMBER %s %.*f\n", buffer, decimal_count, value);
    (*pos)--;
}

int scan_file(const char *file_contents, Token_Array *token_array){
    uint line_num = 1;
    uint ret = 0;
    const uint buffer_len = 1024;
    size_t len = strlen(file_contents);

    for (size_t i = 0; i < len; i++){
        Token *token = NULL;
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
                scan_string_literal(file_contents, token_array, &i, len, line_num, &ret);
                continue;
            }

            if (isalpha(file_contents[i]) != 0 || file_contents[i] == '_'){
                scan_identifier(file_contents, token_array, &i, len);
                continue;
            }

            if (isdigit(file_contents[i]) != 0){
                scan_number_literal(file_contents, token_array, &i, len);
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
                add_token_array(token_array, *token);
                //fprintf(stdout, "%s %s %s\n", token->token_name, token->key, token->value);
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

Token_Array* innit_token_array(){
    Token_Array *arr = malloc(sizeof(Token_Array));
    if (!arr) return NULL;

    arr -> size = 32;
    arr -> count = 0;
    arr -> tokens = malloc(sizeof(Token) * arr->size);

    if (!arr -> tokens) {
        free(arr);
        return NULL;
    }

    return arr;
}

void add_token_array(Token_Array *token_array, Token token){
    if (token_array -> count == token_array -> size){
        token_array -> size *= 2;
        Token *temp_arr = realloc(token_array -> tokens, sizeof(Token) * token_array -> size);

        if (!temp_arr){
            fprintf(stderr, "Could not realloc token array");
            return;
        }

        token_array -> tokens = temp_arr;
    }

    token_array -> tokens[token_array -> count] = token;
    token_array -> count++;
}

void free_token_array(Token_Array *token_array){
    free(token_array -> tokens);
    free(token_array);
}

Expr* primary(Token token, int *i){
    if (strcmp(token.token_name, "TRUE") == 0 || strcmp(token.token_name, "FALSE") == 0 || 
        strcmp(token.token_name, "NIL") == 0){
        Expr *expression = malloc(sizeof(Expr));
        expression -> parts.left = token.key;
        expression -> type = Literal;
        return expression;
    }

    if (strcmp(token.token_name, "NUMBER") == 0 || strcmp(token.token_name, "STRING") == 0){
        Expr *expression = malloc(sizeof(Expr));
        expression -> parts.left = token.value;
        expression -> type = Literal;
        return expression;
    }

    if (strcmp(token.token_name, "LEFT_PAREN") == 0){
        (*i)+= 2;
        Expr *expression = malloc(sizeof(Expr));
        expression -> type = Grouping;
        expression -> parts.left = "(group";
        expression -> parts.operator = token;
        expression -> parts.right = ")";


        return expression;
    }

    return NULL;
}