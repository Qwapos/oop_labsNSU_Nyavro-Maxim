#include "Renderer.h"
#include "core/CrystalNode.h"
#include <algorithm>
#include "core/GameObject.h"

void Renderer::draw(sf::RenderTarget& target, const GameWorld& world, const std::vector<ObjectId>& selected) const
{
    const GameMap& map = world.map();
    sf::RectangleShape shape ({kCellSize, kCellSize});
    for (int x = 0; x < map.width(); ++x)
    {
        for (int y = 0; y < map.height(); ++y)
        {
            sf::Color color = map.isPassable(x, y) ? sf::Color(30, 80, 30): sf::Color(128, 128, 128);
            shape.setFillColor(color);
            const float fx = static_cast<float>(x);
            const float fy = static_cast<float>(y);
            shape.setPosition({fx * kCellSize, fy * kCellSize});
            target.draw(shape);
        }
    }
    sf::CircleShape crystalShape(0.f);
    crystalShape.setFillColor(sf::Color(80, 200, 255));
    world.forEachCrystal([&](const CrystalNode& c)
    {
        const float r = c.radius() * kCellSize;
        crystalShape.setRadius(r);
        crystalShape.setOrigin({r, r});
        const Vec2 p = c.position() * kCellSize;
        crystalShape.setPosition({p.x, p.y});
        target.draw(crystalShape);
    });

    sf::CircleShape circle(0.f);
    sf::RectangleShape square;
    world.forEachObject([&](const GameObject& obj)
    {
        const bool isSelected = std::ranges::find(selected, obj.id()) != selected.end();
        const float r = obj.radius() * kCellSize;
        const Vec2 p = obj.position() * kCellSize;

        sf::Shape* shape = &circle;
        if (obj.kind() == ObjectKind::Building)
        {
            square.setSize({2.f * r, 2.f * r});
            square.setFillColor(sf::Color(70, 100, 200));
            shape = &square;
        }
        else
        {
            circle.setRadius(r);
            circle.setFillColor(sf::Color::White);
        }
        shape->setOrigin({r, r});
        shape->setPosition({p.x, p.y});
        shape->setOutlineThickness(isSelected ? 3.f : 0.f);
        shape->setOutlineColor(sf::Color::Yellow);
        target.draw(*shape);
    });
}

Vec2 Renderer::pixelToWorld(sf::Vector2f p) const
{
    return {p.x / kCellSize, p.y / kCellSize};
}
void Renderer::drawSelectionBox(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b) const
{
    sf::RectangleShape box({std::abs(a.x - b.x), std::abs(a.y - b.y)});
    box.setPosition({std::min(a.x, b.x), std::min(a.y, b.y)});
    box.setFillColor(sf::Color(255, 255, 255, 30));
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(1.f);
    target.draw(box);
}