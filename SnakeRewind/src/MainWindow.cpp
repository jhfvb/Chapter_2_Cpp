#include "MainWindow.h"
#include <QMessageBox>

namespace SnakeGame {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("🐍 Snake Rewind - 贪吃蛇游戏");
    setMinimumSize(900, 600);
    resize(1000, 650);

    // 设置窗口图标（如果有的话）
    // setWindowIcon(QIcon(":/icons/snake.png"));

    // 设置整体样式
    setStyleSheet(R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #2c3e50, stop:1 #34495e);
        }
        QLabel {
            color: #ecf0f1;
            font-size: 14px;
            font-weight: bold;
        }
        QLabel#titleLabel {
            color: #f39c12;
            font-size: 24px;
            font-weight: bold;
            margin: 10px;
        }
        QPushButton {
            background-color: #3498db;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 5px;
            font-size: 14px;
            font-weight: bold;
            min-width: 120px;
        }
        QPushButton:hover {
            background-color: #2980b9;
        }
        QPushButton:pressed {
            background-color: #21618c;
        }
        QTextEdit {
            background-color: #34495e;
            color: #ecf0f1;
            border: 1px solid #7f8c8d;
            border-radius: 5px;
            font-size: 12px;
        }
    )");

    QWidget* centralWidget = new QWidget;
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // 左侧游戏区域
    gameWidget = std::make_unique<GameWidget>();
    gameWidget->setStyleSheet(R"(
        GameWidget {
            border: 3px solid #f39c12;
            border-radius: 10px;
            background-color: #2c3e50;
        }
    )");
    mainLayout->addWidget(gameWidget.get(), 3);

    // 右侧侧边栏
    QWidget* sidebar = new QWidget;
    sidebar->setFixedWidth(250);
    sidebar->setStyleSheet(R"(
        QWidget {
            background-color: #34495e;
            border-radius: 10px;
            border: 2px solid #7f8c8d;
        }
    )");
    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setSpacing(15);
    sidebarLayout->setContentsMargins(15, 15, 15, 15);

    QLabel* titleLabel = new QLabel("🐍 Snake Rewind");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(titleLabel);

    // 分数显示区域
    QWidget* scoreWidget = new QWidget;
    scoreWidget->setStyleSheet(R"(
        QWidget {
            background-color: #2c3e50;
            border-radius: 8px;
            padding: 10px;
        }
    )");
    QVBoxLayout* scoreLayout = new QVBoxLayout(scoreWidget);
    QLabel* scoreTitleLabel = new QLabel("当前分数");
    scoreTitleLabel->setAlignment(Qt::AlignCenter);
    scoreLayout->addWidget(scoreTitleLabel);

    scoreLabel = new QLabel("0");
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setStyleSheet("font-size: 36px; color: #f39c12; font-weight: bold;");
    scoreLayout->addWidget(scoreLabel);

    sidebarLayout->addWidget(scoreWidget);

    // 游戏规则
    QLabel* rulesTitleLabel = new QLabel("🎮 游戏规则");
    rulesTitleLabel->setStyleSheet("color: #ecf0f1; font-size: 16px; font-weight: bold; margin-top: 10px;");
    sidebarLayout->addWidget(rulesTitleLabel);

    rulesText = new QTextEdit;
    rulesText->setPlainText("🎯 使用方向键或WASD控制蛇移动\n🍎 吃到红色食物增长身体\n💥 撞墙或撞自己游戏结束\n🏆 目标是获得最高分数\n⏸️ 按空格键暂停游戏");
    rulesText->setReadOnly(true);
    rulesText->setMaximumHeight(120);
    sidebarLayout->addWidget(rulesText);

    // 控制按钮
    QWidget* buttonWidget = new QWidget;
    QVBoxLayout* buttonLayout = new QVBoxLayout(buttonWidget);
    buttonLayout->setSpacing(10);

    restartButton = new QPushButton("🔄 重新开始");
    buttonLayout->addWidget(restartButton);

    pauseButton = new QPushButton("⏸️ 暂停/继续");
    buttonLayout->addWidget(pauseButton);

    sidebarLayout->addWidget(buttonWidget);

    // 添加一些空白空间
    sidebarLayout->addStretch();

    // 版本信息
    QLabel* versionLabel = new QLabel("版本 1.0.0");
    versionLabel->setStyleSheet("color: #7f8c8d; font-size: 10px;");
    versionLabel->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(versionLabel);

    mainLayout->addWidget(sidebar, 1);

    // 连接信号
    connect(gameWidget.get(), &GameWidget::gameOver, this, &MainWindow::onGameOver);
    connect(gameWidget.get(), &GameWidget::scoreChanged, this, &MainWindow::onScoreChanged);
    connect(restartButton, &QPushButton::clicked, this, &MainWindow::onRestartClicked);
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
}

void MainWindow::onGameOver(int score) {
    QMessageBox::information(this, "游戏结束", QString("游戏结束！您的分数是: %1").arg(score));
}

void MainWindow::onScoreChanged(int score) {
    scoreLabel->setText(QString("分数: %1").arg(score));
}

void MainWindow::onRestartClicked() {
    gameWidget->resetGame();
}

void MainWindow::onPauseClicked() {
    gameWidget->pauseGame();
    pauseButton->setText(gameWidget->isPaused() ? "继续" : "暂停");
}

} // namespace SnakeGame