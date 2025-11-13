#ifndef SHELL_UTILS_H
#define SHELL_UTILS_H

void print_prompt(void);
char *read_input(void);
char **parse_input(char *input);
void free_tokens(char **tokens);
int is_whitespace(char c);
char *trim_whitespace(char *str);
int count_files_in_dir(const char *path);
void list_directory(const char *path);

#endif
