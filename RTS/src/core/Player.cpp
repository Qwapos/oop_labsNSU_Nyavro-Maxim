#include "core/Player.h"

void Player::addCrystals(int amount)
{
    if (amount > 0) crystals_ += amount;
}

bool Player::trySpend(int amount)
{
    if (amount <= 0 || amount > crystals_) return false;
    crystals_ -= amount;
    return true;
}