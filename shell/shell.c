/* BerlyxShell - OpenBerlyx Shell
 * Full-featured shell with command parsing and execution
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Shell configuration
#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 64
#define MAX_COMMANDS 16

// Command structure
typedef struct {
    char* args[MAX_ARGS];
    int argc;
    char* input_file;
    char* output_file;
    int append_output;
    int background;
} command_t;

// Global shell state
static char current_directory[256] = "/";
static char home_directory[256] = "/home";
static int shell_pid;
static int last_exit_status = 0;

// Forward declarations
void shell_initialize(void);
void shell_prompt(void);
char* shell_readline(void);
command_t* shell_parse(char* line);
int shell_execute(command_t* cmd);
void shell_cleanup(void);
int shell_builtin(command_t* cmd);
void shell_cd(char* path);
void shell_pwd(void);
void shell_exit(void);
void shell_help(void);

// Shell initialization
void shell_initialize(void) {
    shell_pid = getpid();
    strcpy(current_directory, "/");
    strcpy(home_directory, "/home");
    
    printf("BerlyxShell v1.0.0 - OpenBerlyx Shell\n");
    printf("Type 'help' for available commands.\n");
}

// Display shell prompt
void shell_prompt(void) {
    printf("berlyx@openberlyx:%s$ ", current_directory);
    fflush(stdout);
}

// Read input line
char* shell_readline(void) {
    static char line[MAX_LINE_LENGTH];
    
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return NULL;
    }
    
    // Remove trailing newline
    size_t len = strlen(line);
    if (len > 0 && line[len-1] == '\n') {
        line[len-1] = '\0';
    }
    
    return line;
}

// Parse command line
command_t* shell_parse(char* line) {
    static command_t cmd;
    char* token;
    char* saveptr;
    int argc = 0;
    
    // Initialize command structure
    memset(&cmd, 0, sizeof(cmd));
    
    // Skip leading whitespace
    while (*line == ' ' || *line == '\t') {
        line++;
    }
    
    // Check for empty line
    if (*line == '\0') {
        return NULL;
    }
    
    // Parse arguments
    token = strtok_r(line, " \t", &saveptr);
    while (token != NULL && argc < MAX_ARGS - 1) {
        cmd.args[argc] = token;
        argc++;
        token = strtok_r(NULL, " \t", &saveptr);
    }
    
    cmd.args[argc] = NULL;
    cmd.argc = argc;
    
    // Check for redirection and background
    for (int i = 0; i < argc; i++) {
        if (strcmp(cmd.args[i], "<") == 0 && i + 1 < argc) {
            cmd.input_file = cmd.args[i + 1];
            // Remove redirection from args
            for (int j = i; j < argc - 2; j++) {
                cmd.args[j] = cmd.args[j + 2];
            }
            cmd.argc -= 2;
            break;
        } else if (strcmp(cmd.args[i], ">") == 0 && i + 1 < argc) {
            cmd.output_file = cmd.args[i + 1];
            cmd.append_output = 0;
            // Remove redirection from args
            for (int j = i; j < argc - 2; j++) {
                cmd.args[j] = cmd.args[j + 2];
            }
            cmd.argc -= 2;
            break;
        } else if (strcmp(cmd.args[i], ">>") == 0 && i + 1 < argc) {
            cmd.output_file = cmd.args[i + 1];
            cmd.append_output = 1;
            // Remove redirection from args
            for (int j = i; j < argc - 2; j++) {
                cmd.args[j] = cmd.args[j + 2];
            }
            cmd.argc -= 2;
            break;
        } else if (strcmp(cmd.args[i], "&") == 0) {
            cmd.background = 1;
            // Remove & from args
            for (int j = i; j < argc - 1; j++) {
                cmd.args[j] = cmd.args[j + 1];
            }
            cmd.argc--;
            break;
        }
    }
    
    return &cmd;
}

// Execute command
int shell_execute(command_t* cmd) {
    if (cmd == NULL || cmd->argc == 0) {
        return 0;
    }
    
    // Check for built-in commands
    if (shell_builtin(cmd)) {
        return last_exit_status;
    }
    
    // Execute external command
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child process
        if (cmd->input_file) {
            // Redirect input
            FILE* input = fopen(cmd->input_file, "r");
            if (input) {
                dup2(fileno(input), STDIN_FILENO);
                fclose(input);
            }
        }
        
        if (cmd->output_file) {
            // Redirect output
            FILE* output = fopen(cmd->output_file, cmd->append_output ? "a" : "w");
            if (output) {
                dup2(fileno(output), STDOUT_FILENO);
                fclose(output);
            }
        }
        
        // Execute command
        execvp(cmd->args[0], cmd->args);
        printf("berlyxshell: %s: command not found\n", cmd->args[0]);
        exit(1);
    } else if (pid > 0) {
        // Parent process
        if (!cmd->background) {
            int status;
            waitpid(pid, &status, 0);
            last_exit_status = WEXITSTATUS(status);
        } else {
            printf("[%d] %s\n", pid, cmd->args[0]);
        }
    } else {
        printf("berlyxshell: fork failed\n");
        return 1;
    }
    
    return last_exit_status;
}

// Built-in commands
int shell_builtin(command_t* cmd) {
    if (strcmp(cmd->args[0], "cd") == 0) {
        if (cmd->argc > 1) {
            shell_cd(cmd->args[1]);
        } else {
            shell_cd(home_directory);
        }
        return 1;
    } else if (strcmp(cmd->args[0], "pwd") == 0) {
        shell_pwd();
        return 1;
    } else if (strcmp(cmd->args[0], "exit") == 0) {
        shell_exit();
        return 1;
    } else if (strcmp(cmd->args[0], "help") == 0) {
        shell_help();
        return 1;
    }
    
    return 0;
}

// Change directory
void shell_cd(char* path) {
    if (chdir(path) == 0) {
        getcwd(current_directory, sizeof(current_directory));
    } else {
        printf("berlyxshell: cd: %s: No such file or directory\n", path);
    }
}

// Print working directory
void shell_pwd(void) {
    printf("%s\n", current_directory);
}

// Exit shell
void shell_exit(void) {
    printf("Goodbye!\n");
    exit(0);
}

// Show help
void shell_help(void) {
    printf("BerlyxShell - OpenBerlyx Shell\n");
    printf("Built-in commands:\n");
    printf("  cd [DIR]     Change directory\n");
    printf("  pwd          Print working directory\n");
    printf("  exit         Exit shell\n");
    printf("  help         Show this help\n");
    printf("\nExternal commands:\n");
    printf("  ls, cat, echo, cp, mv, rm, mkdir, rmdir\n");
    printf("  grep, wc, head, tail, sort, uniq\n");
    printf("\nRedirection:\n");
    printf("  < file       Redirect input from file\n");
    printf("  > file       Redirect output to file\n");
    printf("  >> file      Append output to file\n");
    printf("  &            Run command in background\n");
}

// Shell cleanup
void shell_cleanup(void) {
    // Cleanup resources
}

// Main shell loop
int main(int argc, char* argv[]) {
    shell_initialize();
    
    char* line;
    command_t* cmd;
    
    while (1) {
        shell_prompt();
        line = shell_readline();
        
        if (line == NULL) {
            printf("\n");
            break;
        }
        
        cmd = shell_parse(line);
        if (cmd != NULL) {
            shell_execute(cmd);
        }
    }
    
    shell_cleanup();
    return 0;
}
