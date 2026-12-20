#pragma once

#define width 25
#define length 10


typedef struct map {
	char field[length][width];
	int playerX;
	int playerY;
} Map;

void showMap(Map* map);
void createMap(Map* map, int location);
void setPlayerLocDefault(Map* map, int location);
void playerMove(Map* map, int location, char move);
void playerInteract(Map* map, int location);
int canMoveTo(Map* map, int move);