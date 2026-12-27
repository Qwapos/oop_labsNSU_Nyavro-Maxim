#ifndef RTS_PLAYER_H
#define RTS_PLAYER_H
#include "core/PlayerId.h"

class Player
{
public:
    struct Color {unsigned char r, g, b; };
    explicit Player(PlayerId id, Color color = Color {255, 255, 255}) : id_(id), color_(color) {}
    PlayerId id() const { return id_; }
    int crystals() const { return crystals_; }
    void addCrystals(int amount);   // amount < 0 игнорируется
    bool trySpend(int amount);   // false, если не хватает
    Color color() const { return color_; }
private:
    PlayerId id_;
    Color color_;
    int crystals_ = 0;
};

#endif