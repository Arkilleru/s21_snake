#ifndef S21_GAME_MODEL_H_
#define S21_GAME_MODEL_H_

#include <QObject>

#include "../../../brick_game/snake/snake_game.h"

namespace s21 {

class GameModel : public QObject {
    Q_OBJECT

public:
    explicit GameModel(QObject* parent = nullptr);
    ~GameModel() = default;

    // Методы для изменения состояния игры
    void Reset();
    void StartGame();
    void PauseGame();
    void ResumeGame();
    void TerminateGame();
    void HandleAction(UserAction_t action, bool hold);

    // Обновление состояния игры
    void Update();

    // Методы для получения информации о состоянии игры
    bool IsInitial() const;
    bool IsRunning() const;
    bool IsPaused() const;
    bool IsGameOver() const;
    bool IsWin() const;

    // Методы для получения данных игры
    int GetScore() const;
    int GetHighScore() const;
    int GetLevel() const;
    int GetSpeed() const;

    // Получение игрового поля
    const int* const* GetField() const;
    int GetFieldWidth() const;
    int GetFieldHeight() const;

signals:
    // Сигналы об изменении состояния игры
    void GameStateChanged();
    void ScoreChanged(int score);
    void HighScoreChanged(int high_score);
    void LevelChanged(int level);
    void FieldChanged();

private:
    // Игровая логика
    SnakeGame game_;

    // Последние значения для отслеживания изменений
    int last_score_;
    int last_high_score_;
    int last_level_;
    GameState last_state_;

    // Проверка изменений и эмиссия сигналов
    void CheckForChanges();
};

}  // namespace s21

#endif  // S21_GAME_MODEL_H_
