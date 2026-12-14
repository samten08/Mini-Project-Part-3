#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Item.h"
#include "Player.h"
#include "Room.h"
#include "Door.h"
#include "KeyLock.h"
using namespace std;

int main() {
    srand(time(0));

    Player player;
    Room lobby(5, 9, &player);
    Room gallery(5, 7, &player);

    Door door(&lobby, 2, 8, &gallery, 2, 0);
    lobby.setDoor(&door);
    gallery.setDoor(&door);

    KeyLock lock('k');
    door.setLock(&lock);

    Item key('k');
    Item potion('p');
    Item coin('c');
    Item gem('g');
    lobby.placeItem(&key);
    lobby.placeItem(&potion);
    gallery.placeItem(&coin);
    gallery.placeItem(&gem);

    Room* currentRoom = &lobby;

    currentRoom->draw();
    player.inventory.print();

    char input;
    cin >> input;
    while (input != 'q') {
        bool moved = player.move(input, *currentRoom);

        if (!moved) {
            Room* nextRoom = currentRoom;
            if (currentRoom->getDoor() != nullptr) {
                nextRoom = currentRoom->getDoor()->goThrough(player, currentRoom, input);
            }
            if (nextRoom == currentRoom) {
                cout << "You can't go that way." << endl;
            }
            currentRoom = nextRoom;
        }

        currentRoom->draw();
        player.inventory.print();
        cin >> input;
    }

    return 0;
}
