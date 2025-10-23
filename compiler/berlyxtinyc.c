/* BerlyxTinyC - OpenBerlyx Tiny C Compiler
 * Minimal C compiler for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// Compiler constants
#define MAX_SYMBOLS 1024
#define MAX_TOKENS 4096
#define MAX_NODES 2048
#define MAX_STRING_LENGTH 256
#define COMPILER_VERSION "1.0.0"

// Token types
typedef enum {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_CHAR,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_COMMENT
} token_type_t;

// Node types
typedef enum {
    NODE_PROGRAM,
    NODE_FUNCTION,
    NODE_VARIABLE,
    NODE_ASSIGNMENT,
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_CALL,
    NODE_IF,
    NODE_WHILE,
    NODE_RETURN,
    NODE_LITERAL,
    NODE_IDENTIFIER
} node_type_t;

// Data types
typedef enum {
    TYPE_VOID,
    TYPE_INT,
    TYPE_CHAR,
    TYPE_FLOAT,
    TYPE_POINTER,
    TYPE_ARRAY
} data_type_t;

// Token structure
typedef struct {
    token_type_t type;
    char value[MAX_STRING_LENGTH];
    int line;
    int column;
} token_t;

// Symbol structure
typedef struct {
    char name[MAX_STRING_LENGTH];
    data_type_t type;
    int scope;
    bool is_function;
    bool is_parameter;
    int address;
} symbol_t;

// AST node structure
typedef struct {
    node_type_t type;
    data_type_t data_type;
    char value[MAX_STRING_LENGTH];
    struct ast_node* left;
    struct ast_node* right;
    struct ast_node* children;
    struct ast_node* next;
} ast_node_t;

// Compiler state
static token_t tokens[MAX_TOKENS];
static symbol_t symbols[MAX_SYMBOLS];
static ast_node_t nodes[MAX_NODES];
static int token_count = 0;
static int symbol_count = 0;
static int node_count = 0;
static int current_token = 0;
static int current_scope = 0;
static char output_file[256] = "output.s";

// Forward declarations
void compiler_initialize(void);
void compiler_lex(const char* source);
void compiler_parse(void);
void compiler_generate_code(void);
void compiler_compile(const char* source_file, const char* output_file);
token_t compiler_get_next_token(void);
token_t compiler_peek_token(void);
ast_node_t* compiler_parse_program(void);
ast_node_t* compiler_parse_function(void);
ast_node_t* compiler_parse_statement(void);
ast_node_t* compiler_parse_expression(void);
ast_node_t* compiler_parse_term(void);
ast_node_t* compiler_parse_factor(void);
void compiler_add_symbol(const char* name, data_type_t type, bool is_function);
symbol_t* compiler_find_symbol(const char* name);
ast_node_t* compiler_create_node(node_type_t type, data_type_t data_type, const char* value);
void compiler_show_help(void);
void compiler_show_version(void);

// Initialize compiler
void compiler_initialize(void) {
    printf("BerlyxTinyC v%s - OpenBerlyx Tiny C Compiler\n", COMPILER_VERSION);
    
    token_count = 0;
    symbol_count = 0;
    node_count = 0;
    current_token = 0;
    current_scope = 0;
}

// Lexical analysis
void compiler_lex(const char* source) {
    printf("Performing lexical analysis...\n");
    
    const char* p = source;
    int line = 1;
    int column = 1;
    
    while (*p) {
        // Skip whitespace
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
            if (*p == '\n') {
                line++;
                column = 1;
            } else {
                column++;
            }
            p++;
        }
        
        if (*p == '\0') break;
        
        // Skip comments
        if (*p == '/' && *(p + 1) == '/') {
            while (*p && *p != '\n') {
                p++;
                column++;
            }
            continue;
        }
        
        if (*p == '/' && *(p + 1) == '*') {
            p += 2;
            column += 2;
            while (*p && !(*p == '*' && *(p + 1) == '/')) {
                if (*p == '\n') {
                    line++;
                    column = 1;
                } else {
                    column++;
                }
                p++;
            }
            if (*p) {
                p += 2;
                column += 2;
            }
            continue;
        }
        
        // Identifiers and keywords
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || *p == '_') {
            char identifier[MAX_STRING_LENGTH];
            int i = 0;
            
            while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || 
                   (*p >= '0' && *p <= '9') || *p == '_') {
                identifier[i++] = *p++;
                column++;
            }
            identifier[i] = '\0';
            
            // Check if it's a keyword
            if (strcmp(identifier, "int") == 0 || strcmp(identifier, "char") == 0 ||
                strcmp(identifier, "float") == 0 || strcmp(identifier, "void") == 0 ||
                strcmp(identifier, "if") == 0 || strcmp(identifier, "else") == 0 ||
                strcmp(identifier, "while") == 0 || strcmp(identifier, "for") == 0 ||
                strcmp(identifier, "return") == 0) {
                tokens[token_count].type = TOKEN_KEYWORD;
            } else {
                tokens[token_count].type = TOKEN_IDENTIFIER;
            }
            
            strcpy(tokens[token_count].value, identifier);
            tokens[token_count].line = line;
            tokens[token_count].column = column - i;
            token_count++;
        }
        // Numbers
        else if (*p >= '0' && *p <= '9') {
            char number[MAX_STRING_LENGTH];
            int i = 0;
            
            while (*p >= '0' && *p <= '9') {
                number[i++] = *p++;
                column++;
            }
            number[i] = '\0';
            
            tokens[token_count].type = TOKEN_NUMBER;
            strcpy(tokens[token_count].value, number);
            tokens[token_count].line = line;
            tokens[token_count].column = column - i;
            token_count++;
        }
        // Strings
        else if (*p == '"') {
            char string[MAX_STRING_LENGTH];
            int i = 0;
            p++; column++;
            
            while (*p && *p != '"') {
                string[i++] = *p++;
                column++;
            }
            if (*p == '"') {
                p++; column++;
            }
            string[i] = '\0';
            
            tokens[token_count].type = TOKEN_STRING;
            strcpy(tokens[token_count].value, string);
            tokens[token_count].line = line;
            tokens[token_count].column = column - i - 1;
            token_count++;
        }
        // Characters
        else if (*p == '\'') {
            char character[MAX_STRING_LENGTH];
            int i = 0;
            p++; column++;
            
            if (*p && *p != '\'') {
                character[i++] = *p++;
                column++;
            }
            if (*p == '\'') {
                p++; column++;
            }
            character[i] = '\0';
            
            tokens[token_count].type = TOKEN_CHAR;
            strcpy(tokens[token_count].value, character);
            tokens[token_count].line = line;
            tokens[token_count].column = column - i - 1;
            token_count++;
        }
        // Operators
        else if (*p == '+' || *p == '-' || *p == '*' || *p == '/' || *p == '%' ||
                 *p == '=' || *p == '!' || *p == '<' || *p == '>' || *p == '&' ||
                 *p == '|') {
            char operator[3];
            int i = 0;
            
            operator[i++] = *p++;
            column++;
            
            // Check for compound operators
            if ((*p == '=' && (*(p-1) == '=' || *(p-1) == '!' || *(p-1) == '<' || *(p-1) == '>')) ||
                (*p == '&' && *(p-1) == '&') ||
                (*p == '|' && *(p-1) == '|')) {
                operator[i++] = *p++;
                column++;
            }
            
            operator[i] = '\0';
            
            tokens[token_count].type = TOKEN_OPERATOR;
            strcpy(tokens[token_count].value, operator);
            tokens[token_count].line = line;
            tokens[token_count].column = column - i;
            token_count++;
        }
        // Delimiters
        else if (*p == '(' || *p == ')' || *p == '{' || *p == '}' ||
                 *p == '[' || *p == ']' || *p == ';' || *p == ',' ||
                 *p == '.') {
            tokens[token_count].type = TOKEN_DELIMITER;
            tokens[token_count].value[0] = *p;
            tokens[token_count].value[1] = '\0';
            tokens[token_count].line = line;
            tokens[token_count].column = column;
            token_count++;
            p++; column++;
        }
        else {
            p++; column++;
        }
    }
    
    // Add EOF token
    tokens[token_count].type = TOKEN_EOF;
    tokens[token_count].value[0] = '\0';
    tokens[token_count].line = line;
    tokens[token_count].column = column;
    token_count++;
    
    printf("Lexical analysis completed: %d tokens\n", token_count);
}

// Get next token
token_t compiler_get_next_token(void) {
    if (current_token < token_count) {
        return tokens[current_token++];
    }
    return tokens[token_count - 1]; // EOF
}

// Peek at next token
token_t compiler_peek_token(void) {
    if (current_token < token_count) {
        return tokens[current_token];
    }
    return tokens[token_count - 1]; // EOF
}

// Parse program
ast_node_t* compiler_parse_program(void) {
    printf("Performing syntax analysis...\n");
    
    ast_node_t* program = compiler_create_node(NODE_PROGRAM, TYPE_VOID, "program");
    ast_node_t* current = program;
    
    while (current_token < token_count - 1) {
        ast_node_t* function = compiler_parse_function();
        if (function) {
            if (current->children) {
                current->next = function;
                current = function;
            } else {
                current->children = function;
                current = function;
            }
        }
    }
    
    printf("Syntax analysis completed\n");
    return program;
}

// Parse function
ast_node_t* compiler_parse_function(void) {
    token_t token = compiler_get_next_token();
    
    if (token.type == TOKEN_KEYWORD && strcmp(token.value, "int") == 0) {
        token = compiler_get_next_token();
        if (token.type == TOKEN_IDENTIFIER) {
            ast_node_t* function = compiler_create_node(NODE_FUNCTION, TYPE_INT, token.value);
            
            // Add function to symbol table
            compiler_add_symbol(token.value, TYPE_INT, true);
            
            // Parse parameters
            token = compiler_get_next_token();
            if (token.type == TOKEN_DELIMITER && token.value[0] == '(') {
                // Parse function body
                token = compiler_get_next_token();
                if (token.type == TOKEN_DELIMITER && token.value[0] == '{') {
                    // Parse statements
                    while (current_token < token_count - 1) {
                        token = compiler_peek_token();
                        if (token.type == TOKEN_DELIMITER && token.value[0] == '}') {
                            compiler_get_next_token();
                            break;
                        }
                        ast_node_t* statement = compiler_parse_statement();
                        if (statement) {
                            if (function->children) {
                                ast_node_t* current = function->children;
                                while (current->next) {
                                    current = current->next;
                                }
                                current->next = statement;
                            } else {
                                function->children = statement;
                            }
                        }
                    }
                }
            }
            
            return function;
        }
    }
    
    return NULL;
}

// Parse statement
ast_node_t* compiler_parse_statement(void) {
    token_t token = compiler_peek_token();
    
    if (token.type == TOKEN_KEYWORD) {
        if (strcmp(token.value, "return") == 0) {
            compiler_get_next_token();
            ast_node_t* return_node = compiler_create_node(NODE_RETURN, TYPE_VOID, "return");
            return_node->left = compiler_parse_expression();
            return return_node;
        }
    }
    
    // Parse expression statement
    ast_node_t* expression = compiler_parse_expression();
    if (expression) {
        token = compiler_get_next_token();
        if (token.type == TOKEN_DELIMITER && token.value[0] == ';') {
            return expression;
        }
    }
    
    return NULL;
}

// Parse expression
ast_node_t* compiler_parse_expression(void) {
    return compiler_parse_term();
}

// Parse term
ast_node_t* compiler_parse_term(void) {
    ast_node_t* left = compiler_parse_factor();
    
    token_t token = compiler_peek_token();
    while (token.type == TOKEN_OPERATOR && 
           (strcmp(token.value, "+") == 0 || strcmp(token.value, "-") == 0)) {
        compiler_get_next_token();
        ast_node_t* right = compiler_parse_factor();
        
        ast_node_t* op_node = compiler_create_node(NODE_BINARY_OP, TYPE_INT, token.value);
        op_node->left = left;
        op_node->right = right;
        left = op_node;
        
        token = compiler_peek_token();
    }
    
    return left;
}

// Parse factor
ast_node_t* compiler_parse_factor(void) {
    token_t token = compiler_get_next_token();
    
    if (token.type == TOKEN_NUMBER) {
        return compiler_create_node(NODE_LITERAL, TYPE_INT, token.value);
    } else if (token.type == TOKEN_IDENTIFIER) {
        return compiler_create_node(NODE_IDENTIFIER, TYPE_INT, token.value);
    } else if (token.type == TOKEN_DELIMITER && token.value[0] == '(') {
        ast_node_t* expression = compiler_parse_expression();
        token = compiler_get_next_token();
        if (token.type == TOKEN_DELIMITER && token.value[0] == ')') {
            return expression;
        }
    }
    
    return NULL;
}

// Add symbol to symbol table
void compiler_add_symbol(const char* name, data_type_t type, bool is_function) {
    if (symbol_count < MAX_SYMBOLS) {
        strcpy(symbols[symbol_count].name, name);
        symbols[symbol_count].type = type;
        symbols[symbol_count].scope = current_scope;
        symbols[symbol_count].is_function = is_function;
        symbols[symbol_count].is_parameter = false;
        symbols[symbol_count].address = symbol_count * 4; // Simple addressing
        symbol_count++;
    }
}

// Find symbol in symbol table
symbol_t* compiler_find_symbol(const char* name) {
    for (int i = 0; i < symbol_count; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            return &symbols[i];
        }
    }
    return NULL;
}

// Create AST node
ast_node_t* compiler_create_node(node_type_t type, data_type_t data_type, const char* value) {
    if (node_count < MAX_NODES) {
        ast_node_t* node = &nodes[node_count++];
        node->type = type;
        node->data_type = data_type;
        strcpy(node->value, value);
        node->left = NULL;
        node->right = NULL;
        node->children = NULL;
        node->next = NULL;
        return node;
    }
    return NULL;
}

// Generate code
void compiler_generate_code(void) {
    printf("Generating assembly code...\n");
    
    FILE* output = fopen(output_file, "w");
    if (!output) {
        printf("Error: Cannot create output file %s\n", output_file);
        return;
    }
    
    // Write assembly header
    fprintf(output, "; Generated by BerlyxTinyC v%s\n", COMPILER_VERSION);
    fprintf(output, ".section .text\n");
    fprintf(output, ".global _start\n");
    fprintf(output, "_start:\n");
    
    // Generate code for each function
    for (int i = 0; i < symbol_count; i++) {
        if (symbols[i].is_function) {
            fprintf(output, "%s:\n", symbols[i].name);
            fprintf(output, "    push %%rbp\n");
            fprintf(output, "    mov %%rsp, %%rbp\n");
            fprintf(output, "    ; Function body would be generated here\n");
            fprintf(output, "    pop %%rbp\n");
            fprintf(output, "    ret\n");
        }
    }
    
    fclose(output);
    printf("Assembly code generated: %s\n", output_file);
}

// Compile source file
void compiler_compile(const char* source_file, const char* output_file) {
    printf("Compiling %s -> %s\n", source_file, output_file);
    
    // Read source file
    FILE* file = fopen(source_file, "r");
    if (!file) {
        printf("Error: Cannot open source file %s\n", source_file);
        return;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Read source code
    char* source = malloc(size + 1);
    fread(source, 1, size, file);
    source[size] = '\0';
    fclose(file);
    
    // Compile
    compiler_initialize();
    compiler_lex(source);
    compiler_parse_program();
    compiler_generate_code();
    
    free(source);
    printf("Compilation completed\n");
}

// Show help
void compiler_show_help(void) {
    printf("BerlyxTinyC - OpenBerlyx Tiny C Compiler\n");
    printf("Usage: berlyxtinyc [OPTIONS] SOURCE_FILE\n");
    printf("\n");
    printf("Options:\n");
    printf("  -o FILE    Output file (default: output.s)\n");
    printf("  -h         Show this help\n");
    printf("  -v         Show version\n");
    printf("\n");
    printf("Examples:\n");
    printf("  berlyxtinyc hello.c\n");
    printf("  berlyxtinyc -o hello.s hello.c\n");
}

// Show version
void compiler_show_version(void) {
    printf("BerlyxTinyC v%s\n", COMPILER_VERSION);
    printf("OpenBerlyx Tiny C Compiler\n");
}

// Main compiler function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        compiler_show_help();
        return 1;
    }
    
    char* source_file = NULL;
    strcpy(output_file, "output.s");
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            compiler_show_help();
            return 0;
        } else if (strcmp(argv[i], "-v") == 0) {
            compiler_show_version();
            return 0;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                strcpy(output_file, argv[++i]);
            } else {
                printf("Error: -o requires an output file\n");
                return 1;
            }
        } else if (argv[i][0] != '-') {
            source_file = argv[i];
        }
    }
    
    if (!source_file) {
        printf("Error: No source file specified\n");
        return 1;
    }
    
    compiler_compile(source_file, output_file);
    return 0;
}
