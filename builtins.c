#include "shell.h"

/**
 * print_env - prints the current environment
 *
 * Return: nothing
 */
void print_env(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		printf("%s\n", environ[i]);
		i = i + 1;
	}
	fflush(stdout);
}

/**
 * handle_builtin - runs a built-in command (exit or env)
 * @words: the command and its arguments, NULL terminated
 * @line: the line read by getline, freed before exiting
 * @status: pointer to the exit status of the last command
 *
 * Return: 1 if the command was a built-in, 0 otherwise
 */
int handle_builtin(char **words, char *line, int *status)
{
	if (strcmp(words[0], "exit") == 0)
	{
		free(words);
		free(line);
		exit(*status);
	}
	if (strcmp(words[0], "env") == 0)
	{
		print_env();
		*status = 0;
		return (1);
	}
	return (0);
}
