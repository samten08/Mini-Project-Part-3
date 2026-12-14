#ifndef KEY_LOCK_H
#define KEY_LOCK_H
#include "Lock.h"
class KeyLock : public Lock {
    char keyId;
public:
    KeyLock(char keyId);
    char getKeyId() const;
    bool tryKey(char itemId);
};
#endif
