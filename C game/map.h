#ifndef MAP_H
#define MAP_H

/* Structure */
typedef struct {
	int rows;
	int cols;
	char **spots;
	int playerRow;
	int playerCol;
	int trapTriggered;
	int floodActive;
} Map;

/* Read map from file */
int ReadMap(const char *filename, Map *map);

/* Print the map */
void PrintMap(const Map *map);

/* Free memory */
void FreeMap(Map *map);

#endif 
