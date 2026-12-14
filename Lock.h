#ifndef LOCK_H
#define LOCK_H
class Lock {
    bool unlocked;
    static int totalUnlocks;
protected:
    Lock();
    bool unlock();
public:
    bool isUnlocked() const;
    static int getTotalUnlocks();
};
#endif
