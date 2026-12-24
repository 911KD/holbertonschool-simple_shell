#include "shell.h"

/**
 * main - a simple UNIX command line interpreter
 * @argc: how many arguments the shell got (not used)
 * @argv: the arguments, argv[0] is the name of the shell
 *
 * Return: the exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t line_size = 0;
	ssize_t letters_read;
	char **words;
	int line_number = 0;
	int last_status = 0;
	int interactive;

	(void)argc;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
			printf("($) ");
		fflush(stdout);

		letters_read = getline(&line, &line_size, stdin);
		if (letters_read == -1)
		{
			if (interactive)
				printf("\n");
			break;
		}
		line_number = line_number + 1;

		words = split_line(line);
		if (words == NULL)
			continue;

		if (handle_builtin(words, line, &last_status) == 0)
			last_status = run_command(words, argv[0], line_number);
		free(words);
	}

	free(line);

	return (last_status);
}
