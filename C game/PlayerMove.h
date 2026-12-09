#ifndef PLAYERMOVE_H
#define PLAYERMOVE_H

#include "map.h"

void disableBuffer();
void enableBuffer();
void MovePlayer(Map *map, char dir, int * gameStatus);

#endif
