#ifndef S21_SNAKE_GAME_H_
#define S21_SNAKE_GAME_H_

#include <array>
#include <random>

#include "finite_state_machine.h"
#include "game_objects.h"

namespace s21 {

// Перечисление действий пользователя (согласно спецификации)
typedef enum {
    Start,
    Pause,
    Terminate,
    Left,
    Right,
    Up,
    Down,
    Action
} UserAction_t;

// Структура с информацией об игре
typedef struct {
    int **field;  // Игровое поле
    int **next;   // Следующая фигура (не используется в змейке)
    int score;    // Текущий счет
    int high_score;  // Рекорд
    int level;    // Уровень
    int speed;    // Скорость
    int pause;    // Флаг паузы
} GameInfo_t;

class SnakeGame {
public:
    // Константы игры
    static constexpr int kFieldWidth = 10;
    static constexpr int kFieldHeight = 20;
    static constexpr int kWinLength = 200;
    static constexpr int kInitialSpeed = 500;  // мс
    static constexpr int kSpeedFactor = 50;    // мс
    static constexpr int kMaxLevel = 10;
    static constexpr int kPointsPerLevel = 5;

    SnakeGame();
    ~SnakeGame();

    SnakeGame(const SnakeGame&) = delete;
    SnakeGame& operator=(const SnakeGame&) = delete;
    SnakeGame(SnakeGame&&) = delete;
    SnakeGame& operator=(SnakeGame&&) = delete;

    // Обработка пользовательского ввода
    void UserInput(UserAction_t action, bool hold);

    // Чтение состояния игры. Указатели принадлежат игре и действительны до её уничтожения.
    GameInfo_t UpdateCurrentState() const;

    // Получение текущего состояния игры
    GameState GetState() const;

    // Сброс игры
    void Reset();

    // Обновление игры (вызывается по таймеру)
    void Update();

    // Получение текущего счета
    int GetScore() const;

    // Получение рекорда
    int GetHighScore() const;

    // Получение текущего уровня
    int GetLevel() const;

    // Получение текущей скорости
    int GetSpeed() const;

private:
    static constexpr int kNextSize = 4;

    // Конечный автомат
    FiniteStateMachine fsm_;

    // Змейка
    Snake snake_;

    // Яблоко
    Point apple_;

    // Формат BrickGame требует изменяемые указатели даже при чтении состояния.
    mutable std::array<std::array<int, kFieldWidth>, kFieldHeight> field_{};
    mutable std::array<std::array<int, kNextSize>, kNextSize> next_{};
    mutable std::array<int*, kFieldHeight> field_rows_{};
    mutable std::array<int*, kNextSize> next_rows_{};

    // Счет и рекорд
    int score_;
    int high_score_;

    // Уровень и скорость
    int level_;
    int speed_;

    // Генератор случайных чисел
    std::mt19937 rng_;

    // Флаг ускорения
    bool speed_up_;

    // Обновление игрового поля
    void UpdateField();

    // Создание нового яблока
    void SpawnApple();

    // Обработчики состояний
    void HandleInitialState();
    void HandleRunningState();
    void HandlePausedState();
    void HandleGameOverState();
    void HandleWinState();

    // Загрузка рекорда из файла
    void LoadHighScore();

    // Сохранение рекорда в файл
    void SaveHighScore();

    // Обновление уровня и скорости
    void UpdateLevelAndSpeed();
};

}  // namespace s21

#endif
