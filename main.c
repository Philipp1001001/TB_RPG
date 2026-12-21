#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#include "player.h"
#include "game.h"
#include "world.h"


Player mainChar;
Enemy enemy;
Map map;
TheWorld world;

int main(int argc, char* argv[]) {

	player_setDefault(&mainChar);
	enemy_setDefault(&enemy);
	createMap(&map, &world);
	createWorld(&world);
	char action = ' ';

	printf("Gib einen Namen ein: ");
	scanf("%s", mainChar.name);

	setPlayerLocDefault(&map, &world);
	createMap(&map, &world);
	showMap(&map, &mainChar, &world);
	showMapActions(&map, &world);
	
	while (world.endGame == 0) {
		while (action != 'w' && action != 'a' && action != 's' && action != 'd' && action != 'e') {
			scanf("%c", &action);
		}
		playerAction(&map, &mainChar, &world, action);
		action = ' ';
	}





	/*printf("Health vor Kampf: %d\n",mainChar.healthCur);
	fight(&mainChar, &enemy, &world);
	printf("Health nach Kampf: %d\n", mainChar.healthCur);*/

	/*srand(time(NULL));
	for (int i = 0; i < 10; i++) {
		int randomNum = rand() % 100;
		printf("Random Number %d: %d\n", i + 1, randomNum);
	}*/


	/*FILE* pFile = fopen("weaponsPhy.csv", "r");
	if (pFile == NULL) {
		printf("Fehler beim Laden der Waffen\n");
		return 1;
	}
	else {
		int i = 3;
		for (int j = 0; j < i; j++) {
			fscanf_s(pFile, "%d,%[^,],%d\n",
				&mainChar.weaponPhy.id,
				mainChar.weaponPhy.name, 32,
				&mainChar.weaponPhy.strength);
		}
		fclose(pFile);
	}

	int dam = mainChar.weaponPhy.strength;

	printf("Name: %s\n", mainChar.name);
	printf("Waffe: %s\n", mainChar.weaponPhy.name);
	printf("Schaden: %d\n", dam);*/

	/*char locDest;
	printf("Name: %s\n", locations[mainChar.locCur].name);
	scanf_s("%c", &locDest, 1);
	mainChar.locCur = travel(mainChar.locCur, locDest);
	printf("Name: %s\n", locations[mainChar.locCur].name);*/


	return 0;
}