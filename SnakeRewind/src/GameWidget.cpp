#include "GameWidget.h"
#include <QMessageBox>

namespace SnakeGame {

GameWidget::GameWidget(QWidget* parent) : QWidget(parent), paused(false), score(0) {
    setFixedSize(gameWidth * cellSize, gameHeight * cellSize);
    setFocusPolicy(Qt::StrongFocus);
    snake = std::make_unique<Snake>();
    food = std::make_unique<Food>(gameWidth, gameHeight);
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GameWidget::updateGame);
    startGame();
}

void GameWidget::startGame() {
    paused = false;
    timer->start(200); // 200ms per move
}

void GameWidget::pauseGame() {
    paused = !paused;
    if (paused) {
        timer->stop();
    } else {
        timer->start();
    }
}

void GameWidget::resetGame() {
    snake = std::make_unique<Snake>();
    food = std::make_unique<Food>(gameWidth, gameHeight);
    score = 0;
    paused = false;
    timer->start(200);
    emit scoreChanged(score);
    update();
}

int GameWidget::getScore() const {
    return score;
}

bool GameWidget::isPaused() const {
    return paused;
}

void GameWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);

    // 绘制网格背景
    painter.fillRect(rect(), QColor(40, 44, 52)); // 深灰色背景

    // 绘制网格线
    painter.setPen(QColor(60, 64, 72));
    for (int x = 0; x <= gameWidth; ++x) {
        painter.drawLine(x * cellSize, 0, x * cellSize, gameHeight * cellSize);
    }
    for (int y = 0; y <= gameHeight; ++y) {
        painter.drawLine(0, y * cellSize, gameWidth * cellSize, y * cellSize);
    }

    // 绘制蛇身
    painter.setBrush(QColor(46, 204, 113)); // 绿色
    painter.setPen(Qt::NoPen);
    for (size_t i = 0; i < snake->getBody().size(); ++i) {
        const QPoint& p = snake->getBody()[i];
        if (i == 0) {
            // 蛇头用不同颜色
            painter.setBrush(QColor(39, 174, 96));
        } else {
            painter.setBrush(QColor(46, 204, 113));
        }
        painter.drawRoundedRect(p.x() * cellSize + 1, p.y() * cellSize + 1,
                               cellSize - 2, cellSize - 2, 3, 3);
    }

    // 绘制食物
    painter.setBrush(QColor(231, 76, 60)); // 红色
    QPoint foodPos = food->getPosition();
    painter.drawEllipse(foodPos.x() * cellSize + 2, foodPos.y() * cellSize + 2,
                       cellSize - 4, cellSize - 4);

    // 如果暂停，显示暂停文字
    if (paused) {
        painter.setPen(QColor(255, 255, 255));
        painter.setFont(QFont("Arial", 24, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, "游戏暂停\n按空格键继续");
    }
}

void GameWidget::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        snake->setDirection(Direction::Up);
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        snake->setDirection(Direction::Down);
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        snake->setDirection(Direction::Left);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        snake->setDirection(Direction::Right);
        break;
    case Qt::Key_Space:
        pauseGame();
        break;
    }
}

void GameWidget::updateGame() {
    if (paused) return;

    snake->move();
    checkCollisions();

    QPoint head = snake->getHead();
    if (head == food->getPosition()) {
        snake->grow();
        food->generate();
        score++;
        emit scoreChanged(score);
    }

    update();
}

void GameWidget::checkCollisions() {
    QPoint head = snake->getHead();

    // 撞墙
    if (head.x() < 0 || head.x() >= gameWidth || head.y() < 0 || head.y() >= gameHeight) {
        emit gameOver(score);
        timer->stop();
        return;
    }

    // 撞自己
    if (snake->checkSelfCollision()) {
        emit gameOver(score);
        timer->stop();
        return;
    }
}

} // namespace SnakeGame