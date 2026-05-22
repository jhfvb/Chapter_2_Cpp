#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <memory>
#include "GameWidget.h"

namespace SnakeGame {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void onGameOver(int score);
    void onScoreChanged(int score);
    void onRestartClicked();
    void onPauseClicked();

private:
    std::unique_ptr<GameWidget> gameWidget;
    QLabel* scoreLabel;
    QPushButton* restartButton;
    QPushButton* pauseButton;
    QTextEdit* rulesText;
};

} // namespace SnakeGame

#endif // MAINWINDOW_H