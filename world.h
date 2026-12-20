#pragma once
#include "game.h"
#include "playerInfo.h"

#define width 25
#define length 10


typedef struct map {
	char field[length][width];
	int playerX;
	int playerY;
} Map;

void showMap(Map* map, Player* player, int location, int time);
void showMapActions(Map* map);
void createMap(Map* map, int location);
void setPlayerLocDefault(Map* map, int location);
void playerMove(Map* map, Player* player, int location, int time, char move);
int canMoveTo(Map* map, int move);
void canInteract(Map* map, Player* player, int location, int time);
void interact(Map* map, int location, int action);