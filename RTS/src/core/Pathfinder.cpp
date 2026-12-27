#include "core/Pathfinder.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

namespace
{
    constexpr float kDiagonal = 1.41421356f;

    // octile: не завышает реальную стоимость, значит A* находит кратчайший путь
    float heuristic(const CellPos a, const CellPos b)
    {
        const float dx = static_cast<float>(std::abs(a.x - b.x));
        const float dy = static_cast<float>(std::abs(a.y - b.y));
        return (dx + dy) + (kDiagonal - 2.f) * std::min(dx, dy);
    }
}

std::vector<CellPos> findPath(const GameMap& map, const CellPos start, const CellPos goal,
                              const bool goalMayBeBlocked)
{
    const int w = map.width();
    const int h = map.height();
    if (start.x < 0 || start.y < 0 || start.x >= w || start.y >= h) return {};
    if (goal.x < 0 || goal.y < 0 || goal.x >= w || goal.y >= h) return {};
    if (!goalMayBeBlocked && !map.isPassable(goal)) return {};

    const auto slot = [w](const CellPos c) { return static_cast<std::size_t>(c.y * w + c.x); };
    const auto cellAt = [w](const int i) { return CellPos{i % w, i / w}; };

    const std::size_t total = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
    constexpr float inf = std::numeric_limits<float>::infinity();
    std::vector<float> g(total, inf);       // лучшая известная стоимость до клетки
    std::vector<int> parent(total, -1);     // откуда пришли (индекс клетки)
    std::vector<char> closed(total, 0);

    using Entry = std::pair<float, int>;    // (f = g + эвристика, индекс клетки)
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;

    g[slot(start)] = 0.f;
    open.push({heuristic(start, goal), static_cast<int>(slot(start))});

    bool found = false;
    while (!open.empty())
    {
        const int curIdx = open.top().second;
        open.pop();
        const CellPos cur = cellAt(curIdx);
        if (closed[slot(cur)]) continue;    // устаревшая запись очереди
        closed[slot(cur)] = 1;
        if (cur == goal) { found = true; break; }

        for (int dy = -1; dy <= 1; ++dy)
        {
            for (int dx = -1; dx <= 1; ++dx)
            {
                if (dx == 0 && dy == 0) continue;
                const CellPos n{cur.x + dx, cur.y + dy};
                if (!map.isPassable(n) && !(goalMayBeBlocked && n == goal)) continue;
                const bool diagonal = dx != 0 && dy != 0;
                if (diagonal && (!map.isPassable(cur.x + dx, cur.y) || !map.isPassable(cur.x, cur.y + dy)))
                    continue;               // не срезаем угол стены

                const float tentative = g[slot(cur)] + (diagonal ? kDiagonal : 1.f);
                if (tentative >= g[slot(n)]) continue;
                g[slot(n)] = tentative;
                parent[slot(n)] = curIdx;
                open.push({tentative + heuristic(n, goal), static_cast<int>(slot(n))});
            }
        }
    }
    if (!found) return {};

    std::vector<CellPos> path;
    for (int i = static_cast<int>(slot(goal)); i != -1; i = parent[static_cast<std::size_t>(i)])
        path.push_back(cellAt(i));
    std::reverse(path.begin(), path.end());
    return path;
}