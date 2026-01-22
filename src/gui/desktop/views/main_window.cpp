#include "main_window.h"

#include <QKeyEvent>
#include <QApplication>
#include <QScreen>
#include <QStyle>

namespace s21 {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    // Создаем модель и контроллер
    model_ = new GameModel(this);
    controller_ = new GameController(model_, this);

    // Инициализация интерфейса
    InitUI();
    InitConnections();
    InitSounds();

    // Устанавливаем фокус на окно
    setFocusPolicy(Qt::StrongFocus);
}

MainWindow::~MainWindow() {
}

void MainWindow::InitUI() {
    // Создаем центральный виджет
    central_widget_ = new QWidget(this);
    setCentralWidget(central_widget_);

    // Создаем стек виджетов
    stacked_widget_ = new QStackedWidget(central_widget_);

    // Создаем заставку
    splash_screen_ = new SplashScreen(this);

    // Создаем виджет игры
    game_widget_ = new QWidget(this);

    // Создаем главный layout для игры
    main_layout_ = new QHBoxLayout(game_widget_);

    // Устанавливаем темный фон для игры
    game_widget_->setStyleSheet("background-color: #1A1A2E;");

    // Создаем игровое поле
    game_field_ = new GameFieldWidget(model_, this);
    main_layout_->addWidget(game_field_);

    // Создаем layout для информации
    info_layout_ = new QVBoxLayout();
    main_layout_->addLayout(info_layout_);

    // Информационные метки
    score_label_ = new QLabel("Score: 0", this);
    score_label_->setStyleSheet("font-size: 18px; color: #64FFDA; font-weight: bold;");

    high_score_label_ = new QLabel("High Score: 0", this);
    high_score_label_->setStyleSheet("font-size: 18px; color: #FFD740; font-weight: bold;");

    level_label_ = new QLabel("Level: 1", this);
    level_label_->setStyleSheet("font-size: 18px; color: #FF4081; font-weight: bold;");

    state_label_ = new QLabel("Press Start", this);
    state_label_->setStyleSheet("font-size: 22px; color: white; font-weight: bold;");

    // Кнопки управления с улучшенным стилем
    start_button_ = new QPushButton("Start", this);
    start_button_->setStyleSheet(
        "QPushButton {"
        "  background-color: #4CAF50;"
        "  color: white;"
        "  font-size: 16px;"
        "  padding: 10px;"
        "  border-radius: 5px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #367d39;"
        "}");

    pause_button_ = new QPushButton("Pause", this);
    pause_button_->setStyleSheet(
        "QPushButton {"
        "  background-color: #2196F3;"
        "  color: white;"
        "  font-size: 16px;"
        "  padding: 10px;"
        "  border-radius: 5px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #0b7dda;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #0a69b7;"
        "}");

    // Добавляем элементы в info_layout
    info_layout_->addWidget(state_label_);
    info_layout_->addWidget(score_label_);
    info_layout_->addWidget(high_score_label_);
    info_layout_->addWidget(level_label_);
    info_layout_->addStretch();
    info_layout_->addWidget(start_button_);
    info_layout_->addWidget(pause_button_);

    // Добавляем виджеты в стек
    stacked_widget_->addWidget(splash_screen_);
    stacked_widget_->addWidget(game_widget_);

    // Устанавливаем стек виджетов как центральный виджет
    QVBoxLayout* central_layout = new QVBoxLayout(central_widget_);
    central_layout->setContentsMargins(0, 0, 0, 0);
    central_layout->addWidget(stacked_widget_);

    // Показываем заставку
    stacked_widget_->setCurrentWidget(splash_screen_);

    // Настройка размеров окна
    setMinimumSize(800, 600);
    resize(800, 600);
    setWindowTitle("Snake Game - BrickGame v2.0");

    // Центрируем окно на экране
    QScreen* screen = QApplication::primaryScreen();
    setGeometry(
        QStyle::alignedRect(
            Qt::LeftToRight,
            Qt::AlignCenter,
            size(),
            screen->geometry()));
}

void MainWindow::InitConnections() {
    // Подключаем сигналы модели к слотам
    connect(model_, &GameModel::ScoreChanged, this, &MainWindow::UpdateScore);
    connect(model_, &GameModel::HighScoreChanged, this, &MainWindow::UpdateHighScore);
    connect(model_, &GameModel::LevelChanged, this, &MainWindow::UpdateLevel);
    connect(model_, &GameModel::GameStateChanged, this, &MainWindow::UpdateGameState);

    // Подключаем кнопки
    connect(start_button_, &QPushButton::clicked, controller_, &GameController::StartGame);
    connect(pause_button_, &QPushButton::clicked, controller_, &GameController::TogglePause);

    // Подключаем заставку
    connect(splash_screen_, &SplashScreen::StartGameRequested, this, &MainWindow::StartGame);

    // Обновляем начальное состояние
    UpdateScore(model_->GetScore());
    UpdateHighScore(model_->GetHighScore());
    UpdateLevel(model_->GetLevel());
    UpdateGameState();
}

void MainWindow::InitSounds() {
    // Инициализируем звуковые эффекты
    game_over_sound_ = new QSoundEffect(this);
    game_over_sound_->setSource(QUrl("qrc:/sounds/game_over.wav"));
    game_over_sound_->setVolume(0.8f);

    eat_sound_ = new QSoundEffect(this);
    eat_sound_->setSource(QUrl("qrc:/sounds/eat.wav"));
    eat_sound_->setVolume(0.5f);
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    // Передаем события клавиш только если активен игровой виджет
    if (stacked_widget_->currentWidget() == game_widget_) {
        controller_->HandleKeyPress(event->key());
    }
    event->accept();
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
    // Передаем события клавиш только если активен игровой виджет
    if (stacked_widget_->currentWidget() == game_widget_) {
        controller_->HandleKeyRelease(event->key());
    }
    event->accept();
}

void MainWindow::UpdateScore(int score) {
    score_label_->setText(QString("Score: %1").arg(score));

    // Воспроизводим звук при изменении счета (съедании яблока)
    static int prev_score = 0;
    if (score > prev_score) {
        eat_sound_->play();
    }
    prev_score = score;
}

void MainWindow::UpdateHighScore(int high_score) {
    high_score_label_->setText(QString("High Score: %1").arg(high_score));
}

void MainWindow::UpdateLevel(int level) {
    level_label_->setText(QString("Level: %1").arg(level));
}

void MainWindow::UpdateGameState() {
    QString state_text;

    if (model_->IsInitial()) {
        state_text = "Press Start";
    } else if (model_->IsRunning()) {
        state_text = "Game Running";
    } else if (model_->IsPaused()) {
        state_text = "Game Paused";
    } else if (model_->IsGameOver()) {
        state_text = "Game Over";
        game_over_sound_->play();  // Воспроизводим звук при проигрыше
    } else if (model_->IsWin()) {
        state_text = "You Win!";
    }

    state_label_->setText(state_text);
}

void MainWindow::StartGame() {
    // Переключаемся на игровой виджет
    stacked_widget_->setCurrentWidget(game_widget_);

    // Устанавливаем фокус на игровой виджет
    game_widget_->setFocus();
}

}  // namespace s21
