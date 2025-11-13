#include "shell.h"
#include <stdio.h>

int main(int argc, char **argv) {
    printf("Welcome to Custom Shell!\n");
    printf("Type 'help' for available commands.\n");
    
    shell_loop();

    return EXIT_SUCCESS;
}
