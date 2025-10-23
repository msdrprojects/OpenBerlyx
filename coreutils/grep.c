/* BerlyxCoreUtils - grep command
 * Search text patterns for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Main grep function
int main(int argc, char* argv[]) {
    int case_insensitive = 0;
    int invert_match = 0;
    int show_line_numbers = 0;
    int show_count = 0;
    int show_filename = 0;
    int files_start = 1;
    char* pattern = NULL;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (int j = 1; argv[i][j]; j++) {
                switch (argv[i][j]) {
                    case 'i':
                        case_insensitive = 1;
                        break;
                    case 'v':
                        invert_match = 1;
                        break;
                    case 'n':
                        show_line_numbers = 1;
                        break;
                    case 'c':
                        show_count = 1;
                        break;
                    case 'H':
                        show_filename = 1;
                        break;
                    case 'h':
                        printf("Usage: grep [OPTIONS] PATTERN [FILE]...\n");
                        printf("Options:\n");
                        printf("  -i    Ignore case distinctions\n");
                        printf("  -v    Invert the sense of matching\n");
                        printf("  -n    Print line numbers\n");
                        printf("  -c    Print count of matching lines\n");
                        printf("  -H    Print filename with output\n");
                        printf("  -h    Show this help\n");
                        return 0;
                    default:
                        printf("grep: unknown option '%c'\n", argv[i][j]);
                        return 1;
                }
            }
        } else {
            if (!pattern) {
                pattern = argv[i];
            } else {
                files_start = i;
                break;
            }
        }
    }
    
    if (!pattern) {
        printf("grep: missing pattern\n");
        return 1;
    }
    
    // If no files specified, read from stdin
    if (files_start >= argc) {
        char line[1024];
        int line_number = 1;
        int match_count = 0;
        
        while (fgets(line, sizeof(line), stdin)) {
            // Remove trailing newline
            size_t len = strlen(line);
            if (len > 0 && line[len-1] == '\n') {
                line[len-1] = '\0';
            }
            
            // Simple pattern matching (would use regex in real implementation)
            char* match = strstr(line, pattern);
            if ((match != NULL) != invert_match) {
                if (show_count) {
                    match_count++;
                } else {
                    if (show_line_numbers) {
                        printf("%d:", line_number);
                    }
                    printf("%s\n", line);
                }
            }
            line_number++;
        }
        
        if (show_count) {
            printf("%d\n", match_count);
        }
        return 0;
    }
    
    // Process each file
    for (int i = files_start; i < argc; i++) {
        FILE* file = fopen(argv[i], "r");
        if (!file) {
            printf("grep: %s: No such file or directory\n", argv[i]);
            continue;
        }
        
        char line[1024];
        int line_number = 1;
        int match_count = 0;
        
        while (fgets(line, sizeof(line), file)) {
            // Remove trailing newline
            size_t len = strlen(line);
            if (len > 0 && line[len-1] == '\n') {
                line[len-1] = '\0';
            }
            
            // Simple pattern matching (would use regex in real implementation)
            char* match = strstr(line, pattern);
            if ((match != NULL) != invert_match) {
                if (show_count) {
                    match_count++;
                } else {
                    if (show_filename || argc - files_start > 1) {
                        printf("%s:", argv[i]);
                    }
                    if (show_line_numbers) {
                        printf("%d:", line_number);
                    }
                    printf("%s\n", line);
                }
            }
            line_number++;
        }
        
        if (show_count) {
            if (argc - files_start > 1) {
                printf("%s:%d\n", argv[i], match_count);
            } else {
                printf("%d\n", match_count);
            }
        }
        
        fclose(file);
    }
    
    return 0;
}
