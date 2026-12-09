#pragma once

#include "../model/MainModel.h"
#include "../view/MainView.h"
#include <SFML/System/Clock.hpp>
#include <memory>

class Controller
{
private:
    enum class GameState
    {
        Opening,
        Playing,
        GameOver,
        Goodbye
    };

    MainModel& model_;
    MainView& view_;
    GameState state_;
    sf::Clock fall_clock_;

    void setState(GameState new_state);
    void handleEvents();
    void handleKeyPressed(sf::Keyboard::Key key);
    void update();

public:
    Controller(MainModel& model, MainView& view);
    void run();
};
