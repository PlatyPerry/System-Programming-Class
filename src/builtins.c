#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int shell_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "shell: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("shell");
        }
    }
    return 1;
}

int shell_help(char **args) {
    printf("Simple Shell - Built-in Commands:\n");
    printf("  cd [dir]        Change directory\n");
    printf("  count [dir]     Count files in directory\n");
    printf("  list [dir]      List directory contents\n");
    printf("  clear           Clear screen\n");
    printf("  help            Show this help message\n");
    printf("  exit            Exit the shell\n");
    printf("  [command]       Execute system commands\n");
    return 1;
}

int shell_exit(char **args) {
    return 0;
}

int shell_count(char **args) {
    const char *path = args[1] ? args[1] : ".";
    int count = count_files_in_dir(path);
    
    if (count >= 0) {
        printf("Files in %s: %d\n", path, count);
    } else {
        printf("Error reading directory: %s\n", path);
    }
    return 1;
}

int shell_list(char **args) {
    const char *path = args[1] ? args[1] : ".";
    list_directory(path);
    return 1;
}

int shell_clear(char **args) {
    printf("\033[H\033[J");
    return 1;
}
