#include "GameMap.h"
#include <stdexcept>
#include <cstddef>
namespace
{
    std::size_t cellsCount(int width, int height)
    {
        if (width <= 0  || height <= 0)
        {
            throw std::invalid_argument("GameMap: width and height must be positive");
            }
        return static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    }
}

GameMap::GameMap (int width, int height) : width_(width), height_(height), cells_(cellsCount(width, height), Passability::Floor) {}

std::size_t GameMap::index (int x, int y) const
{
    return static_cast<std::size_t>(y * width_) + x;
}

bool GameMap::inBounds (int x, int y) const
{
    return (x >=0 && x < width_ && y >=0 && y < height_);
}

bool GameMap::isPassable(int x, int y) const
{
    return (inBounds(x, y) && (cells_[index(x, y)] == Passability::Floor));
}

bool GameMap::isPassable(CellPos c) const
{
    return isPassable(c.x, c.y);
}

void GameMap::setPassable(int x, int y, Passability passability)
{
    if (!inBounds(x, y))
    {
        throw std::out_of_range("GameMap: passable index out of bounds");
    }
    cells_[index(x, y)] = passability;
}
int GameMap::width () const
{
    return width_;
}
int GameMap::height () const
{
    return height_;
}