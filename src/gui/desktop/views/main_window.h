#ifndef S21_MAIN_WINDOW_H_
#define S21_MAIN_WINDOW_H_

#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSoundEffect>
#include <QStackedWidget>

#include "../controllers/game_controller.h"
#include "../models/game_model.h"
#include "game_field_widget.h"
#include "splash_screen.h"

namespace s21 {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    // Обработка нажатий клавиш
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

private slots:
    // Слоты для обновления информации
    void UpdateScore(int score);
    void UpdateHighScore(int high_score);
    void UpdateLevel(int level);
    void UpdateGameState();

    // Слот для перехода от заставки к игре
    void StartGame();

private:
    // Модель и контроллер
    GameModel* model_;
    GameController* controller_;

    // Стек виджетов для переключения между заставкой и игрой
    QStackedWidget* stacked_widget_;

    // Заставка
    SplashScreen* splash_screen_;

    // Виджет игры
    QWidget* game_widget_;

    // Виджеты интерфейса
    GameFieldWidget* game_field_;
    QWidget* central_widget_;
    QHBoxLayout* main_layout_;
    QVBoxLayout* info_layout_;

    // Информационные метки
    QLabel* score_label_;
    QLabel* high_score_label_;
    QLabel* level_label_;
    QLabel* state_label_;

    // Кнопки управления
    QPushButton* start_button_;
    QPushButton* pause_button_;

    // Звуковые эффекты
    QSoundEffect* game_over_sound_;
    QSoundEffect* eat_sound_;

    // Инициализация интерфейса
    void InitUI();
    void InitConnections();
    void InitSounds();
};

}  // namespace s21

#endif  // S21_MAIN_WINDOW_H_
