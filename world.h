#pragma once

#define width 25
#define length 10


typedef struct map {
	char field[length][width];
	int playerX;
	int playerY;
} Map;

void showMap(Map* map);
void showMapActions(Map* map);
void createMap(Map* map, int location);
void setPlayerLocDefault(Map* map, int location);
void playerMove(Map* map, int location, char move);
int canMoveTo(Map* map, int move);
void canInteract(Map* map, int location);
void interact(Map* map, int location, int action);