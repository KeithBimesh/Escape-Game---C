#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "map.h"

typedef struct n
{
	void * data;
	struct n * next;
} Node;

typedef struct
{
	Node * head;

} linkedlist;

linkedlist * createLL();

void insertFirst(linkedlist * list, void * newData);

void * removeFirst(linkedlist * list);

int isEmpty(linkedlist * list);

void freeList(linkedlist * list);

Map *copyMap(Map * map);

void freeMapCopy(Map * map);

#endif


