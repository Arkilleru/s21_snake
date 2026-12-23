#include "finite_state_machine.h"

namespace s21 {

FiniteStateMachine::FiniteStateMachine() : current_state_(GameState::kInitial) {
    InitTransitionTable();
}

void FiniteStateMachine::InitTransitionTable() {
    // Переходы из начального состояния
    transition_table_[GameState::kInitial][GameEvent::kStart] = GameState::kRunning;

    // Переходы из состояния "Игра запущена"
    transition_table_[GameState::kRunning][GameEvent::kPause] = GameState::kPaused;
    transition_table_[GameState::kRunning][GameEvent::kTerminate] = GameState::kGameOver;
    transition_table_[GameState::kRunning][GameEvent::kCollision] = GameState::kGameOver;
    transition_table_[GameState::kRunning][GameEvent::kVictory] = GameState::kWin;

    // Переходы из состояния "Пауза"
    transition_table_[GameState::kPaused][GameEvent::kResume] = GameState::kRunning;
    transition_table_[GameState::kPaused][GameEvent::kTerminate] = GameState::kGameOver;

    // Переходы из состояния "Игра окончена"
    transition_table_[GameState::kGameOver][GameEvent::kStart] = GameState::kRunning;

    // Переходы из состояния "Победа"
    transition_table_[GameState::kWin][GameEvent::kStart] = GameState::kRunning;
}

void FiniteStateMachine::RegisterState(GameState state, StateHandler handler) {
    state_handlers_[state] = handler;
}

bool FiniteStateMachine::Transition(GameEvent event) {
    // Проверяем существование перехода
    auto state_it = transition_table_.find(current_state_);
    if (state_it != transition_table_.end()) {
        auto event_it = state_it->second.find(event);
        if (event_it != state_it->second.end()) {
            current_state_ = event_it->second;
            return true;
        }
    }
    return false;
}

void FiniteStateMachine::Update() const {
    auto it = state_handlers_.find(current_state_);
    if (it != state_handlers_.end()) {
        it->second();
    }
}

GameState FiniteStateMachine::GetCurrentState() const {
    return current_state_;
}

}  // namespace s21
