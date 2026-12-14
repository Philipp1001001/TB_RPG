#include "timeGoesOn.h"

int TimeGoesOn(int time, int min) {
	time = time + min;
	time = time % 1440;
	return time;
}