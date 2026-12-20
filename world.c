#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#include "world.h"
#include "game.h"

static char notMoveTo[32] = "#SWIM~TQ?+-[]|";
static char canInteractWith[32] = "STIMQ?";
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
        { '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '?', ':', '+', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '+', '#' },
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '*', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
};


void showMap(Map* map, Player* player, int location, int time) {
    for (int i = 0; i < 50; i++)
    {
        printf("\n");
    }
    showPlayerInfo(player);
    showLocTime(location, time);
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

void showMapActions(Map* map) {
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("[w] Hoch\n[a] Links\n[s] Runter\n[d] Rechts\n");
    int i = 0;
    int isAction = 0;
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
        printf("[e] Interagieren\n");
    }
    /*if (map->field[map->playerY][map->playerX] == '*') {    Reisen noch machen!!!
        printf("[e] Reisen");
    }*/
}

void createMap(Map* map, int location) {   
    int y = 0;
    int x = 0;
    char mapCur[length][width];

    if (location == 0) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = theVoid[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        } 
    }
    else if (location == 1) {
        while (y < length) {
            while (x < width) {
                map->field[y][x] = village[y][x];
                x = x + 1;
            }
            y = y + 1;
            x = 0;
        }
    }

    map->field[map->playerY][map->playerX] = '@';
}

void setPlayerLocDefault(Map* map, int location) {
    if(location == 1){
        map->playerY = 9;
        map->playerX = 11;
    }
}

void playerMove(Map* map, Player* player, int location, int time, char move) {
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
        canInteract(map, player, location, time);
        
    }
    if (move != 'e') {
        createMap(map, location);
        showMap(map, player, location, time);
        showMapActions(map);
    }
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

void canInteract(Map* map, Player* player, int location, int time) {
    int i = 0;
    int canInteract = 0;
    int action = 0;

    while (canInteractWith[i] != '\0') {
        if (map->field[map->playerY][map->playerX] == '*' ||
            map->field[map->playerY - 1][map->playerX] == canInteractWith[i] || 
            map->field[map->playerY][map->playerX - 1] == canInteractWith[i] || 
            map->field[map->playerY + 1][map->playerX] == canInteractWith[i] || 
            map->field[map->playerY][map->playerX + 1] == canInteractWith[i]) {
            canInteract = 1;
            if (canInteractWith[i] == '?') { action = 1; }
            if (canInteractWith[i] == 'I') { action = 2; }
            if (canInteractWith[i] == 'T') { action = 3; }
            if (canInteractWith[i] == 'M') { action = 4; }
            if (canInteractWith[i] == 'S') { action = 5; }
            if (canInteractWith[i] == 'Q') { action = 6; }
        }
        i = i + 1;
    }

    if (canInteract != 0) {
        showMap(map, player, location, time);
        interact(map, location, action);
    }
}

void interact(Map* map, int location, int action) {
    if (location == 1) {
        if (action == 1) {
            printf("----------------------------------------------------------------------------------------------------\n");
            printf("Test\n");
            showMapActions(map);
        }
    }
        
}