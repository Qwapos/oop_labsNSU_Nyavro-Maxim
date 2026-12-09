#include "core/CrystalNode.h"
#include <algorithm>

CrystalNode::CrystalNode(CrystalId id, Vec2 position, int amount)
    : id_(id), position_(position), remaining_(amount) {}

int CrystalNode::extract(int amount)
{
    if (amount <= 0) return 0;
    const int taken = std::min(amount, remaining_);
    remaining_ -= taken;
    return taken;
}