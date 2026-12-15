
typedef struct LocationInfo
{
	char name[32];
	char shrt;
	int nearbyLocations[10];
	int canRest;
} Location;

extern Location locations[10];