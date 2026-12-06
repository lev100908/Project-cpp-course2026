#pragma once
#include "DrawingStrategy.h"
#include <memory>
#include <vector>

class CompositeDrawingStrategy final : public BaseDrawingStrategy
{
private:
    std::vector<std::unique_ptr<BaseDrawingStrategy>> strategies_;
public:
    void add(std::unique_ptr<BaseDrawingStrategy> strategy);
    void draw(sf::RenderWindow& window, const DrawingContext& context) const override;
};
