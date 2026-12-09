#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "color.h"

/* Convert integer to character */
static char CodeToChar(int Code)
{
	switch(Code)
         {
		 case 0:
			return ' '; /* empty */

		 case 1:
			return 'O'; /* Wall */

		 case 2:
			return '~'; /* Water */

		 case 3:
			return 'X'; /* Trapdoor */

		 case 4:
			return '@'; /* Trap */

		 case 5:
			return 'P'; /* Player */

		 case 6:
		        return 'G'; /* Goal */

		 default:
			return '?'; /* unknown */
	 }
}

int ReadMap(const char *fileName, Map *map)
{
	FILE *fp;
	int i, j;
	char symbol;

	fp = fopen(fileName, "r");
	if(fp == NULL)
	{
		perror("Can't open file");
		return -1;
	}

	else if(fscanf(fp, "%d %d", &map->rows, &map->cols) != 2)
	{
		fprintf(stderr, "Invalid map header\n");
		fclose(fp);
		return -1;
	}

	else
	{
		map->spots = (char **) malloc((map->rows + 2) * sizeof(char * ));
		if(map->spots == NULL)
		{
			fclose(fp);
			return -1;
		}

		for(i = 0; i < map->rows + 2; i++)
		{
			map->spots[i] = (char *) malloc((map->cols + 2) * sizeof(char));
			if(map->spots[i] == NULL)
			{
				int x;
				for(x = 0; x < i; x++)
				free(map->spots[x]);
				free(map->spots);
				fclose(fp);
				return -1;
			}
		}
	}

	/* Fill the map */
	for(i = 0; i < map->rows + 2; i++)
	{
		for(j = 0; j < map->cols + 2; j++)
		{
			if(i == 0 || i == map->rows + 1 || j == 0 || j == map->cols + 1)
			{
				map->spots[i][j] = '*'; 
			}
			else
			{
				map->spots[i][j] = ' ';
			}
		}
	}

	/* Fill the playable area */
	for(i = 1; i <= map->rows; i++)
	{
		for(j = 1; j <= map->cols; j++)
		{
			int code;

			if(fscanf(fp, "%d", &code) != 1)
			{
				fprintf(stderr, "Not enough entries in map file \n");
				FreeMap(map);
				fclose(fp);
				return -1;
		 	}
		        
			symbol = CodeToChar(code);
			map->spots[i][j] = symbol;

			if(symbol == 'P')
			{
				map->playerRow = i;
				map->playerCol = j;
			}
		}
	}

	map->floodActive = 0;

	fclose(fp);
	return 0;
}

/* Print the map */
void PrintMap(const Map *map)
{
	int i, j;
	char ch;

	for(i = 0; i < map->rows + 2; i++)
	{
		for(j = 0; j < map->cols + 2; j++)
		{
			ch = (map->spots[i][j]);

			if(ch == '@')
				setBackground("red");

			else if(ch == 'G')
				setBackground("green");

			else if(ch == '~')
				setBackground("blue");

			else
				setBackground("reset");

			printf("%c", ch);

			setBackground("reset");
		
		}

		printf("\n");
	}

}

/* Free memory */
void FreeMap(Map *map)
{
	int i;
	if(map->spots == NULL)
		return;
	for(i = 0; i < map->rows + 2; i++)
	{
		free(map->spots[i]);
	}
	free(map->spots);
	map->spots = NULL;
}

