//
// Created by nyamax on 23.11.2026.
//
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <memory>
#include "Game.h"
#include "core/Worker.h"
#include "core/Base.h"

Game::Game() :
    window_(sf::VideoMode({1280, 720}), "RTS"),
    world_(40, 22)
{
    window_.setFramerateLimit(60);
    playerId_ = world_.addPlayer(Player::Color{60, 120, 255});
    world_.player(playerId_)->addCrystals(20);
    const ObjectId base = world_.addBase({2, 2}, playerId_);
    world_.addDepot({6, 2}, playerId_);
    world_.addBarracks({2, 8}, playerId_);
    world_.addCrystal({8.5f, 2.5f}, 50);
    world_.addCrystal({8.5f, 4.5f}, 50);
    world_.addObject(std::make_unique<Worker>(Vec2{2.5f, 4.5f}, playerId_, base));
    world_.addObject(std::make_unique<Worker>(Vec2{3.5f, 4.5f}, playerId_, base));
    enemyId_ = world_.addPlayer(Player::Color{220, 50, 50});
    world_.player(enemyId_)->addCrystals(20);
    const ObjectId enemyBase = world_.addBase({34, 2}, enemyId_);
    world_.addBarracks({34, 8}, enemyId_);
    world_.addCrystal({31.5f, 2.5f}, 50);
    world_.addCrystal({31.5f, 4.5f}, 50);
    world_.addObject(std::make_unique<Worker>(Vec2{34.5f, 4.5f}, enemyId_, enemyBase));
    world_.addObject(std::make_unique<Worker>(Vec2{35.5f, 4.5f}, enemyId_, enemyBase));
    ai_ = std::make_unique<AiController>(enemyId_);
    world_.setHumanPlayer(playerId_);
    controller_ = std::make_unique<SelectionController>(world_, renderer_, playerId_);
}


void Game::run()
{
    while (window_.isOpen())
    {
        processEvents();
        update(clock_.restart().asSeconds());
        render();
    }
}

void Game::processEvents()
{
    while (const auto event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window_.close();
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
                window_.close();
            else
                controller_->onKeyPressed(key->code);
        }
        else if (const auto* press = event->getIf<sf::Event::MouseButtonPressed>())
            controller_->onMousePressed(press->button, window_.mapPixelToCoords(press->position));
        else if (const auto* release = event->getIf<sf::Event::MouseButtonReleased>())
            controller_->onMouseReleased(release->button, window_.mapPixelToCoords(release->position));
    }
}

void Game::update(const float dt)
{
    world_.update(dt);
    if (world_.result() == GameResult::Playing)
        ai_->update(dt, world_);

    std::string status;
    switch (world_.result())
    {
    case GameResult::Won:     status = "   VICTORY"; break;
    case GameResult::Lost:    status = "   DEFEAT";  break;
    case GameResult::Playing: break;
    }

    if (const Player* p = world_.player(playerId_))
    {
        window_.setTitle("RTS   crystals: " + std::to_string(p->crystals())
            + "   supply: " + std::to_string(world_.supplyUsed(playerId_))
            + "/" + std::to_string(world_.supplyCap(playerId_))
            + status);
    }
}

void Game::render()
{
    window_.clear();
    renderer_.draw(window_, world_, controller_->selected());
    if (const auto start = controller_->dragStart())
        renderer_.drawSelectionBox(window_, *start,
            window_.mapPixelToCoords(sf::Mouse::getPosition(window_)));
    window_.display();
}
