#include "Controller.h"
#include "config/config.h"
#include "view/CompositeDrawingStrategy.h"
#include "view/DrawStrategy/BoardStrategy.h"
#include "view/DrawStrategy/Ending1Strategy.h"
#include "view/DrawStrategy/Ending2Strategy.h"
#include "view/DrawStrategy/OpeningStrategy.h"
#include "view/DrawStrategy/ScoreStrategy.h"

Controller::Controller(MainModel& model, MainView& view)
    : model_(model), view_(view), state_(GameState::Opening)
{
    setState(GameState::Opening);
}

void Controller::setState(GameState new_state)
{
    state_ = new_state;

    switch (state_)
    {
    case GameState::Opening:
        view_.setDrawingStrategy(std::make_unique<OpeningStrategy>());
        break;

    case GameState::Playing:
    {
        auto composite = std::make_unique<CompositeDrawingStrategy>();
        composite->add(std::make_unique<BoardStrategy>());
        composite->add(std::make_unique<ScoreStrategy>());
        view_.setDrawingStrategy(std::move(composite));
        fall_clock_.restart();
        break;
    }

    case GameState::GameOver:
        view_.setDrawingStrategy(std::make_unique<Ending1Strategy>());
        break;

    case GameState::Goodbye:
        view_.setDrawingStrategy(std::make_unique<Ending2Strategy>());
        break;
    }
}

void Controller::handleEvents()
{
    sf::Event event{};
    while (view_.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            view_.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            handleKeyPressed(event.key.code);
        }
    }
}

void Controller::handleKeyPressed(sf::Keyboard::Key key)
{
    switch (state_)
    {
    case GameState::Opening:
        if (key == sf::Keyboard::Enter)
        {
            setState(GameState::Playing);
        }
        else if (key == sf::Keyboard::Escape)
        {
            setState(GameState::Goodbye);
        }
        break;

    case GameState::Playing:
        if (key == sf::Keyboard::Left || key == sf::Keyboard::A)
        {
            model_.moveLeft();
        }
        else if (key == sf::Keyboard::Right || key == sf::Keyboard::D)
        {
            model_.moveRight();
        }
        else if (key == sf::Keyboard::Up || key == sf::Keyboard::W)
        {
            model_.rotate();
        }
        else if (key == sf::Keyboard::Down || key == sf::Keyboard::S || key == sf::Keyboard::Space)
        {
            model_.moveFastDown();
        }
        else if (key == sf::Keyboard::Escape)
        {
            setState(GameState::Goodbye);
        }
        break;

    case GameState::GameOver:
        if (key == sf::Keyboard::Enter)
        {
            setState(GameState::Goodbye);
        }
        break;

    case GameState::Goodbye:
        if (key == sf::Keyboard::Enter || key == sf::Keyboard::Escape)
        {
            view_.close();
        }
        break;
    }
}

void Controller::update()
{
    if (state_ != GameState::Playing)
    {
        return;
    }

    if (fall_clock_.getElapsedTime().asSeconds() >= Config::FALL_INTERVAL_SECONDS)
    {
        model_.update();
        fall_clock_.restart();

        if (model_.isGameOver())
        {
            setState(GameState::GameOver);
        }
    }
}

void Controller::run()
{
    while (view_.isOpen())
    {
        handleEvents();
        update();
        view_.draw(model_.getDisplayBoard(), model_.score());
    }
}
