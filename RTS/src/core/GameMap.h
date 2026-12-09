//
// Created by nyamax on 23.11.2026.
//

#ifndef RTS_GAMEMAP_H
#define RTS_GAMEMAP_H
#include <vector>
#include "core/CellPos.h"

enum class Passability {Wall, Floor};

class GameMap
{
public:
    // изначально заполним все клетки Floor, при некорректных (отрицательных или нулевых) размерах выбрасываем исключение invalid_argument
    GameMap(int width, int height);
    // будем считать все клетки за пределами поля недостижимыми -> непроходимыми
    bool isPassable (int x, int y) const;
    bool isPassable (CellPos c) const;
    // при попытке изменения клетки за пределами поля выбрасываем исключение out_of_range
    void setPassable(int x, int y, Passability passable);
    int width() const;
    int height() const;
private:
    int width_;
    int height_;
    std::vector<Passability> cells_;
    //индекс будем считать как y * width + x
    std::size_t index (int x, int y) const;
    bool inBounds (int x, int y) const;
};


#endif //RTS_GAMEMAP_H
