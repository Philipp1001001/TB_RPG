#include <stdio.h>

#include "travel.h"
#include "locationInfo.h"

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