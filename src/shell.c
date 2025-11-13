#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void shell_loop(void) {
    char *input;
    char **args;
    int status;

    do {
        print_prompt();
        input = read_input();
        args = parse_input(input);
        status = execute_command(args);

        free(input);
        free_tokens(args);
    } while (status);
}
