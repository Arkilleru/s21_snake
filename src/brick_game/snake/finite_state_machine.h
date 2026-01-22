#ifndef S21_FINITE_STATE_MACHINE_H_
#define S21_FINITE_STATE_MACHINE_H_

#include <functional>
#include <map>
#include <string>

namespace s21 {

// Состояния игры
enum class GameState {
    kInitial,
    kRunning,
    kPaused,
    kGameOver,
    kWin
};

// Переходы между состояниями
enum class GameEvent {
    kStart,
    kPause,
    kResume,
    kTerminate,
    kCollision,
    kVictory
};

class FiniteStateMachine {
public:
    using StateHandler = std::function<void()>;

    FiniteStateMachine();
    ~FiniteStateMachine() = default;

    // Регистрация обработчика для состояния
    void RegisterState(GameState state, StateHandler handler);

    // Выполнение перехода по событию
    bool Transition(GameEvent event);

    // Выполнение обработчика текущего состояния
    void Update() const;

    // Получение текущего состояния
    GameState GetCurrentState() const;

private:
    // Текущее состояние
    GameState current_state_;

    // Карта обработчиков состояний
    std::map<GameState, StateHandler> state_handlers_;

    // Таблица переходов: [текущее состояние][событие] -> новое состояние
    std::map<GameState, std::map<GameEvent, GameState>> transition_table_;

    // Инициализация таблицы переходов
    void InitTransitionTable();
};

}  // namespace s21

#endif
