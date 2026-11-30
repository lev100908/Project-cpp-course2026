#include "MainView.h"
#include <utility>

MainView::MainView()
    : window_(sf::VideoMode({Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT}),
              "Tetris", sf::Style::Titlebar | sf::Style::Close)
{
    window_.setFramerateLimit(120);
}

void MainView::setDrawingStrategy(std::unique_ptr<BaseDrawingStrategy> strategy)
{
    drawing_strategy_ = std::move(strategy);
}

void MainView::draw(const Config::DisplayBoard& board, int score)
{
    window_.clear(sf::Color(12, 15, 22));
    if (drawing_strategy_)
    {
        const DrawingContext context{board, score};
        drawing_strategy_->draw(window_, context);
    }
    window_.display();
}

bool MainView::isOpen() const { return window_.isOpen(); }
bool MainView::pollEvent(sf::Event& event)
{
    if (auto e = window_.pollEvent())
    {
        event = *e;
        return true;
    }
    return false;
}
void MainView::close() { window_.close(); }
