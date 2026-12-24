#include "shell.h"

/**
 * handle_builtin - runs the exit built-in if the command is exit
 * @words: the command and its arguments, NULL terminated
 * @line: the line read by getline, freed before exiting
 * @status: the exit status of the last command
 *
 * Return: 0 if the command is not a built-in
 */
int handle_builtin(char **words, char *line, int status)
{
	if (strcmp(words[0], "exit") == 0)
	{
		free(words);
		free(line);
		exit(status);
	}
	return (0);
}
