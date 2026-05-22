#include "Food.h"

namespace SnakeGame {

Food::Food(int width, int height) : gameWidth(width), gameHeight(height), gen(std::random_device{}()) {
    generate();
}

void Food::generate() {
    std::uniform_int_distribution<> disX(0, gameWidth - 1);
    std::uniform_int_distribution<> disY(0, gameHeight - 1);
    position = QPoint(disX(gen), disY(gen));
}

QPoint Food::getPosition() const {
    return position;
}

} // namespace SnakeGame