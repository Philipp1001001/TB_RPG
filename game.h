#pragma once
#include "player.h"
#include "world.h"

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
	int location;

}Enemy;

void timeGoesOn(TheWorld* world, int min);
void enemy_setDefault(Enemy* enemy);
void showCurHealth(Player* player, Enemy* enemy);
void fight(Player* player, Enemy* enemy, TheWorld* world);
void levelUp(Player* player);