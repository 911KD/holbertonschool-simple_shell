#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

extern char **environ;

/* main.c */
int main(int argc, char **argv);

/* split_line.c */
int count_words(char *line);
char **split_line(char *line);

/* execute.c */
void print_error(char *program_name, int line_number, char *command,
		char *message);
int start_process(char *path, char **words, char *program_name);
int run_command(char **words, char *program_name, int line_number);

/* path.c */
char *_getenv(const char *name);
char *find_path(char *command);

/* builtins.c */
void print_env(void);
int handle_builtin(char **words, char *line, int *status);

#endif
