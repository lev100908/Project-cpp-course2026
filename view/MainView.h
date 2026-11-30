#pragma once

#include "DrawingStrategy.h"

class MainView
{
private:
    sf::RenderWindow window_;
    std::unique_ptr<BaseDrawingStrategy> drawing_strategy_;

public:
    MainView();

    void setDrawingStrategy(std::unique_ptr<BaseDrawingStrategy> strategy);
    void draw(const Config::DisplayBoard& board, int score);

    bool isOpen() const;
    bool pollEvent(sf::Event& event);
    void close();
};

using View = MainView;