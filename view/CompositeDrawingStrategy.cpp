#include "CompositeDrawingStrategy.h"
#include <utility>

void CompositeDrawingStrategy::add(std::unique_ptr<BaseDrawingStrategy> strategy)
{
    if (strategy) strategies_.push_back(std::move(strategy));
}

void CompositeDrawingStrategy::draw(sf::RenderWindow& window, const DrawingContext& context) const
{
    for (const auto& strategy : strategies_)
        strategy->draw(window, context);
}
