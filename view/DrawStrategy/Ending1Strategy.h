#pragma once
#include "../DrawingStrategy.h"

class Ending1Strategy final : public BaseDrawingStrategy
{
public:
    void draw(sf::RenderWindow& window, const DrawingContext& context) const override;
};
