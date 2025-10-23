/* BerlyxCoreUtils - cp command
 * Copy files for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

// File operations
int open(const char* pathname, int flags) {
    // System call implementation
    return -1;
}

int close(int fd) {
    // System call implementation
    return 0;
}

ssize_t read(int fd, void* buf, size_t count) {
    // System call implementation
    return 0;
}

ssize_t write(int fd, const void* buf, size_t count) {
    // System call implementation
    return count;
}

// Main cp function
int main(int argc, char* argv[]) {
    int recursive = 0;
    int preserve = 0;
    int force = 0;
    int files_start = 1;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (int j = 1; argv[i][j]; j++) {
                switch (argv[i][j]) {
                    case 'r':
                    case 'R':
                        recursive = 1;
                        break;
                    case 'p':
                        preserve = 1;
                        break;
                    case 'f':
                        force = 1;
                        break;
                    case 'h':
                        printf("Usage: cp [OPTIONS] SOURCE... DEST\n");
                        printf("Options:\n");
                        printf("  -r, -R  Copy directories recursively\n");
                        printf("  -p      Preserve file attributes\n");
                        printf("  -f      Force overwrite\n");
                        printf("  -h      Show this help\n");
                        return 0;
                    default:
                        printf("cp: unknown option '%c'\n", argv[i][j]);
                        return 1;
                }
            }
        } else {
            files_start = i;
            break;
        }
    }
    
    // Check arguments
    if (files_start >= argc) {
        printf("cp: missing file operand\n");
        return 1;
    }
    
    if (files_start + 1 >= argc) {
        printf("cp: missing destination file operand after '%s'\n", argv[files_start]);
        return 1;
    }
    
    // Get source and destination
    char* source = argv[files_start];
    char* dest = argv[files_start + 1];
    
    // Check if source exists
    FILE* src_file = fopen(source, "r");
    if (!src_file) {
        printf("cp: %s: No such file or directory\n", source);
        return 1;
    }
    
    // Open destination file
    FILE* dest_file = fopen(dest, "w");
    if (!dest_file) {
        printf("cp: %s: Cannot create file\n", dest);
        fclose(src_file);
        return 1;
    }
    
    // Copy file contents
    char buffer[4096];
    size_t bytes_read;
    
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);
    }
    
    fclose(src_file);
    fclose(dest_file);
    
    printf("Copied %s to %s\n", source, dest);
    return 0;
}
