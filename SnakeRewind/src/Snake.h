#ifndef SNAKE_H
#define SNAKE_H

#include <QPoint>
#include <QList>
#include <memory>

namespace SnakeGame {

enum class Direction { Up, Down, Left, Right };

class Snake {
public:
    Snake();
    void move();
    void grow();
    void setDirection(Direction dir);
    Direction getDirection() const;
    const QList<QPoint>& getBody() const;
    QPoint getHead() const;
    bool checkSelfCollision() const;

private:
    QList<QPoint> body;
    Direction direction;
};

} // namespace SnakeGame

#endif // SNAKE_H