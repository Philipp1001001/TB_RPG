#include "locationInfo.h"

Location location[10] = {
	//id, name, nearbyLocations, canRest
	{ 1, "Dorf",{ 4, 7 }, 0 },
	{ 2, "Höhle",{ 5, 6, 7 }, 0 },
	{ 3, "Stadt",{ 4, 8}, 0 },
	{ 4, "Straße",{ 1, 3, 7, 8 }, 0 },
	{ 5, "Tiefe Höhle", { 2 }, 1 },
	{ 6, "Tiefer Wald", { 2, 7 }, 1 },
	{ 7, "Wald", { 1, 2, 4, 6, 8 }, 0 },
	{ 8, "Wiese", { 3, 4, 7 }, 0 }
};