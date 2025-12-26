/*
** EPITECH PROJECT, 2018
** pathfinder.c
** File description:
** pathfinder of the dante star
*/

#include "my.h"

char *generate_maze(char *path)
{
	char *buff;
	int fd = open(path, O_RDONLY);
	struct stat filestat;

	stat(path, &filestat);
	if (filestat.st_size == 0 || fd == -1)
		return (NULL);
	buff = malloc(sizeof(char) * (filestat.st_size + 1));
	read(fd, buff, filestat.st_size);
	buff[filestat.st_size] = 0;
	close(fd);
	return (buff);
}

void write_path(char *maze, int **tab, int max_x, int max_y)
{
	int x = max_x - 1, y = max_y;
	int nb = tab[y - 1][x], s = y * (x + 2) - 2;

	maze[s] = 'o';
	while (nb > 1) {
		if (s - max_x + 1 > 0 && tab[y - 2][x] ==  nb - 1) {
			nb--;
			y--;
			s -= max_x + 1;
			maze[s] = 'o';
		} if (s > 0 && maze[s - 1] && maze[s - 1] != '\n'
		      && tab[y - 1][x - 1] ==  nb - 1) {
			nb--;
			s--;
			x--;
			maze[s] = 'o';
		} if (maze[s + 1] != '\n' && tab[y - 1][x + 1] ==  nb - 1) {
			nb--;
			s++;
			x++;
			maze[s] = 'o';
		} if (s + max_x + 1 <  max_y * (max_x + 1) - 2
		      && tab[y][x] ==  nb - 1) {
			nb--;
			y++;
			s += max_x + 1;
			maze[s] = 'o';
		}
	}
}

int main(int ac, char **av)
{
	char *maze;
	int **tab;
	list_t *list;

	if (ac != 2 || (maze = generate_maze(av[1])) == NULL ||
	(list = create_list(maze)) == NULL)
		return (84);
	tab = data_maze(maze, list->max_x, list->max_y);
	insert_end_elem(list, 1);
	insert_end_pos(list->last, 0, 0);
	pathfind(tab, list, 1 + 1);
	write_path(maze, tab, list->max_x, list->max_y);
	write(1, maze, (list->max_x + 1)* list->max_y);
	free_all(maze, tab, list);
	return (0);
}

void pathfind(int **tab, list_t *list, int pos)
{
	int i = 0, j = 0, k = 0;
	pos_t *temp = list->last->first;

	insert_end_elem(list, pos);
	i = temp->y;
	j = temp->x;
	for (; temp; temp = temp->next) {
		i = temp->y;
		j = temp->x;
		if (j < list->max_x && tab[i][j + 1] == 0) {
			insert_end_pos(list->last, j + 1, i);
			tab[i][j + 1] = pos;
		} if (j > 0 && tab[i][j - 1] == 0) {
			insert_end_pos(list->last, j - 1, i);
			tab[i][j - 1] = pos;
		} if (i < list->max_y - 1 && tab[i + 1][j] == 0) {
			insert_end_pos(list->last, j, i + 1);
			tab[i + 1][j] = pos;
		} if (i > 0 && tab[i - 1][j] == 0) {
			insert_end_pos(list->last, j, i - 1);
			tab[i - 1][j] = pos;
		}
	}
	if (tab[list->max_y - 2][list->max_x - 1] == pos)
		tab[list->max_y - 1][list->max_x - 1] = pos + 1;
	else if (tab[list->max_y - 1][list->max_x - 2] == pos)
		tab[list->max_y - 1][list->max_x - 1] = pos + 1;
	else
		pathfind(tab, list, pos + 1);
}
