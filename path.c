#include "shell.h"

/**
 * _getenv - gets the value of an environment variable
 * @name: the name of the variable
 *
 * Return: a pointer to the value inside environ, or NULL
 */
char *_getenv(const char *name)
{
	int i = 0;
	size_t len = strlen(name);

	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i = i + 1;
	}
	return (NULL);
}

/**
 * find_path - looks for a command in the directories of PATH
 * @command: the command name (without any '/')
 *
 * Return: the full path (must be freed), or NULL if not found
 */
char *find_path(char *command)
{
	char *path, *copy, *dir, *full;
	struct stat file_info;

	path = _getenv("PATH");
	if (path == NULL || path[0] == '\0')
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir != NULL)
	{
		full = malloc(strlen(dir) + strlen(command) + 2);
		if (full == NULL)
			break;
		sprintf(full, "%s/%s", dir, command);
		if (stat(full, &file_info) == 0 && !S_ISDIR(file_info.st_mode)
			&& access(full, X_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}
