#ifndef S21_GAME_CONTROLLER_H_
#define S21_GAME_CONTROLLER_H_

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>

#include <optional>

#include "../models/game_model.h"

namespace s21 {

class GameController : public QObject {
    Q_OBJECT

public:
    explicit GameController(GameModel* model, QObject* parent = nullptr);

    // Методы управления игрой
    void StartGame();
    void TogglePause();
    void TerminateGame();

    // Обработка клавиш
    void HandleKeyPress(int key);
    void HandleKeyRelease(int key);

private slots:
    // Обновление игры
    void UpdateGame();

private:
    // Модель игры
    GameModel* model_;

    // Таймер
    QTimer* game_timer_;

    // Таймер для отслеживания времени последнего обновления игровой логики
    QElapsedTimer last_update_time_;

    // Флаг для отслеживания изменения направления между обновлениями
    bool direction_changed_;

    // Преобразование кода клавиши в действие
    std::optional<UserAction_t> KeyToAction(int key);

    // Обновление интервала таймера
    void UpdateTimer();


    // Флаг для отслеживания изменения направления между обновлениями
};

}  // namespace s21

#endif  // S21_GAME_CONTROLLER_H_
