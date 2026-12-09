#ifndef RTS_CRYSTALID_H
#define RTS_CRYSTALID_H

struct CrystalId
{
    int value = 0;   // 0 = "нет кристалла"
    bool operator==(const CrystalId&) const = default;
};

#endif