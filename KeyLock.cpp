#include "KeyLock.h"
KeyLock::KeyLock(char keyId) : Lock(), keyId(keyId) {}
char KeyLock::getKeyId() const { return keyId; }
bool KeyLock::tryKey(char itemId) {
    if (itemId != keyId) return false;
    return unlock();
}
