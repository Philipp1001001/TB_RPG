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

void showMap(Map* map, Player* player);
void showMapActions(Map* map, Player* player);
void createMap(Map* map, Player* player);
void setPlayerLocDefault(Map* map, Player* player);
void playerMove(Map* map, Player* player, char move);
int canMoveTo(Map* map, int move);
void canInteract(Map* map, Player* player);
void interact(Map* map, Player* player, int action);
int canTravel(Map* map, Player* player);
void afterTravel(Map* map, Player* player);