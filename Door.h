#ifndef DOOR_H
#define DOOR_H

#include "KeyLock.h"

class Room;
class Player;

class Door {
private:
    Room* firstRoom;
    int firstRow;
    int firstCol;
    Room* secondRoom;
    int secondRow;
    int secondCol;
    KeyLock* lock;

public:
    Door(Room* first, int firstR, int firstC, Room* second, int secondR, int secondC);

    int getRow(const Room* room) const;
    int getCol(const Room* room) const;

    void setLock(KeyLock* newLock);
    KeyLock* getLock() const;

    Room* goThrough(Player& player, Room* room, char direction);
};

#endif
