#ifndef PLAYER_H
#define PLAYER_H

#include "Inventory.h"

class Room;

class Player {
public:
    int row;
    int col;
    Inventory inventory;

    Player() {
        row = 1;
        col = 1;
    }

    bool move(char key, Room& room);   // body is at the bottom of Room.h

    void placeAt(int r, int c) {
        row = r;
        col = c;
    }

    bool hasItem(char id) {
        return inventory.hasItem(id);
    }
};

#endif
