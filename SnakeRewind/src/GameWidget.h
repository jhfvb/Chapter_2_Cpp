#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QTimer>
#include <QKeyEvent>
#include <memory>
#include "Snake.h"
#include "Food.h"

namespace SnakeGame {

class GameWidget : public QWidget {
    Q_OBJECT

public:
    GameWidget(QWidget* parent = nullptr);
    void startGame();
    void pauseGame();
    void resetGame();
    int getScore() const;
    bool isPaused() const;

signals:
    void gameOver(int score);
    void scoreChanged(int score);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void updateGame();

private:
    void checkCollisions();

    std::unique_ptr<Snake> snake;
    std::unique_ptr<Food> food;
    QTimer* timer;
    bool paused;
    int score;
    const int cellSize = 20;
    const int gameWidth = 30; // 30 cells
    const int gameHeight = 20; // 20 cells
};

} // namespace SnakeGame

#endif // GAMEWIDGET_H