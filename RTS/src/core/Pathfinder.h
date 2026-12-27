#ifndef RTS_PATHFINDER_H
#define RTS_PATHFINDER_H
#include <vector>
#include "core/CellPos.h"
#include "core/GameMap.h"

// Кратчайший путь по клеткам от start до goal включительно (A*, 8 направлений,
// без срезания углов). Пустой вектор = пути нет.
std::vector<CellPos> findPath(const GameMap& map, CellPos start, CellPos goal,
                              bool goalMayBeBlocked = false);
#endif