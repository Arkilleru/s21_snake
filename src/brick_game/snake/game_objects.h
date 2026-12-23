#ifndef S21_GAME_OBJECTS_H_
#define S21_GAME_OBJECTS_H_

#include <optional>
#include <vector>

namespace s21 {

// Направление движения змейки
enum class Direction {
    kUp,
    kRight,
    kDown,
    kLeft
};

// Координаты на игровом поле
struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// Змейка
class Snake {
public:
    Snake(int start_x, int start_y);

    // Возвращает true при съедании яблока и сохраняет хвост на этом ходу.
    bool Move(std::optional<Point> apple = std::nullopt);

    // Изменение направления движения
    bool ChangeDirection(Direction new_direction);

    // Проверка столкновения с самой собой
    bool CheckSelfCollision() const;

    // Проверка столкновения со стеной
    bool CheckWallCollision(int width, int height) const;

    // Проверка съедания яблока
    bool CheckAppleCollision(const Point& apple) const;

    // Получение головы змейки
    Point GetHead() const;

    // Получение всех сегментов змейки
    const std::vector<Point>& GetSegments() const;

    // Получение текущего направления
    Direction GetDirection() const;

    // Получение длины змейки
    size_t GetLength() const;

private:
    std::vector<Point> segments_;
    Direction direction_;
};

}  // namespace s21

#endif
