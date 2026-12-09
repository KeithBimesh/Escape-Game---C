#include <stdlib.h>
#include "linkedlist.h"

linkedlist * createLL()
{
	linkedlist * list = (linkedlist *) malloc(sizeof(linkedlist));
	list->head = NULL;
	return list;
}

/* Insert at the beginning */
void insertFirst(linkedlist * list, void * newData)
{
	Node * newNode = (Node *)malloc(sizeof(Node));
	newNode->data = newData;
	newNode->next = list->head;
	list->head = newNode;
}

/* Remove from the beginning */
void * removeFirst(linkedlist * list)
{
	if(list->head == NULL)
	{
		return NULL;
	}
	else
	{
		Node * temp = list->head;
		void * data = temp->data;
		list->head = temp->next;
		free(temp);
		return data;
	}
}

int isEmpty(linkedlist * list)
{
	return list->head == NULL;
}

void freeList(linkedlist * list)
{
	Node * current = list->head;
	while(current != NULL)
	{
		Node * next = current->next;
		free(current);
		current = next;
	}
	free(list);
}

/* Create a deep copy of map */
Map * copyMap(Map * map)
{
	Map * newMap = (Map *)malloc(sizeof(Map)); /* Allocate memory, new map */
	newMap->rows = map->rows;
	newMap->cols = map->cols;
	newMap->playerRow = map->playerRow;
	newMap->playerCol = map->playerCol;
	newMap->trapTriggered = map->trapTriggered;
	newMap->floodActive = map->floodActive;

        /* Allocate memory, 2D array */
	newMap->spots = (char **)malloc((map->rows+2) * sizeof(char *));
	int i, j;
	for(i = 0; i < map->rows + 2; i++)
	{
		newMap->spots[i] = (char *)malloc((map->cols + 2) * sizeof(char));
		for(j = 0; j < map->cols + 2; j++)
		{
			newMap->spots[i][j] = map->spots[i][j];
		}
	}
	return newMap;
}

/* Free memory, copied map */
void freeMapCopy(Map * map)
{
	int i;
	for(i = 0; i < map->rows + 2; i++)
	{
		free(map->spots[i]);
	}
	free(map->spots);
	free(map);
}


