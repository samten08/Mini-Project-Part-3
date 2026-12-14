#include "Lock.h"

int Lock::totalUnlocks = 0;
Lock::Lock() : unlocked(false) {}
bool Lock::isUnlocked() const { return unlocked; }
int Lock::getTotalUnlocks() { return totalUnlocks; }
bool Lock::unlock() {
    if (unlocked) return false;
    unlocked = true;
    ++totalUnlocks;
    return true;
}
