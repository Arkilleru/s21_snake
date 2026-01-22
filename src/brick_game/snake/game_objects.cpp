#include "game_objects.h"

namespace s21 {

Snake::Snake(int start_x, int start_y) : direction_(Direction::kRight) {
    // Начальная длина змейки - 4 сегмента
    segments_.push_back({start_x, start_y});
    segments_.push_back({start_x - 1, start_y});
    segments_.push_back({start_x - 2, start_y});
    segments_.push_back({start_x - 3, start_y});
}

void Snake::Move() {
    // Создаем новую голову в направлении движения
    Point current_head = segments_.front();
    Point new_head = current_head;

    switch (direction_) {
    case Direction::kUp:
        new_head.y--;
        break;
    case Direction::kRight:
        new_head.x++;
        break;
    case Direction::kDown:
        new_head.y++;
        break;
    case Direction::kLeft:
        new_head.x--;
        break;
    }

    // Добавляем новую голову в начало
    segments_.insert(segments_.begin(), new_head);

    // Удаляем последний сегмент (хвост)
    segments_.pop_back();
}

bool Snake::ChangeDirection(Direction new_direction) {
    // Проверка, что змейка не может развернуться на 180 градусов
    if ((direction_ == Direction::kUp && new_direction == Direction::kDown) ||
        (direction_ == Direction::kDown && new_direction == Direction::kUp) ||
        (direction_ == Direction::kLeft && new_direction == Direction::kRight) ||
        (direction_ == Direction::kRight && new_direction == Direction::kLeft)) {
        return false;
    }

    direction_ = new_direction;
    return true;
}

void Snake::Grow() {
    // Дублируем последний сегмент для роста
    segments_.push_back(segments_.back());
}

bool Snake::CheckSelfCollision() const {
    // Проверка не столкнулась ли голова с другими сегментами
    const Point& head = segments_.front();

    for (size_t i = 1; i < segments_.size(); ++i) {
        if (head == segments_[i]) {
            return true;
        }
    }

    return false;
}

bool Snake::CheckWallCollision(int width, int height) const {
    const Point& head = segments_.front();

    // Проверка выхода за границы поля
    return head.x < 0 || head.x >= width || head.y < 0 || head.y >= height;
}

bool Snake::CheckAppleCollision(const Point& apple) const {
    return segments_.front() == apple;
}

Point Snake::GetHead() const {
    return segments_.front();
}

const std::vector<Point>& Snake::GetSegments() const {
    return segments_;
}

Direction Snake::GetDirection() const {
    return direction_;
}

size_t Snake::GetLength() const {
    return segments_.size();
}

}  // namespace s21
