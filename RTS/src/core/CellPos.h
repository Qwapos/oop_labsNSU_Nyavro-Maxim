

#ifndef RTS_CELLPOS_H
#define RTS_CELLPOS_H
#include "core/Vec2.h"

struct CellPos {
    int x; int y;
    bool operator==(const CellPos&) const = default;
};

inline CellPos cellOf(const Vec2 p)
{
    return {.x = static_cast<int>(std::floor(p.x)), .y = static_cast<int>(std::floor(p.y))};
}

#endif //RTS_CELLPOS_H
