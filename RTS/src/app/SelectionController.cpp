
#include "SelectionController.h"

SelectionController::SelectionController(GameWorld& world, const Renderer& renderer, const PlayerId me)
    : world_(world), renderer_(renderer), me_(me) {}

void SelectionController::onKeyPressed(const sf::Keyboard::Key key)
{
    if (world_.result() != GameResult::Playing) return;
    if (key == sf::Keyboard::Key::W)
    {
        for (const ObjectId id : selected_)
            world_.trainWorker(id);   // для не-баз просто вернёт false
    }
    else if (key == sf::Keyboard::Key::E)
    {
        for (const ObjectId id : selected_)
            world_.trainFighter(id, FighterKind::Soldier);
    }
    else if (key == sf::Keyboard::Key::R)
    {
        for (const ObjectId id : selected_)
            world_.trainFighter(id, FighterKind::Archer);
    }
}
void SelectionController::onMousePressed(const sf::Mouse::Button button, sf::Vector2f viewPos)
{
    if (world_.result() != GameResult::Playing) return;
    if (button == sf::Mouse::Button::Left)
    {
        dragStart_ = viewPos;
    }
    else if (button == sf::Mouse::Button::Right)
    {
        const Vec2 point = renderer_.pixelToWorld(viewPos);
        const auto target = world_.objectAt(point);
        const GameObject* victim = target ? world_.find(*target) : nullptr;
        if (const auto crystal = world_.crystalAt(point))
        {
            for (const ObjectId id : selected_)
                world_.orderGather(id, *crystal);
        }
        else if (victim && victim->owner() != me_ && victim->owner().value != 0)
        {
            for (const ObjectId id : selected_)
                world_.orderAttack(id, *target);
        }
        else
        {
            for (const ObjectId id : selected_)
                world_.orderMove(id, point);
        }
    }
}

void SelectionController::onMouseReleased(const sf::Mouse::Button button, const sf::Vector2f viewPos)
{
    if (world_.result() != GameResult::Playing) return;
    if (button != sf::Mouse::Button::Left || !dragStart_.has_value()) return;

    const Vec2 start = renderer_.pixelToWorld(*dragStart_);
    const Vec2 end   = renderer_.pixelToWorld(viewPos);
    dragStart_.reset();

    selected_.clear();
    if (length(end - start) < kDragThreshold)
    {
        if (const auto id = world_.objectAt(end))
        {
            const GameObject* obj = world_.find(*id);
            if (obj && obj->owner() == me_)
                selected_.push_back(*id);
        }
    }
    else
    {
        selected_ = world_.objectsIn(start, end);
        std::erase_if(selected_, [this](const ObjectId id)
        {
            const GameObject* obj = world_.find(id);
            return !obj || !(obj->owner() == me_);
        });
    }
}