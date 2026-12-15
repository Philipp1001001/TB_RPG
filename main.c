#include <stdio.h>
#include <stdlib.h>

#include "playerInfo.h"
#include "enemyInfo.h"
#include "locationInfo.h"
#include "timeGoesOn.h"
#include "travel.h"

int main(int argc, char* argv[]) {

	/*printf("Gib einen Namen ein: ");
	scanf_s("%s", mainChar.name, 32);*/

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
		
	}

	int dam = mainChar.weaponPhy.strength;

	printf("Name: %s\n", mainChar.name);
	printf("Waffe: %s\n", mainChar.weaponPhy.name);
	printf("Schaden: %d\n", dam);*/
	char locDest;

	printf("Name: %s\n", locations[mainChar.locCur].name);
	scanf_s("%c", &locDest, 1);
	mainChar.locCur = travel(mainChar.locCur, locDest);
	printf("Name: %s\n", locations[mainChar.locCur].name);
	


	return 0;
}