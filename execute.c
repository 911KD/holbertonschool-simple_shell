#include "shell.h"

/**
 * print_error - prints an error message like sh does
 * @program_name: the name of the shell (argv[0])
 * @line_number: the number of the line that failed
 * @command: the command that failed
 * @message: the error message
 *
 * Return: nothing
 */
void print_error(char *program_name, int line_number, char *command,
		char *message)
{
	fprintf(stderr, "%s: %d: %s: %s\n", program_name, line_number,
		command, message);
}

/**
 * run_command - runs a command in a child process and waits for it
 * @words: the command and its arguments, NULL terminated
 * @program_name: the name of the shell (argv[0]), for errors
 * @line_number: the number of the line, for errors
 *
 * Return: the exit status of the command, 127 if it was not found,
 * 126 if it can not be run
 */
int run_command(char **words, char *program_name, int line_number)
{
	struct stat file_info;
	pid_t child;
	int status;

	if (stat(words[0], &file_info) == -1)
	{
		print_error(program_name, line_number, words[0], "not found");
		return (127);
	}
	if (access(words[0], X_OK) == -1 || S_ISDIR(file_info.st_mode))
	{
		print_error(program_name, line_number, words[0],
			"Permission denied");
		return (126);
	}

	child = fork();
	if (child == -1)
	{
		perror(program_name);
		return (1);
	}
	if (child == 0)
	{
		execve(words[0], words, environ);
		perror(program_name);
		exit(126);
	}

	waitpid(child, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (128 + WTERMSIG(status));
}
