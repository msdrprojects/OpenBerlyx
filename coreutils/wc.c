/* BerlyxCoreUtils - wc command
 * Word count for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Main wc function
int main(int argc, char* argv[]) {
    int show_lines = 0;
    int show_words = 0;
    int show_bytes = 0;
    int show_chars = 0;
    int files_start = 1;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (int j = 1; argv[i][j]; j++) {
                switch (argv[i][j]) {
                    case 'l':
                        show_lines = 1;
                        break;
                    case 'w':
                        show_words = 1;
                        break;
                    case 'c':
                        show_bytes = 1;
                        break;
                    case 'm':
                        show_chars = 1;
                        break;
                    case 'h':
                        printf("Usage: wc [OPTIONS] [FILE]...\n");
                        printf("Options:\n");
                        printf("  -l    Print line count\n");
                        printf("  -w    Print word count\n");
                        printf("  -c    Print byte count\n");
                        printf("  -m    Print character count\n");
                        printf("  -h    Show this help\n");
                        return 0;
                    default:
                        printf("wc: unknown option '%c'\n", argv[i][j]);
                        return 1;
                }
            }
        } else {
            files_start = i;
            break;
        }
    }
    
    // If no options specified, show all
    if (!show_lines && !show_words && !show_bytes && !show_chars) {
        show_lines = show_words = show_bytes = 1;
    }
    
    // If no files specified, read from stdin
    if (files_start >= argc) {
        char line[1024];
        int lines = 0;
        int words = 0;
        int bytes = 0;
        int chars = 0;
        
        while (fgets(line, sizeof(line), stdin)) {
            lines++;
            bytes += strlen(line);
            chars += strlen(line);
            
            // Count words
            char* token = strtok(line, " \t\n");
            while (token) {
                words++;
                token = strtok(NULL, " \t\n");
            }
        }
        
        if (show_lines) printf("%d ", lines);
        if (show_words) printf("%d ", words);
        if (show_bytes) printf("%d ", bytes);
        if (show_chars) printf("%d ", chars);
        printf("\n");
        
        return 0;
    }
    
    // Process each file
    int total_lines = 0;
    int total_words = 0;
    int total_bytes = 0;
    int total_chars = 0;
    
    for (int i = files_start; i < argc; i++) {
        FILE* file = fopen(argv[i], "r");
        if (!file) {
            printf("wc: %s: No such file or directory\n", argv[i]);
            continue;
        }
        
        char line[1024];
        int lines = 0;
        int words = 0;
        int bytes = 0;
        int chars = 0;
        
        while (fgets(line, sizeof(line), file)) {
            lines++;
            bytes += strlen(line);
            chars += strlen(line);
            
            // Count words
            char* token = strtok(line, " \t\n");
            while (token) {
                words++;
                token = strtok(NULL, " \t\n");
            }
        }
        
        if (show_lines) printf("%d ", lines);
        if (show_words) printf("%d ", words);
        if (show_bytes) printf("%d ", bytes);
        if (show_chars) printf("%d ", chars);
        printf("%s\n", argv[i]);
        
        total_lines += lines;
        total_words += words;
        total_bytes += bytes;
        total_chars += chars;
        
        fclose(file);
    }
    
    // Show totals if multiple files
    if (argc - files_start > 1) {
        if (show_lines) printf("%d ", total_lines);
        if (show_words) printf("%d ", total_words);
        if (show_bytes) printf("%d ", total_bytes);
        if (show_chars) printf("%d ", total_chars);
        printf("total\n");
    }
    
    return 0;
}
