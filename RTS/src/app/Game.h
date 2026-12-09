
#ifndef RTS_GAME_H
#define RTS_GAME_H
#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameWorld.h"
#include "render/Renderer.h"

class Game
{
public:
    Game();
    void run();
private:
    sf::RenderWindow window_;
    sf::Clock clock_;
    GameWorld world_;
    Renderer renderer_;
    std::vector<ObjectId> selected_;
    std::optional<sf::Vector2f> dragStart_;
    static constexpr float kDragThreshold = 0.15f;
    void update(float dt);
    void render();
    void processEvents();
    void onKeyPressed(const sf::Event::KeyPressed& key);
    void onMousePressed(const sf::Event::MouseButtonPressed& press);
    void onMouseReleased(const sf::Event::MouseButtonReleased& release);
    PlayerId playerId_;
};


#endif //RTS_GAME_H
