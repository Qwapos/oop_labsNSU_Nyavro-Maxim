
#ifndef RTS_GAME_H
#define RTS_GAME_H
#include <SFML/Graphics.hpp>
#include <memory>
#include "app/SelectionController.h"
#include "core/AiController.h"
#include "core/GameWorld.h"
#include "render/Renderer.h"

class Game
{
public:
    Game();
    void run();
private:
    void processEvents();
    void update(float dt);
    void render();

    sf::RenderWindow window_;
    sf::Clock clock_;
    GameWorld world_;
    Renderer renderer_;
    PlayerId playerId_;
    PlayerId enemyId_;
    std::unique_ptr<AiController> ai_;
    std::unique_ptr<SelectionController> controller_;
};


#endif //RTS_GAME_H
