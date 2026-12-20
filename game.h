#pragma once
#include "playerInfo.h"

typedef struct LocationInfo
{
	char name[32];
	char shrt;
	int nearbyLocations[10];
	int canRest;
} Location;

int travel(int locCur, char locDest);

void timeGoesOn(Player* player, int min);

typedef struct EnemyInfo
{
	int id;
	char name[32];
	int health;
	int strength;
	int defense;
	int mind;
	int will;
	int speed;
	int money;
	int expDrop;
	int level;
	int atkType;
	int isDead;
	int location;

}Enemy;

void enemy_setDefault(Enemy* enemy);
void showLocTime(Player* player);
void showPlayerInfo(Player* player);
void showPlayerStats(Player* player);
void showPlayerEquiptment(Player* player);
void showCurHealth(Player* player, Enemy* enemy);
void fight(Player* player, Enemy enemy);
void levelUp(Player* player);