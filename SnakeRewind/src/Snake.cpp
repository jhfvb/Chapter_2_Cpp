#include "Snake.h"

namespace SnakeGame {

Snake::Snake() : direction(Direction::Right) {
    body.append(QPoint(10, 10)); // 初始位置
}

void Snake::move() {
    QPoint head = getHead();
    switch (direction) {
    case Direction::Up:
        head.setY(head.y() - 1);
        break;
    case Direction::Down:
        head.setY(head.y() + 1);
        break;
    case Direction::Left:
        head.setX(head.x() - 1);
        break;
    case Direction::Right:
        head.setX(head.x() + 1);
        break;
    }
    body.prepend(head);
    body.removeLast();
}

void Snake::grow() {
    body.append(body.last());
}

void Snake::setDirection(Direction dir) {
    // 防止反向移动
    if ((direction == Direction::Up && dir != Direction::Down) ||
        (direction == Direction::Down && dir != Direction::Up) ||
        (direction == Direction::Left && dir != Direction::Right) ||
        (direction == Direction::Right && dir != Direction::Left)) {
        direction = dir;
    }
}

Direction Snake::getDirection() const {
    return direction;
}

const QList<QPoint>& Snake::getBody() const {
    return body;
}

QPoint Snake::getHead() const {
    return body.first();
}

bool Snake::checkSelfCollision() const {
    QPoint head = getHead();
    for (int i = 1; i < body.size(); ++i) {
        if (head == body[i]) {
            return true;
        }
    }
    return false;
}

} // namespace SnakeGame