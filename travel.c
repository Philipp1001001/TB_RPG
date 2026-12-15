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
	while (locations[locCur].nearbyLocations[j] != 0) {
		if(locations[locCur].nearbyLocations[j] == destIndex) {
			return destIndex;
		}
		j = j + 1;
	}	
}