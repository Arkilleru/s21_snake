#include "game_model.h"

namespace s21 {

GameModel::GameModel(QObject* parent)
    : QObject(parent),
      last_score_(0),
      last_high_score_(0),
      last_level_(1),
      last_state_(GameState::kInitial) {
}

void GameModel::Reset() {
  game_.Reset();
  CheckForChanges();
}

void GameModel::StartGame() {
  game_.UserInput(Start, false);
  CheckForChanges();
}

void GameModel::PauseGame() {
  game_.UserInput(Pause, false);
  CheckForChanges();
}

void GameModel::ResumeGame() {
  game_.UserInput(Pause, false);  // Та же команда для паузы и возобновления
  CheckForChanges();
}

void GameModel::TerminateGame() {
  game_.UserInput(Terminate, false);
  CheckForChanges();
}

void GameModel::HandleAction(UserAction_t action, bool hold) {
  game_.UserInput(action, hold);
  CheckForChanges();
}

void GameModel::Update() {
    static bool is_updating = false;
    if (is_updating) return;
    is_updating = true;

    // Двигаем игру
    game_.Update();

    //  Получаем текущее состояние 
    GameInfo_t info = game_.UpdateCurrentState();

    //  Проверяем изменения (счет, состояние и т.д.)
    CheckForChanges();

    //  Сообщаем, что поле изменилось
    emit FieldChanged();

    is_updating = false;
}


bool GameModel::IsInitial() const {
  return game_.GetState() == GameState::kInitial;
}

bool GameModel::IsRunning() const {
  return game_.GetState() == GameState::kRunning;
}

bool GameModel::IsPaused() const {
  return game_.GetState() == GameState::kPaused;
}

bool GameModel::IsGameOver() const {
  return game_.GetState() == GameState::kGameOver;
}

bool GameModel::IsWin() const {
  return game_.GetState() == GameState::kWin;
}

int GameModel::GetScore() const {
  return game_.GetScore();
}

int GameModel::GetHighScore() const {
  return game_.GetHighScore();
}

int GameModel::GetLevel() const {
  return game_.GetLevel();
}

int GameModel::GetSpeed() const {
  return game_.GetSpeed();
}

const int* const* GameModel::GetField() const {
  return game_.UpdateCurrentState().field;
}

int GameModel::GetFieldWidth() const {
  return SnakeGame::kFieldWidth;
}

int GameModel::GetFieldHeight() const {
  return SnakeGame::kFieldHeight;
}

void GameModel::CheckForChanges() {
  // Проверка изменения состояния
  GameState current_state = game_.GetState();
  if (current_state != last_state_) {
    last_state_ = current_state;
    emit GameStateChanged();
  }

  // Проверка изменения счета
  int current_score = game_.GetScore();
  if (current_score != last_score_) {
    last_score_ = current_score;
    emit ScoreChanged(current_score);
  }

  // Проверка изменения рекорда
  int current_high_score = game_.GetHighScore();
  if (current_high_score != last_high_score_) {
    last_high_score_ = current_high_score;
    emit HighScoreChanged(current_high_score);
  }

  // Проверка изменения уровня
  int current_level = game_.GetLevel();
  if (current_level != last_level_) {
    last_level_ = current_level;
    emit LevelChanged(current_level);
  }
}

}  // namespace s21
