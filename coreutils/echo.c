/* BerlyxCoreUtils - echo command
 * Display text for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Main echo function
int main(int argc, char* argv[]) {
    int no_newline = 0;
    int interpret_escapes = 0;
    int files_start = 1;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            no_newline = 1;
            files_start = i + 1;
        } else if (strcmp(argv[i], "-e") == 0) {
            interpret_escapes = 1;
            files_start = i + 1;
        } else if (strcmp(argv[i], "-E") == 0) {
            interpret_escapes = 0;
            files_start = i + 1;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: echo [OPTIONS] [STRING]...\n");
            printf("Options:\n");
            printf("  -n    Do not output the trailing newline\n");
            printf("  -e    Enable interpretation of backslash escapes\n");
            printf("  -E    Disable interpretation of backslash escapes (default)\n");
            printf("  -h    Show this help\n");
            printf("\nEscape sequences (with -e):\n");
            printf("  \\n    newline\n");
            printf("  \\t    tab\n");
            printf("  \\r    carriage return\n");
            printf("  \\\\    backslash\n");
            return 0;
        } else {
            files_start = i;
            break;
        }
    }
    
    // If no arguments, just print newline
    if (files_start >= argc) {
        if (!no_newline) {
            printf("\n");
        }
        return 0;
    }
    
    // Process each argument
    for (int i = files_start; i < argc; i++) {
        if (i > files_start) {
            printf(" ");
        }
        
        if (interpret_escapes) {
            // Process escape sequences
            const char* str = argv[i];
            while (*str) {
                if (*str == '\\' && *(str + 1)) {
                    switch (*(str + 1)) {
                        case 'n':
                            printf("\n");
                            str += 2;
                            break;
                        case 't':
                            printf("\t");
                            str += 2;
                            break;
                        case 'r':
                            printf("\r");
                            str += 2;
                            break;
                        case '\\':
                            printf("\\");
                            str += 2;
                            break;
                        default:
                            printf("%c", *str);
                            str++;
                            break;
                    }
                } else {
                    printf("%c", *str);
                    str++;
                }
            }
        } else {
            printf("%s", argv[i]);
        }
    }
    
    if (!no_newline) {
        printf("\n");
    }
    
    return 0;
}
