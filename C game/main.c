#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "PlayerMove.h"
#include "FloodFill.h"
#include "linkedlist.h"
#include "color.h"
#include "terminal.h"

int main(int argc, char * argv[])
{
	Map map;
	char input;
	linkedlist * undoStack;
	int gameStatus;
	Map * prevMap;

	if(argc != 2)
	{
		printf("Usage: %s <map_file>\n", argv[0]);
		return 1;
	}

	if(ReadMap(argv[1], &map) != 0) /*Load the map*/
	{
		printf("Failed to load map file '%s'\n", argv[1]);
		return 1;
	}

	gameStatus = 0;

	undoStack = createLL();

	disableBuffer();

	while(gameStatus == 0)
	{
		system("clear");
		PrintMap(&map);

                /*Display outputs to user*/
		printf("Press 'w' to move UP\n");
		printf("Press 's' to move DOWN\n");
		printf("Press 'a' to move LEFT\n");
		printf("Press 'd' to move RIGHT\n");
		printf("Press 'u' to UNDO");
		input = getchar();

		if(input == 'u' || input == 'U')
		{
			prevMap = (Map *)removeFirst(undoStack);
			if(prevMap != NULL)
			{
				FreeMap(&map);
				map = *prevMap;
				free(prevMap);
			}
			else
			{
				printf("Nothing to undo!");
			}
		}
		else
		{

			MovePlayer(&map, input, &gameStatus);

			if(gameStatus == 0)
			{
				prevMap = copyMap(&map);
				insertFirst(undoStack, prevMap);

				TouchTrap(&map);

				if(map.floodActive)
			        {
					FloodFill(&map);
			        }
			}
		}
	}
	               	  	
	enableBuffer();

	system("clear");
	PrintMap(&map);

	if(gameStatus == 1)
	{
		printf("You win!\n");
	}

	else if(gameStatus == 2)
	{
		printf("You loss!\n");
	}

	while(!isEmpty(undoStack))
	{
		prevMap = (Map *)removeFirst(undoStack);
		freeMapCopy(prevMap);
	}

	freeList(undoStack);

	FreeMap(&map); /*Free current map*/

	return 0;
}
