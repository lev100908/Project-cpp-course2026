#include "Ending1Strategy.h"
#include <string>

void Ending1Strategy::draw(sf::RenderWindow& window, const DrawingContext& context) const
{
    sf::RectangleShape overlay({static_cast<float>(Config::WINDOW_WIDTH),
                                static_cast<float>(Config::WINDOW_HEIGHT)});
    overlay.setFillColor({75, 8, 18, 245});
    window.draw(overlay);

    const float cx = static_cast<float>(Config::WINDOW_WIDTH) / 2.f;
    const float cy = static_cast<float>(Config::WINDOW_HEIGHT) / 2.f;
    drawPixelText(window, "GAME OVER", cx, cy - 85.f, 10.f, toSfColor(Config::RED));
    drawPixelText(window, "SCORE", cx, cy, 8.f, toSfColor(Config::YELLOW));
    drawPixelText(window, std::to_string(context.score < 0 ? 0 : context.score),
                  cx, cy + 42.f, 5.f, toSfColor(Config::WHITE));
    drawPixelText(window, "ENTER TO EXIT", cx, cy + 100.f, 4.f, toSfColor(Config::Grey));
}
