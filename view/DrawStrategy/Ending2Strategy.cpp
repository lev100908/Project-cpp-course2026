#include "Ending2Strategy.h"

void Ending2Strategy::draw(sf::RenderWindow& window, const DrawingContext&) const
{
    const float cx = static_cast<float>(Config::WINDOW_WIDTH) / 2.f;
    const float cy = static_cast<float>(Config::WINDOW_HEIGHT) / 2.f;
    drawPixelText(window, "THANK YOU", cx, cy - 65.f, 10.f, toSfColor(Config::CYAN));
    drawPixelText(window, "GOODBYE", cx, cy - 15.f, 5.f, toSfColor(Config::BLUE));
    drawPixelText(window, "PRESS ENTER", cx, cy + 75.f, 4.f, toSfColor(Config::Grey));
}
