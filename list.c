/*
** EPITECH PROJECT, 2018
** LIST
** File description:
** create list
*/

#include "my.h"

list_t *create_list(char *maze)
{
	list_t *new = malloc(sizeof(list_t));

	new->first = NULL;
	new->last = NULL;
	new->max_x = get_word_size(maze, '\n', 0);
	new->max_x++;
	new->max_y = get_maze_size(maze, new->max_x);
	new->max_x--;	
	if (new->max_y <= 0 || new->max_x <= 0)
		return (NULL);
	return (new);
}

void	insert_end_elem(list_t *list, int data)
{
	elem_t *new = malloc(sizeof(elem_t));

	new->data = data;
	new->next = NULL;
	new->first = NULL;
	if (list->last == NULL) {
		new->prev = NULL;
		list->first = new;
		list->last = new;
	} else {
		list->last->next = new;
		new->prev = list->last;
		list->last = new;
	}
}

void	insert_end_pos(elem_t *list, int x, int y)
{
	pos_t *temp = list->first;
	pos_t *new = malloc(sizeof(pos_t));

	new->x = x;
	new->y = y;
	if (list->first)
		while (temp->next)
			temp = temp->next;
	new->next = NULL;
	if (list->first == NULL)
		list->first = new;
	else
		temp->next = new;
}
