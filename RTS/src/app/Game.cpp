//
// Created by nyamax on 23.11.2026.
//
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include "Game.h"
#include "core/Unit.h"
#include "core/Worker.h"
#include "core/Base.h"

Game::Game() :
    window_(sf::VideoMode({1280, 720}),
            "RTS"
    ),
    world_(40, 22)
{
    window_.setFramerateLimit(60);
    playerId_ = world_.addPlayer();
    world_.player(playerId_)->addCrystals(10);
    const ObjectId base = world_.addBase({2, 2}, playerId_);
    world_.addCrystal({8.5f, 2.5f}, 50);
    world_.addCrystal({8.5f, 4.5f}, 50);
    world_.addObject(std::make_unique<Worker>(Vec2{2.5f, 4.5f}, playerId_, base));
    world_.addObject(std::make_unique<Worker>(Vec2{3.5f, 4.5f}, playerId_, base));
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
            onKeyPressed(*key);
        else if (const auto* press = event->getIf<sf::Event::MouseButtonPressed>())
            onMousePressed(*press);
        else if (const auto* release = event->getIf<sf::Event::MouseButtonReleased>())
            onMouseReleased(*release);
    }
}

void Game::onKeyPressed(const sf::Event::KeyPressed& key)
{
    if (key.code == sf::Keyboard::Key::Escape) { window_.close(); }
    else if (key.code == sf::Keyboard::Key::W)
    {
        for (const ObjectId id : selected_)
            world_.trainWorker(id);   // для не-баз просто вернёт false
    }
}
void Game::onMousePressed(const sf::Event::MouseButtonPressed& press)
{
    if (press.button == sf::Mouse::Button::Left)
    {
        dragStart_ = window_.mapPixelToCoords(press.position);
    }
    else if (press.button == sf::Mouse::Button::Right)
    {
        const Vec2 point = renderer_.pixelToWorld(window_.mapPixelToCoords(press.position));
        if (const auto crystal = world_.crystalAt(point))
        {
            for (const ObjectId id : selected_)
                world_.orderGather(id, *crystal);
        }
        else
        {
            for (const ObjectId id : selected_)
                world_.orderMove(id, point);
        }
    }
}
void Game::onMouseReleased(const sf::Event::MouseButtonReleased& release)
{
    if (release.button == sf::Mouse::Button::Left && dragStart_.has_value())
    {
        const Vec2 start = renderer_.pixelToWorld(*dragStart_);
        const Vec2 end   = renderer_.pixelToWorld(window_.mapPixelToCoords(release.position));

        if (length(end - start) < kDragThreshold)   // обычный клик
        {
            selected_.clear();
            if (const auto id = world_.objectAt(end))
                selected_.push_back(*id);
        }
        else                                        // рамка
        {
            selected_ = world_.objectsIn(start, end);
        }
        dragStart_.reset();
    }
}


void Game::update(float dt)
{
    world_.update(dt);
    std::erase_if(selected_, [this](const ObjectId id) { return world_.find(id) == nullptr; });
    if (const Player* p = world_.player(playerId_))
        window_.setTitle("RTS   crystals: " + std::to_string(p->crystals()));
}

void Game::render()
{
    window_.clear();
    renderer_.draw(window_, world_, selected_);
    if (dragStart_.has_value())
    {
        renderer_.drawSelectionBox(window_, *dragStart_,
            window_.mapPixelToCoords(sf::Mouse::getPosition(window_)));
    }
    window_.display();
}
