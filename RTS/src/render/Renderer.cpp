#include "Renderer.h"
#include "core/CrystalNode.h"
#include "core/GameObject.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>


namespace
{
    constexpr float kCellSize = 32.f;
    const sf::Color kNeutralColor(200, 200, 200);
    const sf::Color kFloorColor(30, 80, 30);
    const sf::Color kWallColor(128, 128, 128);
    const sf::Color kCrystalColor(80, 200, 255);
    const sf::Color kSelectionColor = sf::Color::Yellow;

    sf::Color shade (sf::Color c, float k)
    {
        const auto scale = [k](const std::uint8_t v)
        {
            return static_cast<std::uint8_t>(std::min(255.f, static_cast<float>(v) * k));
        };
        return sf::Color(scale(c.r), scale(c.g), scale(c.b));
    }

    sf::Color colorOf(const GameObject& obj, const GameWorld& world)
    {
        sf::Color team = kNeutralColor;

        if (const Player* p = world.player(obj.owner()))
        {
            const Player::Color c = p->color();
            team = sf::Color(c.r, c.g, c.b);
        }
        switch (obj.appearance())
        {
        case Appearance::Unit:     return shade(team, 1.4f);
        case Appearance::Worker:   return shade(team, 1.4f);
        case Appearance::Fighter:  return team;
        case Appearance::Base:     return shade(team, 0.6f);
        case Appearance::Barracks: return shade(team, 0.8f);
        case Appearance::Depot:    return shade(team, 0.45f);
        }
        return team;
    }


    void drawMap(sf::RenderTarget& target, const GameMap& map)
    {
        sf::RectangleShape shape ({kCellSize, kCellSize});
        for (int x = 0; x < map.width(); ++x)
        {
            for (int y = 0; y < map.height(); ++y)
            {
                const sf::Color color = map.isPassable(x, y) ? kFloorColor: kWallColor;
                shape.setFillColor(color);
                const float fx = static_cast<float>(x);
                const float fy = static_cast<float>(y);
                shape.setPosition({fx * kCellSize, fy * kCellSize});
                target.draw(shape);
            }
        }
    }

    void drawCrystals(sf::RenderTarget& target, const GameWorld& world)
    {
        sf::CircleShape crystalShape(0.f);
        crystalShape.setFillColor(kCrystalColor);
        world.forEachCrystal([&](const CrystalNode& c)
        {
            const float r = c.radius() * kCellSize;
            crystalShape.setRadius(r);
            crystalShape.setOrigin({r, r});
            const Vec2 p = c.position() * kCellSize;
            crystalShape.setPosition({p.x, p.y});
            target.draw(crystalShape);
        });
    }

    void drawObjects(sf::RenderTarget& target, const GameWorld& world,
                     const std::vector<ObjectId>& selected)
    {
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
                shape = &square;
            }
            else
            {
                circle.setRadius(r);
            }
            shape->setFillColor(colorOf(obj, world));
            shape->setOrigin({r, r});
            shape->setPosition({p.x, p.y});
            shape->setOutlineThickness(isSelected ? 3.f : 0.f);
            shape->setOutlineColor(kSelectionColor);
            target.draw(*shape);
        });
    }
    const sf::Color kBarBackColor(40, 40, 40);

    void drawHealthBars(sf::RenderTarget& target, const GameWorld& world)
    {
        sf::RectangleShape back;
        sf::RectangleShape fill;
        world.forEachObject([&](const GameObject& obj)
        {
            // только у раненых и только у живых
            if (!obj.isAlive() || obj.maxHealth() <= 0.f || obj.health() >= obj.maxHealth()) return;

            const float ratio = obj.health() / obj.maxHealth();
            const float width = std::max(24.f, obj.radius() * 2.f * kCellSize);
            const Vec2 p = obj.position() * kCellSize;
            const float left = p.x - width / 2.f;
            const float top = p.y - obj.radius() * kCellSize - 10.f;

            back.setSize({width, 5.f});
            back.setPosition({left, top});
            back.setFillColor(kBarBackColor);

            fill.setSize({width * ratio, 5.f});
            fill.setPosition({left, top});
            fill.setFillColor(sf::Color(static_cast<std::uint8_t>(255.f * (1.f - ratio)),
                                        static_cast<std::uint8_t>(200.f * ratio), 0));

            target.draw(back);
            target.draw(fill);
        });
    }
}


void Renderer::draw(sf::RenderTarget& target, const GameWorld& world,
                    const std::vector<ObjectId>& selected) const
{
    drawMap(target, world.map());
    drawCrystals(target, world);
    drawObjects(target, world, selected);
    drawHealthBars(target, world);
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