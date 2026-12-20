#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#include "game.h"
#include "playerInfo.h"

#define MAX_NAME_LENGTH 32

static char enemyName[MAX_NAME_LENGTH] = "Dummy";

Location locations[10] = {
	//name, shrt, nearbyLocations, canRest
	{ "Leere", 'o',{ 0 }, 1 },
	{ "Dorf", 'd',{ 4, 7 }, 0 },
	{ "Höhle", 'h',{ 5, 6, 7 }, 0 },
	{ "Stadt", 's',{ 4, 8 }, 0 },
	{ "Straße", 'r',{ 1, 3, 7, 8 }, 0 },
	{ "Tiefe Höhle", 't',{ 2 }, 1 },
	{ "Tiefer Wald", 'a',{ 2, 7 }, 1 },
	{ "Wald", 'w',{ 1, 2, 4, 6, 8 }, 0 },
	{ "Wiese", 'i',{ 3, 4, 7 }, 0 }
};

int travel(int locCur, char locDest) {
	int i = 0;
	int destIndex = 0;
	while (locations[i].shrt != locDest) {
		i = i + 1;
		destIndex = i;
	}

	int j = 0;
	if (locCur != destIndex) {
		while (locations[locCur].nearbyLocations[j] != 0) {
			if (locations[locCur].nearbyLocations[j] == destIndex) {
				return destIndex;
			}
			j = j + 1;
		}
	}
	else {
		printf("Du bist bereits an diesem Ort.\n");
		return locCur;
	}


	if (locations[locCur].nearbyLocations[j] == 0) {
		printf("Du kannst von hier aus nicht dorthin reisen.\n");
		return locCur;
	}
}

void TimeGoesOn(Player* player, int min) {
	player->clock = player->clock + min;
	player->clock = player->clock % 1440;
}

void showLocTime(Player* player) {
	int hours = player->clock / 60;
	int minutes = player->clock % 60;
	printf("----------------------------------------------------------------------------------------------------\n");
	printf("Aktueller Ort: %s, Uhrzeit: %02d:%02d\n", locations[player->curLocation].name, hours, minutes);
}

void showPlayerInfo(Player* player) {
	printf("----------------------------------------------------------------------------------------------------\n");
	printf("Name: %s, Level: %02d (%d/%d), TP: %d/%d, Geld: %d\n",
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

void showCurHealth(Player* player, Enemy enemy) {
	printf("%s, TP: %d\n%s, TP: %d\n", player->name, player->healthCur, enemy.name, enemy.health);
}

void enemy_setDefault(Enemy* enemy) {
	memcpy(enemy->name, enemyName, MAX_NAME_LENGTH);
	enemy->health = 999;
}

void fight(Player* player, Enemy enemy) {
	
	int actFight = 0;
	int dmgPlayer = 0;
	int dmgEnemy = 0;

	FILE* pFile = fopen("enemyList.csv", "r");
	if (pFile == NULL) {
		printf("Fehler beim Laden der Gegner\n");
	}
	else {
		fscanf(pFile, "%*[^\n]\n");
		int i = 0;
		for (int j = 0; j <= i; j++)
		{
			fscanf(pFile, "%d,%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
				&enemy.id,
				enemy.name,
				&enemy.health,
				&enemy.strength,
				&enemy.defense,
				&enemy.mind,
				&enemy.will,
				&enemy.speed,
				&enemy.money,
				&enemy.expDrop,
				&enemy.level,
				&enemy.atkType,
				&enemy.isDead,
				&enemy.location);
		}
		
		fclose(pFile);
	}

	printf("%s erscheint!\n", enemy.name);
	showCurHealth(player, enemy);

	while (player->healthCur > 0 && enemy.health > 0) {
		if (player->speed >= enemy.speed) {
			printf("Du greifst zuerst an!\n");
			
			printf("[1] Physischer Angriff\n[2] Magischer Angriff\n[3] Flucht!\n");
			
			while (actFight < 1 || actFight > 3) {
				scanf_s("%d", &actFight);
			}
			

			if (actFight == 1) {
				dmgPlayer = (player->strength + player->weaponPhy.strength) - enemy.defense;
				if (dmgPlayer < 0) { dmgPlayer = 0; }
				printf("%s verursacht %d physischen Schaden!\n", player->name, dmgPlayer);
			}
			else if (actFight == 2) {
				dmgPlayer = (player->mind + player->weaponMag.mind) - enemy.will;
				if (dmgPlayer < 0) { dmgPlayer = 0; }
				printf("%s verursacht %d magischen Schaden!\n", player->name, dmgPlayer);
			}
			else if (actFight == 3) {
				break;
			}
			actFight = 0;

			enemy.health = enemy.health - dmgPlayer;
			if (enemy.health <= 0) {
				break;
			}

			printf("%s greift an!\n", enemy.name);
			if (enemy.atkType == 0) {
				dmgEnemy = enemy.strength - (player->defense + player->armorPhy.defense);
				if (dmgEnemy < 0) { dmgEnemy = 0; }
				printf("%s verursacht %d physischen Schaden!\n", enemy.name, dmgEnemy);
			}
			else {
				dmgEnemy = enemy.mind - (player->will + player->armorMag.will);
				if (dmgEnemy < 0) { dmgEnemy = 0; }
				printf("%s verursacht %d magischen Schaden!\n", enemy.name, dmgEnemy);
			}

			player->healthCur = player->healthCur - dmgEnemy;
			if (player->healthCur <= 0) {
				break;
			}
		}
		else {
			printf("%s greift zuerst an!\n", enemy.name);
			
			if (enemy.atkType == 0) {
				dmgEnemy = (player->defense + player->armorPhy.defense) - enemy.strength;
				if (dmgEnemy < 0) { dmgEnemy = 0; }
				printf("%s verursacht %d physischen Schaden!\n", enemy.name, dmgEnemy);
			}
			else {
				dmgEnemy = (player->will + player->armorMag.will) - enemy.mind;
				if (dmgEnemy < 0) { dmgEnemy = 0; }
				printf("%s verursacht %d magischen Schaden!\n", enemy.name, dmgEnemy);
			}

			player->healthCur = player->healthCur - dmgEnemy;
			if (player->healthCur <= 0) {
				break;
			}


			printf("Du greifst an!\n");
			printf("[1] Physischer Angriff\n[2] Magischer Angriff\n[3] Flucht!\n");
			while (actFight < 1 || actFight > 3) {
				
				while (actFight < 1 || actFight > 3) {
					scanf_s("%d", &actFight);
				}

				if (actFight == 1) {
					dmgPlayer = enemy.defense - (player->strength + player->weaponPhy.strength);
					if (dmgPlayer < 0) { dmgPlayer = 0; }
					printf("%s verursacht %d physischen Schaden!\n", player->name, dmgPlayer);
				}
				else if (actFight == 2) {
					dmgPlayer = enemy.will - (player->mind + player->weaponMag.mind);
					if (dmgPlayer < 0) { dmgPlayer = 0; }
					printf("%s verursacht %d magischen Schaden!\n", player->name, dmgPlayer);
				}
				else if (actFight == 3) {
					break;
				}
				actFight = 0;
			}

			enemy.health = enemy.health - dmgPlayer;
			if (enemy.health <= 0) {
				break;
			}
		}
		showCurHealth(player, enemy);
	}

	if(actFight == 3) {
		printf("Du bist geflohen!\n");
	}
	else if (player->healthCur <= 0) {
		printf("Du wurdest besiegt!\n");
	}
	else if (enemy.health <= 0) {
		player->expCur = player->expCur + enemy.expDrop;
		levelUp(player);
		printf("Du gewinnst!\n");
	}

};

void levelUp(Player* player) {
	if (player->expCur >= player->expNes) {
		player->expCur = player->expCur - player->expNes;
		player->level = player->level + 1;
		player->expNes = player->expNes + (player->expNes / 5);
	}
}