#include "Door.h"
#include "Room.h"
#include "Player.h"

Door::Door(Room* first, int firstR, int firstC, Room* second, int secondR, int secondC) {
    firstRoom = first;
    firstRow = firstR;
    firstCol = firstC;
    secondRoom = second;
    secondRow = secondR;
    secondCol = secondC;
    lock = nullptr;
}

int Door::getRow(const Room* room) const {
    if (room == firstRoom) {
        return firstRow;
    }
    if (room == secondRoom) {
        return secondRow;
    }
    return -1;
}

int Door::getCol(const Room* room) const {
    if (room == firstRoom) {
        return firstCol;
    }
    if (room == secondRoom) {
        return secondCol;
    }
    return -1;
}

void Door::setLock(KeyLock* newLock) {
    lock = newLock;
}

KeyLock* Door::getLock() const {
    return lock;
}

Room* Door::goThrough(Player& player, Room* room, char direction) {
    if (getRow(room) == -1) {
        return room;
    }

    int stepRow = 0;
    int stepCol = 0;
    if (direction == 'w') {
        stepRow = -1;
    } else if (direction == 's') {
        stepRow = 1;
    } else if (direction == 'a') {
        stepCol = -1;
    } else if (direction == 'd') {
        stepCol = 1;
    } else {
        return room;
    }

    int nextRow = player.row + stepRow;
    int nextCol = player.col + stepCol;

    if (nextRow != getRow(room) || nextCol != getCol(room)) {
        return room;
    }

    if (lock != nullptr && !lock->isUnlocked()) {
        if (player.hasItem(lock->getKeyId())) {
            lock->tryKey(lock->getKeyId());
        }
        if (!lock->isUnlocked()) {
            return room;
        }
    }

    Room* otherRoom;
    if (room == firstRoom) {
        otherRoom = secondRoom;
    } else {
        otherRoom = firstRoom;
    }

    player.placeAt(getRow(otherRoom) + stepRow, getCol(otherRoom) + stepCol);
    return otherRoom;
}
