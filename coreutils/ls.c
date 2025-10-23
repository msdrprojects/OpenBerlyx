/* BerlyxCoreUtils - ls command
 * List directory contents for OpenBerlyx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

// Directory entry structure
struct dirent {
    ino_t d_ino;
    char d_name[256];
};

// Directory operations
DIR* opendir(const char* name) {
    // Simplified implementation - would use system calls
    return NULL;
}

struct dirent* readdir(DIR* dirp) {
    // Simplified implementation
    return NULL;
}

int closedir(DIR* dirp) {
    // Simplified implementation
    return 0;
}

// File status
int stat(const char* pathname, struct stat* statbuf) {
    // Simplified implementation
    return -1;
}

// File type checking
int S_ISDIR(mode_t mode) {
    return (mode & S_IFMT) == S_IFDIR;
}

int S_ISREG(mode_t mode) {
    return (mode & S_IFMT) == S_IFREG;
}

int S_ISLNK(mode_t mode) {
    return (mode & S_IFMT) == S_IFLNK;
}

// Main ls function
int main(int argc, char* argv[]) {
    int long_format = 0;
    int show_all = 0;
    int recursive = 0;
    char* target_dir = ".";
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (int j = 1; argv[i][j]; j++) {
                switch (argv[i][j]) {
                    case 'l':
                        long_format = 1;
                        break;
                    case 'a':
                        show_all = 1;
                        break;
                    case 'R':
                        recursive = 1;
                        break;
                    case 'h':
                        printf("Usage: ls [OPTIONS] [DIRECTORY]\n");
                        printf("Options:\n");
                        printf("  -l    Long format\n");
                        printf("  -a    Show all files (including hidden)\n");
                        printf("  -R    Recursive\n");
                        printf("  -h    Show this help\n");
                        return 0;
                    default:
                        printf("ls: unknown option '%c'\n", argv[i][j]);
                        return 1;
                }
            }
        } else {
            target_dir = argv[i];
        }
    }
    
    // Open directory
    DIR* dir = opendir(target_dir);
    if (!dir) {
        printf("ls: cannot access '%s': No such file or directory\n", target_dir);
        return 1;
    }
    
    // List directory contents
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip hidden files unless -a is specified
        if (!show_all && entry->d_name[0] == '.') {
            continue;
        }
        
        if (long_format) {
            struct stat st;
            if (stat(entry->d_name, &st) == 0) {
                // Print file permissions, size, etc.
                printf("%s %ld %s\n", 
                       S_ISDIR(st.st_mode) ? "d" : "-",
                       st.st_size,
                       entry->d_name);
            } else {
                printf("? ? %s\n", entry->d_name);
            }
        } else {
            printf("%s\n", entry->d_name);
        }
    }
    
    closedir(dir);
    return 0;
}
