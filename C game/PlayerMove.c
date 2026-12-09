#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "PlayerMove.h"

/* Move player */
void MovePlayer(Map *map, char dir, int * gameStatus)
{
	int newRow;
	int newCol;
	char dest;

/* Initialize to current player position */
	newRow = map->playerRow;
	newCol = map->playerCol;

	switch(dir)
	{
		case 'w': newRow--; 
		break;

		case 's': newRow++;
		break;

		case 'a': newCol--;
		break;

	        case 'd': newCol++;
		break;

		default:
			  printf("Invalid key");
			  return;
	}

	if(newRow < 0 || newRow >= map->rows ||newCol < 0 || newCol >= map->cols) /* Check the bounds */
		return;

	dest = map->spots[newRow][newCol];

	if(dest == ' ' || dest == 'G' || dest == '@' || dest == '~') /* Allow places to move */
	{
		map->spots[map->playerRow][map->playerCol] = ' ';
		map->playerRow = newRow;
		map->playerCol = newCol;

		if(dest == 'G')
		{
			map->spots[newRow][newCol] = 'P';
			*gameStatus = 1;
		}
		else if(dest == '~')
		{
			map->spots[newRow][newCol] = 'P';
			*gameStatus = 2;
		}
		else if(dest == '@')
		{
			map->spots[newRow][newCol] = '@';
		}
		else
		{
			map->spots[newRow][newCol] = 'P';
		}
	}
}


