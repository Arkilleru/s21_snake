#ifndef S21_GAME_OBJECTS_H_
#define S21_GAME_OBJECTS_H_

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

    // Перемещение змейки в текущем направлении
    void Move();

    // Изменение направления движения
    bool ChangeDirection(Direction new_direction);

    // Увеличение длины змейки
    void Grow();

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
