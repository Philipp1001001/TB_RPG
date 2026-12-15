#include "locationInfo.h"

Location locations[10] = {
	//name, shrt, nearbyLocations, canRest
	{ "Leere", 'o',{0}, 1},
	{ "Dorf", 'd',{ 4, 7 }, 0 },
	{ "Höhle", 'h',{ 5, 6, 7 }, 0 },
	{ "Stadt", 's',{ 4, 8}, 0 },
	{ "Straße", 'r',{ 1, 3, 7, 8 }, 0 },
	{ "Tiefe Höhle", 't', { 2 }, 1 },
	{ "Tiefer Wald", 'a', { 2, 7 }, 1 },
	{ "Wald", 'w', { 1, 2, 4, 6, 8 }, 0 },
	{ "Wiese", 'i', { 3, 4, 7 }, 0 }
};