#ifndef FOOD_H
#define FOOD_H

#include <QPoint>
#include <random>

namespace SnakeGame {

class Food {
public:
    Food(int width, int height);
    void generate();
    QPoint getPosition() const;

private:
    QPoint position;
    int gameWidth;
    int gameHeight;
    std::mt19937 gen;
};

} // namespace SnakeGame

#endif // FOOD_H