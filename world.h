#pragma once
#include "player.h"

#define width 25
#define length 10

typedef struct LocationInfo
{
	char name[32];
	char shrt;
	int nearbyLocations[10];
	int canRest;
} Location;

typedef struct map {
	char field[length][width];
	int playerX;
	int playerY;
} Map;

typedef struct world {
	int time;
	int curLocation;
	int endGame;
} TheWorld;

int travel(int locCur, char locDest);
void timeGoesOn(TheWorld* world, int min);
void showLocTime(TheWorld* world);
void showMap(Map* map, Player* player, TheWorld* world);
void showMapActions(Map* map, TheWorld* world);
void createMap(Map* map, TheWorld* world);
void createWorld(TheWorld* world);
void setPlayerLocDefault(Map* map, TheWorld* world);
void playerAction(Map* map, Player* player, TheWorld* world, char move);
int canMoveTo(Map* map, int move);
void canInteract(Map* map, Player* player, TheWorld* world);
void interact(Map* map, TheWorld* world, int action);
int canTravel(Map* map, TheWorld* world);
void afterTravel(Map* map, Player* player, TheWorld* world);
void showWhereToGo(int locCur);