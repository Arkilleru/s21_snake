#include "game_controller.h"

#include <QKeyEvent>
#include <QDebug>

namespace s21 {

GameController::GameController(GameModel* model, QObject* parent)
    : QObject(parent), model_(model), direction_changed_(false) {
    // Создаем таймер
    game_timer_ = new QTimer(this);
    connect(game_timer_, &QTimer::timeout, this, &GameController::UpdateGame);

    // Инициализируем таймер для отслеживания времени последнего движения змейки
    last_update_time_.start();
}

void GameController::StartGame() {
  // Сброс игры
  model_->Reset();

  // Запуск игры
  model_->StartGame();

  // Запуск таймера с фиксированной частотой обновления интерфейса
  game_timer_->setInterval(16);  // 60 FPS для плавной анимации
  game_timer_->start();

  // Сбрасываем время последнего обновления
  last_update_time_.restart();
  direction_changed_ = false;
}

void GameController::TogglePause() {
  if (model_->IsPaused()) {
    model_->ResumeGame();
    game_timer_->start();
    qDebug() << "Game resumed";
  } else if (model_->IsRunning()) {
    model_->PauseGame();
    game_timer_->stop();
    qDebug() << "Game paused";
  }
}

void GameController::TerminateGame() {
  model_->TerminateGame();
  game_timer_->stop();
  qDebug() << "Game terminated";
}

void GameController::HandleKeyPress(int key) {
  const auto mapped_action = KeyToAction(key);
  if (!mapped_action) {
    return;
  }
  const UserAction_t action = *mapped_action;

  // Обработка особых действий
  if (action == Start) {
    if (model_->IsGameOver() || model_->IsWin() || model_->IsInitial()) {
      StartGame();
    }
    return;
  } else if (action == Pause) {
    TogglePause();
    return;
  } else if (action == Terminate) {
    TerminateGame();
    return;
  }

  // Обрабатываем изменение направления только если не было изменения с последнего обновления
  if ((action == Left || action == Right || action == Up || action == Down) &&
      !direction_changed_ && model_->IsRunning()) {
    direction_changed_ = true;
    model_->HandleAction(action, true);
  } else if (action == Action) {
    // Для ускорения всегда обрабатываем
    model_->HandleAction(action, true);
  }
}

void GameController::HandleKeyRelease(int key) {
  // Обработка только для Action (отключение ускорения)
  if (KeyToAction(key) == Action) {
    model_->HandleAction(Action, false);
  }
}

void GameController::UpdateGame() {
    // Статический флаг для отслеживания состояния обновления
    static bool is_updating = false;

    // Предотвращаем рекурсивные вызовы
    if (is_updating) {
        return;
    }

    is_updating = true;

    // Получаем текущую скорость игры
    int game_speed = model_->GetSpeed();

    // Вычисляем, сколько времени прошло с последнего обновления игровой логики
    int elapsed = last_update_time_.elapsed();

    // Обновляем игровую логику только если прошло достаточно времени
    if (elapsed >= game_speed) {
        qDebug() << "Updating game logic after" << elapsed << "ms (speed:" << game_speed << "ms)";

        // Обновление игры
        model_->Update();

        // Сбрасываем таймер
        last_update_time_.restart();
        direction_changed_ = false;
    }

    // Остановка таймера, если игра завершена
    if (model_->IsGameOver()) {
        qDebug() << "Game over detected, stopping timer";
        game_timer_->stop();
    } else if (model_->IsWin()) {
        qDebug() << "Win detected, stopping timer";
        game_timer_->stop();
    } else if (model_->IsPaused()) {
        qDebug() << "Game paused, stopping timer";
        game_timer_->stop();
    }

    is_updating = false;
}

std::optional<UserAction_t> GameController::KeyToAction(int key) {
    switch (key) {
    case Qt::Key_Space:
    case Qt::Key_Return:
        return Start;
    case Qt::Key_P:
        return Pause;
    case Qt::Key_Escape:
        return Terminate;
    case Qt::Key_Left:
        return Left;
    case Qt::Key_Right:
        return Right;
    case Qt::Key_Up:
        return Up;
    case Qt::Key_Down:
        return Down;
    case Qt::Key_Shift:
    case Qt::Key_Control:
        return Action;
    default:
        return std::nullopt;
    }
}

void GameController::UpdateTimer() {
  // Метод оставлен для совместимости, но не используется
}

}  // namespace s21
