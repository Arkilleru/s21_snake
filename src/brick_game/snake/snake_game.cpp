#include "snake_game.h"

#include <fstream>
#include <iostream>

namespace s21 {

SnakeGame::SnakeGame()
    : snake_(kFieldWidth / 2, kFieldHeight / 2),
      score_(0),
      high_score_(0),
      level_(1),
      speed_(kInitialSpeed),
      rng_(std::random_device()()),
      speed_up_(false) {
  // Инициализация поля
  InitField();

  // Загрузка рекорда
  LoadHighScore();

  // Создание первого яблока
  SpawnApple();

  // Регистрация обработчиков состояний
  fsm_.RegisterState(GameState::kInitial, [this]() { HandleInitialState(); });
  fsm_.RegisterState(GameState::kRunning, [this]() { HandleRunningState(); });
  fsm_.RegisterState(GameState::kPaused, [this]() { HandlePausedState(); });
  fsm_.RegisterState(GameState::kGameOver, [this]() { HandleGameOverState(); });
  fsm_.RegisterState(GameState::kWin, [this]() { HandleWinState(); });
}

SnakeGame::~SnakeGame() {
  // Сохранение рекорда
  SaveHighScore();

  // Освобождение памяти
  FreeField();
}

void SnakeGame::InitField() {
  // Выделение памяти для игрового поля
  field_ = new int*[kFieldHeight];
  for (int i = 0; i < kFieldHeight; ++i) {
    field_[i] = new int[kFieldWidth]();
  }

  // Выделение памяти для следующей фигуры (не используется в змейке)
  next_ = new int*[4];
  for (int i = 0; i < 4; ++i) {
    next_[i] = new int[4]();
  }
}

void SnakeGame::FreeField() {
  // Освобождение памяти для игрового поля
  for (int i = 0; i < kFieldHeight; ++i) {
    delete[] field_[i];
  }
  delete[] field_;

  // Освобождение памяти для следующей фигуры
  for (int i = 0; i < 4; ++i) {
    delete[] next_[i];
  }
  delete[] next_;
}

void SnakeGame::UserInput(UserAction_t action, bool hold) {
    switch (action) {
    case Start:
        if (fsm_.GetCurrentState() == GameState::kInitial ||
            fsm_.GetCurrentState() == GameState::kGameOver ||
            fsm_.GetCurrentState() == GameState::kWin) {
            Reset();
            fsm_.Transition(GameEvent::kStart);
        }
        break;

    case Pause:
        if (fsm_.GetCurrentState() == GameState::kRunning) {
            fsm_.Transition(GameEvent::kPause);
        } else if (fsm_.GetCurrentState() == GameState::kPaused) {
            fsm_.Transition(GameEvent::kResume);
        }
        break;

    case Terminate:
        fsm_.Transition(GameEvent::kTerminate);
        break;

    case Left:
        if (fsm_.GetCurrentState() == GameState::kRunning) {
            // Змейка не может развернуться на 180 градусов
            if (snake_.GetDirection() != Direction::kRight) {
                snake_.ChangeDirection(Direction::kLeft);
            }
        }
        break;

    case Right:
        if (fsm_.GetCurrentState() == GameState::kRunning) {
            // Змейка не может развернуться на 180 градусов
            if (snake_.GetDirection() != Direction::kLeft) {
                snake_.ChangeDirection(Direction::kRight);
            }
        }
        break;

    case Up:
        if (fsm_.GetCurrentState() == GameState::kRunning) {
            // Змейка не может развернуться на 180 градусов
            if (snake_.GetDirection() != Direction::kDown) {
                snake_.ChangeDirection(Direction::kUp);
            }
        }
        break;

    case Down:
        if (fsm_.GetCurrentState() == GameState::kRunning) {
            // Змейка не может развернуться на 180 градусов
            if (snake_.GetDirection() != Direction::kUp) {
                snake_.ChangeDirection(Direction::kDown);
            }
        }
        break;

    case Action:
        // Ускорение движения змейки при зажатии клавиши действия
        speed_up_ = hold;
        break;
    }
}

GameInfo_t SnakeGame::UpdateCurrentState() const {
    GameInfo_t info;
    info.field = field_;
    info.next = next_;
    info.score = score_;
    info.high_score = high_score_;
    info.level = level_;
    info.speed = speed_;
    info.pause = (fsm_.GetCurrentState() == GameState::kPaused);
    return info;
}


void SnakeGame::Update() {
    fsm_.Update();    // тут уже внутри HandleRunningState() → snake_.Move()
    UpdateField();    // поле обновляем после движения
}


void SnakeGame::HandleInitialState() {
  // Ничего не делаем в начальном состоянии
}

void SnakeGame::HandleRunningState() {
    // Движение змейки
    snake_.Move();

    // Проверка столкновения со стеной
    if (snake_.CheckWallCollision(kFieldWidth, kFieldHeight)) {
        bool transition_success = fsm_.Transition(GameEvent::kCollision);
        return;
    }

    // Проверка столкновения с самой собой
    if (snake_.CheckSelfCollision()) {
        bool transition_success = fsm_.Transition(GameEvent::kCollision);
        return;
    }

    // Проверка съедания яблока
    if (snake_.CheckAppleCollision(apple_)) {
        // Увеличиваем длину змейки
        snake_.Grow();

        // Увеличиваем счет
        score_++;

        // Обновляем рекорд при необходимости
        if (score_ > high_score_) {
            high_score_ = score_;
            SaveHighScore();
        }

        // Обновляем уровень и скорость
        UpdateLevelAndSpeed();

        // Создаем новое яблоко
        SpawnApple();

        // Проверка победы
        if (snake_.GetLength() >= kWinLength) {
            fsm_.Transition(GameEvent::kVictory);
        }
    }
}

void SnakeGame::HandlePausedState() {
  // Ничего не делаем в состоянии паузы
}

void SnakeGame::HandleGameOverState() {
  // Ничего не делаем в состоянии проигрыша
}

void SnakeGame::HandleWinState() {
  // Ничего не делаем в состоянии победы
}

void SnakeGame::SpawnApple() {
  // Создаем список свободных клеток
  std::vector<Point> free_cells;

  for (int y = 0; y < kFieldHeight; ++y) {
    for (int x = 0; x < kFieldWidth; ++x) {
      Point p = {x, y};
      bool is_free = true;

      // Проверяем, не занята ли клетка змейкой
      for (const auto& segment : snake_.GetSegments()) {
        if (p == segment) {
          is_free = false;
          break;
        }
      }

      if (is_free) {
        free_cells.push_back(p);
      }
    }
  }

  // Если есть свободные клетки, выбираем случайную для яблока
  if (!free_cells.empty()) {
    std::uniform_int_distribution<size_t> dist(0, free_cells.size() - 1);
    apple_ = free_cells[dist(rng_)];
  }
}

void SnakeGame::UpdateField() const{
  // Очищаем поле
  for (int y = 0; y < kFieldHeight; ++y) {
    for (int x = 0; x < kFieldWidth; ++x) {
      field_[y][x] = 0;
    }
  }

  // Отмечаем змейку на поле
  for (const auto& segment : snake_.GetSegments()) {
    if (segment.x >= 0 && segment.x < kFieldWidth &&
        segment.y >= 0 && segment.y < kFieldHeight) {
      field_[segment.y][segment.x] = 1;
    }
  }

  // Отмечаем яблоко на поле
  field_[apple_.y][apple_.x] = 2;
}

void SnakeGame::Reset() {
  // Сброс змейки
  snake_ = Snake(kFieldWidth / 2, kFieldHeight / 2);

  // Сброс счета и уровня
  score_ = 0;
  level_ = 1;
  speed_ = kInitialSpeed;

  // Создание нового яблока
  SpawnApple();

  // Обновление поля
  UpdateField();
}

GameState SnakeGame::GetState() const {
  return fsm_.GetCurrentState();
}

int SnakeGame::GetScore() const {
  return score_;
}

int SnakeGame::GetHighScore() const {
  return high_score_;
}

int SnakeGame::GetLevel() const {
  return level_;
}

int SnakeGame::GetSpeed() const {
  return speed_up_ ? speed_ / 2 : speed_;
}

void SnakeGame::LoadHighScore() {
  std::ifstream file("high_score.dat");
  if (file.is_open()) {
    file >> high_score_;
    file.close();
  }
}

void SnakeGame::SaveHighScore() {
  std::ofstream file("high_score.dat");
  if (file.is_open()) {
    file << high_score_;
    file.close();
  }
}

void SnakeGame::UpdateLevelAndSpeed() {
    // Обновление уровня каждые kPointsPerLevel очков
    int new_level = 1 + score_ / kPointsPerLevel;

    // Ограничение максимального уровня
    if (new_level > kMaxLevel) {
        new_level = kMaxLevel;
    }

    // Обновляем уровень только если он изменился
    if (new_level != level_) {
        level_ = new_level;

        // Расчет новой скорости в зависимости от уровня
        // Чем выше уровень, тем меньше значение speed_ (игра быстрее)
        speed_ = kInitialSpeed - (level_ - 1) * kSpeedFactor;

        // Минимальная скорость (максимальная сложность)
        if (speed_ < 100) {
            speed_ = 100;
        }
    }
}
}
