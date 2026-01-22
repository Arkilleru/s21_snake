#include "game_field_widget.h"

#include <QPainter>
#include <QPaintEvent>
#include <QRadialGradient>
#include <QLinearGradient>

namespace s21 {

GameFieldWidget::GameFieldWidget(GameModel* model, QWidget* parent)
    : QWidget(parent), model_(model), cell_size_(30) {
  // Устанавливаем фиксированный размер в зависимости от размера поля
  setFixedSize(model_->GetFieldWidth() * cell_size_,
               model_->GetFieldHeight() * cell_size_);

  // Подключаем сигнал обновления поля
  connect(model_, &GameModel::FieldChanged, this, &GameFieldWidget::UpdateField);
}

void GameFieldWidget::paintEvent(QPaintEvent* event) {
  Q_UNUSED(event);

  QPainter painter(this);

  // Включаем сглаживание для лучшего качества
  painter.setRenderHint(QPainter::Antialiasing);

  // Рисуем фон с градиентом
  QLinearGradient bg_gradient(0, 0, width(), height());
  bg_gradient.setColorAt(0, QColor(20, 20, 40));
  bg_gradient.setColorAt(1, QColor(40, 40, 60));
  painter.fillRect(rect(), bg_gradient);

  // Получаем игровое поле
  const int* const* field = model_->GetField();

  // Рисуем ячейки
  for (int y = 0; y < model_->GetFieldHeight(); ++y) {
    for (int x = 0; x < model_->GetFieldWidth(); ++x) {
      QRect cell_rect(x * cell_size_ + 1, y * cell_size_ + 1,
                     cell_size_ - 2, cell_size_ - 2);

      switch (field[y][x]) {
        case 0:  // Пустая ячейка
          // Рисуем легкий градиент для пустых ячеек
          {
            QLinearGradient emptyGradient(
                cell_rect.topLeft(),
                cell_rect.bottomRight());
            emptyGradient.setColorAt(0, QColor(30, 30, 50, 50));
            emptyGradient.setColorAt(1, QColor(40, 40, 60, 50));
            painter.fillRect(cell_rect, emptyGradient);
          }
          break;

        case 1:  // Змейка
          // Используем градиент для змейки
          {
            QRadialGradient snakeGradient(
                cell_rect.center(),
                cell_size_ / 2);
            snakeGradient.setColorAt(0, QColor(100, 255, 100));  // Светло-зеленый в центре
            snakeGradient.setColorAt(1, QColor(0, 180, 0));      // Темно-зеленый по краям
            painter.setBrush(snakeGradient);
            painter.setPen(QPen(QColor(0, 100, 0), 1));
            painter.drawRoundedRect(cell_rect, 8, 8);  // Скругленные углы

            // Добавляем блик для 3D эффекта
            QRadialGradient highlightGradient(
                cell_rect.center().x() - cell_size_ / 4,
                cell_rect.center().y() - cell_size_ / 4,
                cell_size_ / 4);
            highlightGradient.setColorAt(0, QColor(255, 255, 255, 70));
            highlightGradient.setColorAt(1, QColor(255, 255, 255, 0));
            painter.setBrush(highlightGradient);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(
                cell_rect.center().x() - cell_size_ / 4,
                cell_rect.center().y() - cell_size_ / 4,
                cell_size_ / 3,
                cell_size_ / 3);
          }
          break;

        case 2:  // Яблоко
          // Используем градиент для яблока
          {
            QRadialGradient appleGradient(
                cell_rect.center(),
                cell_size_ / 2);
            appleGradient.setColorAt(0, QColor(255, 100, 100));  // Светло-красный в центре
            appleGradient.setColorAt(1, QColor(180, 0, 0));      // Темно-красный по краям
            painter.setBrush(appleGradient);
            painter.setPen(QPen(QColor(100, 0, 0), 1));
            painter.drawEllipse(cell_rect);  // Круглое яблоко

            // Добавляем "стебель" яблока
            painter.setPen(QPen(QColor(0, 100, 0), 2));
            painter.drawLine(
                cell_rect.center().x(),
                cell_rect.top() + 2,
                cell_rect.center().x(),
                cell_rect.top() + cell_size_ / 6);

            // Добавляем блик для 3D эффекта
            QRadialGradient highlightGradient(
                cell_rect.center().x() - cell_size_ / 4,
                cell_rect.center().y() - cell_size_ / 4,
                cell_size_ / 4);
            highlightGradient.setColorAt(0, QColor(255, 255, 255, 90));
            highlightGradient.setColorAt(1, QColor(255, 255, 255, 0));
            painter.setBrush(highlightGradient);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(
                cell_rect.center().x() - cell_size_ / 4,
                cell_rect.center().y() - cell_size_ / 4,
                cell_size_ / 3,
                cell_size_ / 3);
          }
          break;

        default:
            painter.fillRect(cell_rect, Qt::gray);
        }
    }
  }

  // Рисуем сетку
  painter.setPen(QPen(QColor(80, 80, 120, 100), 1, Qt::DotLine));
  for (int x = 0; x <= model_->GetFieldWidth(); ++x) {
      painter.drawLine(x * cell_size_, 0, x * cell_size_, height());
  }
  for (int y = 0; y <= model_->GetFieldHeight(); ++y) {
      painter.drawLine(0, y * cell_size_, width(), y * cell_size_);
  }

  // Рисуем рамку вокруг поля
  painter.setPen(QPen(QColor(100, 100, 180), 2));
  painter.drawRect(0, 0, width() - 1, height() - 1);
}

void GameFieldWidget::UpdateField() {
    // Обновляем виджет
    update();
}

}  // namespace s21с
