#include <gtest/gtest.h>

#include "../src/brick_game/snake/finite_state_machine.h"

namespace s21 {
namespace {

// Тест для конечного автомата
class FiniteStateMachineTest : public ::testing::Test {
protected:
    FiniteStateMachine fsm;
    bool state_called[5] = {false, false, false, false, false};

    void SetUp() override {
        // Регистрируем обработчики состояний
        fsm.RegisterState(GameState::kInitial, [this]() { state_called[0] = true; });
        fsm.RegisterState(GameState::kRunning, [this]() { state_called[1] = true; });
        fsm.RegisterState(GameState::kPaused, [this]() { state_called[2] = true; });
        fsm.RegisterState(GameState::kGameOver, [this]() { state_called[3] = true; });
        fsm.RegisterState(GameState::kWin, [this]() { state_called[4] = true; });
    }
};

// Тест начального состояния
TEST_F(FiniteStateMachineTest, InitialState) {
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kInitial);

    fsm.Update();
    EXPECT_TRUE(state_called[0]);  // Должен вызваться обработчик начального состояния
}

// Тест перехода из начального состояния в состояние игры
TEST_F(FiniteStateMachineTest, TransitionFromInitialToRunning) {
    EXPECT_TRUE(fsm.Transition(GameEvent::kStart));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kRunning);

    fsm.Update();
    EXPECT_TRUE(state_called[1]);  // Должен вызваться обработчик состояния игры
}

// Тест перехода из состояния игры в состояние паузы
TEST_F(FiniteStateMachineTest, TransitionFromRunningToPaused) {
    fsm.Transition(GameEvent::kStart);  // Переходим в состояние игры
    EXPECT_TRUE(fsm.Transition(GameEvent::kPause));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kPaused);

    fsm.Update();
    EXPECT_TRUE(state_called[2]);  // Должен вызваться обработчик состояния паузы
}

// Тест перехода из состояния паузы обратно в состояние игры
TEST_F(FiniteStateMachineTest, TransitionFromPausedToRunning) {
    fsm.Transition(GameEvent::kStart);  // Переходим в состояние игры
    fsm.Transition(GameEvent::kPause);  // Переходим в состояние паузы
    EXPECT_TRUE(fsm.Transition(GameEvent::kResume));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kRunning);
}

// Тест перехода из состояния игры в состояние проигрыша
TEST_F(FiniteStateMachineTest, TransitionFromRunningToGameOver) {
    fsm.Transition(GameEvent::kStart);  // Переходим в состояние игры
    EXPECT_TRUE(fsm.Transition(GameEvent::kCollision));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kGameOver);

    fsm.Update();
    EXPECT_TRUE(state_called[3]);  // Должен вызваться обработчик состояния проигрыша
}

// Тест перехода из состояния игры в состояние победы
TEST_F(FiniteStateMachineTest, TransitionFromRunningToWin) {
    fsm.Transition(GameEvent::kStart);  // Переходим в состояние игры
    EXPECT_TRUE(fsm.Transition(GameEvent::kVictory));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kWin);

    fsm.Update();
    EXPECT_TRUE(state_called[4]);  // Должен вызваться обработчик состояния победы

    EXPECT_TRUE(fsm.Transition(GameEvent::kStart));
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kRunning);
}

// Тест недопустимого перехода
TEST_F(FiniteStateMachineTest, InvalidTransition) {
    EXPECT_FALSE(fsm.Transition(GameEvent::kCollision));  // Из начального состояния нельзя перейти в состояние проигрыша
    EXPECT_EQ(fsm.GetCurrentState(), GameState::kInitial);  // Должны остаться в начальном состоянии
}

}  // namespace
}  // namespace s21

