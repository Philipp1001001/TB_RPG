
typedef struct LocationInfo
{
	int id;
	char name[32];
	int nearbyLocations[10];
	int canRest;
} Location;