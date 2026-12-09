#ifndef RTS_PLAYER_H
#define RTS_PLAYER_H
#include "core/PlayerId.h"

class Player
{
public:
    explicit Player(PlayerId id) : id_(id) {}
    PlayerId id() const { return id_; }
    int crystals() const { return crystals_; }
    void addCrystals(int amount);   // amount < 0 игнорируется
    bool trySpend(int amount);   // false, если не хватает
private:
    PlayerId id_;
    int crystals_ = 0;
};

#endif