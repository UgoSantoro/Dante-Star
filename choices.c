/*
** EPITECH PROJECT, 2018
** choices.c
** File description:
** choices of the path finder
*/

#include "my.h"

int **data_maze(char *map, int x, int y)
{
	int **tab = malloc(sizeof(int *) * (y + 1)), i = 0, j = 0;

	tab[0] = malloc(sizeof(int) * (x + 1));
	for (int a = 0; map[a]; a++, j++) {
		if (map[a] == '\n') {
			tab[i][j] = -3;
			i++;
			j = -1;
			tab[i] = malloc(sizeof(int) * (x + 1));
		} else
			if (map[a] == '*')
				tab[i][j] = 0;
			else if (map[a] == 'X')
				tab[i][j] = -1;
			else
				return (NULL);
	}
	data_fill(tab, i, j);
	return (tab);
}

void data_fill(int **tab, int i, int j)
{
	tab[i][j] = -3;
	if (tab[i][j - 1] != -1)
		tab[i][j - 1] = -2;
	if (tab[0][0] != -1)
		tab[0][0] = 1;
	tab[i + 1] = NULL;
}

int tablen(char **tab)
{
	int i = 0;

	while (tab[i])
		i++;
	return (i);
}

int get_maze_size(char *maze, int x)
{
	int y = 0;
 
	for (y = 1; maze[y * x - 1] != '\0'; y++)
		if (maze[y * x - 1] != '\n' || !maze[y * x - 1]) {
			return (0);
		}
	return (y);
}
