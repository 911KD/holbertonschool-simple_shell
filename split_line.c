#include "shell.h"

/**
 * count_words - counts the words in a line
 * @line: the line
 *
 * Description: words are separated by spaces, tabs or new lines
 * Return: how many words the line has
 */
int count_words(char *line)
{
	int words = 0;
	int in_word = 0;
	int i = 0;

	while (line[i] != '\0')
	{
		if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n')
		{
			in_word = 0;
		}
		else if (in_word == 0)
		{
			in_word = 1;
			words = words + 1;
		}
		i = i + 1;
	}

	return (words);
}

/**
 * split_line - splits a line into words
 * @line: the line (it is changed by strtok)
 *
 * Description: the words point inside line, so only the array
 * has to be freed
 * Return: a NULL terminated array of words, or NULL if the line is
 * empty or if malloc fails
 */
char **split_line(char *line)
{
	char **words;
	char *word;
	int total;
	int i = 0;

	total = count_words(line);
	if (total == 0)
		return (NULL);

	words = malloc(sizeof(char *) * (total + 1));
	if (words == NULL)
		return (NULL);

	word = strtok(line, " \t\n");
	while (word != NULL)
	{
		words[i] = word;
		i = i + 1;
		word = strtok(NULL, " \t\n");
	}
	words[i] = NULL;

	return (words);
}
