#include <stdlib.h>
#include "FloodFill.h"

void TouchTrap(Map *map) /* Check player has touched the trap */
{
	int i = map->playerRow;
	int j = map->playerCol;

	if(map->spots[i][j] == '@') /* When player touch, convert trap to water */
	{
		map->spots[i][j] = '~';
		map->floodActive = 1;
	}

	map->spots[i][j] = 'P';
}

void FloodFill(Map *map)
{
	int x, y;
	char **NewMap;

        /* Create temporary map*/
	NewMap = (char **) malloc((map->rows + 2) * sizeof(char *));
	for(x = 0; x < map->rows + 2; x++)
		NewMap[x] = (char *) malloc((map->cols + 2) * sizeof(char));

	for(x = 0; x < map->rows + 2; x++)
		for(y = 0; y < map->cols + 2; y++)
			NewMap[x][y] = map->spots[x][y];

        /* Spread water to empty spaces and trapdoors */
        for(x = 1; x <= map->rows; x++)
	{
	    for(y = 1; y <= map->cols; y++)
	    {
	        if(map->spots[x][y] == '~')
		{
		    if(map->spots[x-1][y] != 'O' && map->spots[x-1][y] != '*' && map->spots[x-1][y] != '~')
		    {
		       NewMap[x-1][y] = '~';
		    }

	            if(map->spots[x+1][y] != 'O' && map->spots[x+1][y] != '*' && map->spots[x+1][y] != '~')
		    {
		       NewMap[x+1][y] = '~';
		    }

	            if(map->spots[x][y-1] != 'O' && map->spots[x][y-1] != '*' && map->spots[x][y-1] != '~')
		    {
		       NewMap[x][y-1] = '~';
		    }

	            if(map->spots[x][y+1] != 'O' && map->spots[x][y+1] != '*' && map->spots[x][y+1] != '~')
		    {
		       NewMap[x][y+1] = '~';
		    }
		}
	    }
	}
	
	for( x = 0; x < map->rows + 2; x++)
	     for(y = 0; y < map->cols + 2; y++)
		     map->spots[x][y] = NewMap[x][y];


	for(x = 0; x < map->rows + 2; x++)
		free(NewMap[x]);
	free(NewMap);

}
