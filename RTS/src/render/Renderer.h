
#ifndef RTS_RENDERER_H
#define RTS_RENDERER_H
#include <SFML/Graphics.hpp>
#include "core/GameWorld.h"
#include <optional>

class Renderer
{
public:
    void draw(sf::RenderTarget& target, const GameWorld& world,
         const std::vector<ObjectId>& selected) const;
    Vec2 pixelToWorld(sf::Vector2f p) const;
    void drawSelectionBox(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b) const;
private:
    static constexpr float kCellSize = 32.f;
};


#endif //RTS_RENDERER_H
