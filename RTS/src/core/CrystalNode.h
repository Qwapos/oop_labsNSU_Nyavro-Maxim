#ifndef RTS_CRYSTALNODE_H
#define RTS_CRYSTALNODE_H
#include "core/CrystalId.h"
#include "core/Vec2.h"

class CrystalNode
{
public:
    CrystalNode(CrystalId id, Vec2 position, int amount);
    CrystalId id() const { return id_; }
    Vec2 position() const { return position_; }
    int remaining() const { return remaining_; }
    bool isDepleted() const { return remaining_ <= 0; }
    float radius() const { return 0.4f; }   // в клетках, для клика и отрисовки

    // Забирает до amount штук, возвращает сколько реально забрал.
    int extract(int amount);
private:
    CrystalId id_;
    Vec2 position_;
    int remaining_;
};

#endif