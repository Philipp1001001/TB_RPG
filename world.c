#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#include "world.h"

#define NumbersOfLocations 8

static char notMoveTo[32] = "#SWIM~TQX?+-[]{}|";
static char canInteractWith[32] = "STIMQX?";
static char theVoid[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char village[length][width] = {
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '*', '#', '#', '#', '#' },
        { '#', ' ', ' ', 'I', ' ', '[', ']', ' ', ' ', '[', ']', ' ', ' ', '[', 'T', ']', ' ', ' ', ' ', '?', ':', ' ', 'I', ' ', '#' },
        { '#', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', ':', '.', '.', '.', '.', '.', ':', '.', '.', '.', '#' },
        { '#', ' ', ' ', '[', 'M', ']', ' ', ' ', 'I', ' ', '#', ':', 'W', '~', 'W', '~', 'W', '~', 'W', '~', 'W', '~', 'W', '~', '#' },
        { '#', '.', '.', '.', ':', '.', '.', '.', '.', '.', '.', ':', '~', 'W', '~', 'W', '~', 'W', '~', 'W', '~', 'W', '~', 'W', '#' },
        { '#', ':', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', ':', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '#' },
        { '#', ':', ' ', '[', ']', ' ', ' ', '[', 'S', ']', ' ', ':', '+', '-', '-', '+', ':', '+', '-', '-', '-', '-', '-', '+', '#' },
        { '#', ':', '.', '.', '.', '.', '.', '.', ':', '.', '.', ':', '|', 'Q', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'Q', ' ', '|', '#' },
        { '#', '{', 'X', '}', ' ', ' ', '#', ' ', ' ', ' ', '?', ':', '+', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '+', '#' },
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '*', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
};
static char cave[length][width] = {
    { '%', '%', '%', '%', '%', '*', '*', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%' },
    { '%', '%', '%', '%', '%', ' ', ' ', '%', '%', '%', '%', '%', ' ', '.', ' ', ' ', ' ', '.', ' ', ' ', ':', ':', ' ', ' ', '%' },
    { '%', '%', '%', '%', '.', ' ', '.', ' ', ' ', '.', '.', ' ', ':', ' ', '%', '%', '%', '%', '.', '.', ' ', ' ', ' ', ' ', '%' },
    { '%', '%', '%', ' ', ' ', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', ' ', ' ', ' ', ' ', ':', '.', '.', ' ', '%' },
    { '%', ' ', ' ', ':', ' ', '%', '%', '%', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.', ' ', '.', '.', ':', ' ', ' ', ':', ' ', '%' },
    { '%', ' ', '.', '.', ' ', ' ', '%', '%', '%', ' ', ' ', ' ', ' ', ' ', '.', ' ', ' ', ' ', ' ', ' ', '%', '%', '%', '%', '%' },
    { '%', '%', ' ', ' ', '.', ' ', ' ', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '?', ' ', ' ', '*' },
    { '%', '%', '%', ' ', ':', ' ', ' ', ' ', ':', '.', '.', ' ', ' ', '.', ' ', ':', ' ', ' ', '.', ':', '.', ' ', ' ', ' ', '*' },
    { '%', '%', '%', '%', '%', '%', ' ', ' ', '.', ' ', ' ', ':', ' ', ' ', '.', '.', ' ', '%', '%', '%', '%', '%', '%', '%', '%' },
    { '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%', '%' }
};
static char city[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char road[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char deepcave[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char deepwoods[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char woods[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};
static char grassland[length][width] = {
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' }
};

Location locations[10] = {
    //name, shrt, nearbyLocations, canRest
    { "Leere", 'o',{ 0 }, 1 },
    { "Dorf", 'd',{ 4, 7 }, 0 },
    { "Hoehle", 'h',{ 5, 6, 7 }, 0 },
    { "Stadt", 's',{ 4, 8 }, 0 },
    { "Strasse", 'r',{ 1, 3, 7, 8 }, 0 },
    { "Tiefe Hoehle", 't',{ 2 }, 1 },
    { "Tiefer Wald", 'a',{ 2, 7 }, 1 },
    { "Wald", 'w',{ 1, 2, 4, 6, 8 }, 0 },
    { "Wiese", 'i',{ 3, 4, 7 }, 0 }
};

void createWorld(TheWorld* world) {
    world->time = 360;
    world->curLocation = 1;
    world->endGame = 0;
}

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
        return locCur;
    }


    if (locations[locCur].nearbyLocations[j] == 0) {
        
        return 42;
    }
}

void timeGoesOn(TheWorld* world, int min) {
    world->time = world->time + min;
    world->time = world->time % 1440;
}

void showLocTime(TheWorld* world) {
    int hours = world->time / 60;
    int minutes = world->time % 60;
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("Aktueller Ort: %s, Uhrzeit: %02d:%02d\n", locations[world->curLocation].name, hours, minutes);
}

void showMap(Map* map, Player* player, TheWorld* world) {
    for (int i = 0; i < 50; i++)
    {
        printf("\n");
    }
    showPlayerInfo(player);
    showLocTime(world);
    printf("----------------------------------------------------------------------------------------------------\n");
    int y = 0;
    int x = 0;
    while (y < length) {
        while (x < width) {
            printf("%c", map->field[y][x]);
            x = x + 1;
        }
        printf("\n");
        y = y + 1;
        x = 0;
    }
}

void showMapActions(Map* map, TheWorld* world) {
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("[w] Hoch\n[a] Links\n[s] Runter\n[d] Rechts\n");
    int i = 0;
    int isAction = 0;
    int travel = 0;
    while (canInteractWith[i] != '\0') {
        if (map->field[map->playerY - 1][map->playerX] == canInteractWith[i] ||
            map->field[map->playerY][map->playerX - 1] == canInteractWith[i] ||
            map->field[map->playerY + 1][map->playerX] == canInteractWith[i] ||
            map->field[map->playerY][map->playerX + 1] == canInteractWith[i]) {
            isAction = 1;
        }
        i = i + 1;
    }

    if (isAction == 1) {
        printf("\n[e] Interagieren\n");
    }
    travel = canTravel(map, world);
    if (travel != 0) {
        printf("\n[e] Reisen\n");
    }
}

void createMap(Map* map, TheWorld* world) {   
    int y = 0;
    int x = 0;
    char mapCur[length][width];

    if (world->curLocation == 0) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = theVoid[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        } 
    }
    else if (world->curLocation == 1) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = village[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 2) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = cave[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 3) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = city[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 4) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = road[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 5) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = deepcave[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 6) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = deepwoods[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 7) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = woods[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }
    else if (world->curLocation == 8) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = grassland[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }

    map->field[map->playerY][map->playerX] = '@';
}

void setPlayerLocDefault(Map* map, TheWorld* world) {
    if(world->curLocation == 0){ map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 1) { map->playerY = 9; map->playerX = 11; }
    else if (world->curLocation == 2) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 3) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 4) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 5) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 6) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 7) { map->playerY = 4; map->playerX = 12; }
    else if (world->curLocation == 8) { map->playerY = 4; map->playerX = 12; }
}

void playerAction(Map* map, Player* player, TheWorld* world, char move) {
    int canMove = 0;

    if (move == 'w') {
        canMove = canMoveTo(map, 0);
        if (canMove != 0){
            map->playerY = map->playerY - 1;
        }
    }
    else if(move == 'a') {
        canMove = canMoveTo(map, 1);
        if (canMove != 0) {
            map->playerX = map->playerX - 1;
        }
    }
    else if (move == 's') {
        canMove = canMoveTo(map, 2);
        if (canMove != 0) {
            map->playerY = map->playerY + 1;
        }
    }
    else if (move == 'd') {
        canMove = canMoveTo(map, 3);
        if (canMove != 0) {
            map->playerX = map->playerX + 1;
        }
    }
    else if (move == 'e') {
        canInteract(map, player, world);
        
    }
    if (move != 'e') {
        createMap(map, world);
        showMap(map, player, world);
        showMapActions(map, world);
    }
        timeGoesOn(world, 1);
}

int canMoveTo(Map* map, int move) {
    int i = 0;
    int canMove = 1;

    if (move == 0) {
        if (map->playerY - 1 == -1) {
            canMove = 0;
            return canMove;
        }
        while (notMoveTo[i] != '\0') {
            if (map->field[map->playerY - 1][map->playerX] == notMoveTo[i]) {
                canMove = 0;
            }
            i = i + 1;
        }
    }
    else if (move == 1) {
        if (map->playerX - 1 == -1) {
            canMove = 0;
            return canMove;
        }
        while (notMoveTo[i] != '\0') {
            if (map->field[map->playerY][map->playerX - 1] == notMoveTo[i]) {
                canMove = 0;
            }
            i = i + 1;
        }
    }
    else if (move == 2) {
        if (map->playerY + 1 == length) {
            canMove = 0;
            return canMove;
        }
        while (notMoveTo[i] != '\0') {
            if (map->field[map->playerY + 1][map->playerX] == notMoveTo[i]) {
                canMove = 0;
            }
            i = i + 1;
        }
    }
    else if (move == 3) {
        if (map->playerX + 1 == width) {
            canMove = 0;
            return canMove;
        }
        while (notMoveTo[i] != '\0') {
            if (map->field[map->playerY ][map->playerX + 1] == notMoveTo[i]) {
                canMove = 0;
            }
            i = i + 1;
        }
       
    }
    return canMove;
}

void canInteract(Map* map, Player* player, TheWorld* world) {
    int i = 0;
    int canInteract = 0;
    int action = 0;
    int canTravelFromHere = 0;
    char travelThere = ' ';
    int travelDes = 0;

    while (canInteractWith[i] != '\0') {
        if (map->field[map->playerY - 1][map->playerX] == canInteractWith[i] || 
            map->field[map->playerY][map->playerX - 1] == canInteractWith[i] || 
            map->field[map->playerY + 1][map->playerX] == canInteractWith[i] || 
            map->field[map->playerY][map->playerX + 1] == canInteractWith[i]) {
            canInteract = 1;
            if (canInteractWith[i] == 'X') { action = 1; }
            if (canInteractWith[i] == '?') { action = 2; }
            if (canInteractWith[i] == 'I') { action = 3; }
            if (canInteractWith[i] == 'T') { action = 4; }
            if (canInteractWith[i] == 'M') { action = 5; }
            if (canInteractWith[i] == 'S') { action = 6; }
            if (canInteractWith[i] == 'Q') { action = 7; }
        }
        i = i + 1;
    }
    
    if (canInteract != 0) {
        showMap(map, player, world);
        interact(map, world, action);
    }

    canTravelFromHere = canTravel(map, world);
    if (canTravelFromHere != 0) {
        printf("Wohin willst du reisen?\n");
        showWhereToGo(world->curLocation);
        while (travelThere != 'd' &&
               travelThere != 'h' &&
               travelThere != 's' &&
               travelThere != 'r' &&
               travelThere != 't' &&
               travelThere != 'a' &&
               travelThere != 'w' &&
               travelThere != 'i') {
            scanf("%c", &travelThere);
        }
        travelDes = travel(world->curLocation, travelThere);
        if (travelDes == 42) {
            showMap(map, player, world);
            printf("Du kannst von hier aus nicht dorthin reisen.\n");
            showMapActions(map, world);

        }
        else if (travelDes != world->curLocation) {
            world->curLocation = travelDes;
            afterTravel(map, player, world);
        }
        else {

            showMap(map, player, world);
            printf("Du bist bereits an diesem Ort.\n");
            showMapActions(map, world);
        }
        
    }
}

void interact(Map* map, TheWorld* world, int action) {
    if (world->curLocation == 1) {
        if (action == 1) {
            int end = 0;
            printf("Willst du das Spiel beenden?\n[0] Nein\n[1] Ja\n");
            scanf("%d", &end);
            if (end == 1) {
                world->endGame = 1;
            }
            else {
                showMapActions(map, world);
            }
        }
        else if (action == 2) {
            printf("----------------------------------------------------------------------------------------------------\n");
            printf("Schild:\nDas ist ein Schild.\n");
            showMapActions(map , world);
        }
        else if (action == 3) {
            // I
        }
        else if (action == 4) {
            // T
        }
        else if (action == 5) {
            // M
        }
        else if (action == 6) {
            // S
        }
        else if (action == 7) {
            printf("----------------------------------------------------------------------------------------------------\n");
            printf("Kuh:\nMuuuuuh\n");
            showMapActions(map, world);
        }
    }
        
}

int canTravel(Map* map, TheWorld* world) {
    int canTravelThere = 0;

    if (world->curLocation == 1) {
        if ((map->playerY == 9 && map->playerX == 11) || (map->playerY == 0 && map->playerX == 20)) {
            canTravelThere = 1;
        }
    }

    return canTravelThere;
}

void afterTravel(Map* map, Player* player, TheWorld* world) {
    if (world->curLocation >= 1 || world->curLocation <= NumbersOfLocations) {
        setPlayerLocDefault(map, world);
        createMap(map, world);
        showMap(map, player, world);
        showMapActions(map, world);
    }
}

void showWhereToGo(int locCur) {
    if (locCur == 1) { printf("St[r]asse\n[w]ald\n"); }
    if (locCur == 2) { printf("[t]iefe Hoehle\n[w]ald\nTiefer W[a]ld\n"); }
    if (locCur == 3) { printf("St[r]asse\nW[i]ese\n"); }
    if (locCur == 4) { printf("[d]orf\n[s]tadt\n[w]ald\nw[i]ese\n"); }
    if (locCur == 5) { printf("[h]oehle\n"); }
    if (locCur == 6) { printf("[w]ald\n[h]oehle\n"); }
    if (locCur == 7) { printf("Tiefer W[a]ld\n[h]oehle\nst[r]asse\n[d]orf\nw[i]ese\n"); }
    if (locCur == 8) { printf("St[r]asse\n[s]tadt\n[w]ald\n"); }
}