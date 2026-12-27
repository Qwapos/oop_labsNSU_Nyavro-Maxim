
#ifndef RTS_SELECTIONCONTROLLER_H
#define RTS_SELECTIONCONTROLLER_H
#include <SFML/Graphics.hpp>
#include "render/Renderer.h"

namespace sf::Mouse
{
    enum class Button;
}

struct PlayerId;
class GameWorld;

class SelectionController
{
public:
    SelectionController(GameWorld& world, const Renderer& renderer, PlayerId me);
    void onMousePressed(sf::Mouse::Button button, sf::Vector2f viewPos);
    void onMouseReleased(sf::Mouse::Button button, sf::Vector2f viewPos);
    void onKeyPressed(sf::Keyboard::Key key);
    const std::vector<ObjectId>& selected() const { return selected_; }
    std::optional<sf::Vector2f> dragStart() const { return dragStart_; }
private:
    static constexpr float kDragThreshold = 0.15f;
    GameWorld& world_;
    const Renderer& renderer_;
    PlayerId me_;
    std::vector<ObjectId> selected_;
    std::optional<sf::Vector2f> dragStart_;
};


#endif //RTS_SELECTIONCONTROLLER_H
