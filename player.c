#include "player.h"
#include <memory.h>

#define MAX_NAME_LENGTH 32

static char name[MAX_NAME_LENGTH] = "Spieler";
static char weaponPhyName[MAX_NAME_LENGTH] = "Faust";
static char weaponMagName[MAX_NAME_LENGTH] = "Nichts";
static char armorPhyName[MAX_NAME_LENGTH] = "Stoffkleidung";
static char armorMagName[MAX_NAME_LENGTH] = "Nichts";

void player_setDefault(Player* player) {
	memcpy(player->name, name, MAX_NAME_LENGTH);
	player->healthCur = 10;
	player->healthMax = 10;
	player->strength = 1;
	player->defense = 1;
	player->mind = 1;
	player->will = 1;
	player->speed = 1;
	player->weaponPhy.id = 0;
	memcpy(player->weaponPhy.name, weaponPhyName, MAX_NAME_LENGTH);
	player->weaponPhy.strength = 0;
	player->weaponMag.id = 0;
	memcpy(player->weaponMag.name, weaponMagName, MAX_NAME_LENGTH);
	player->weaponMag.mind = 0;
	player->armorPhy.id = 0;
	memcpy(player->armorPhy.name, armorPhyName, MAX_NAME_LENGTH);
	player->armorPhy.defense = 0;
	player->armorMag.id = 0;
	memcpy(player->armorMag.name, armorMagName, MAX_NAME_LENGTH);
	player->armorMag.will = 0;
	player->money = 0;
	player->level = 1;
	player->expCur = 0;
	player->expNes = 10;
}

void showPlayerInfo(Player* player) {
	printf("----------------------------------------------------------------------------------------------------\n");
	printf("Name: %s, Level: %02d (%d/%d), TP: %d/%d, GM: %d\n",
		player->name, player->level, player->expCur, player->expNes, player->healthCur, player->healthMax, player->money);
}

void showPlayerStats(Player* player) {
	printf("----------------------------------------------------------------------------------------------------\n");
	printf("Staerke: %d\nVerteidigung: %d\nGeistesstaerke: %d\nWillenskraft: %d\nGeschwindigkeit: %d\n",
		player->strength, player->defense, player->mind, player->will, player->speed);
}

void showPlayerEquiptment(Player* player) {
	printf("----------------------------------------------------------------------------------------------------\n");
	printf("Physische Waffe: %s\nMagische Waffe: %s\nPhysische Rüstung: %s\Magische Rüstung: %s\n",
		player->weaponPhy.name, player->weaponMag.name, player->armorPhy.name, player->armorMag.name);
}