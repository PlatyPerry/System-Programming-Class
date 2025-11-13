#ifndef SHELL_H
#define SHELL_H

#include "../lib/shell_utils.h"

#define MAX_INPUT_SIZE 1024
#define MAX_TOKENS 64

int execute_command(char **args);
int launch_command(char **args);
void shell_loop(void);

// Built-in commands
int shell_cd(char **args);
int shell_help(char **args);
int shell_exit(char **args);
int shell_count(char **args);
int shell_list(char **args);
int shell_clear(char **args);

#endif
