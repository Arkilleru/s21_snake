#include "splash_screen.h"

#include <QPainter>
#include <QApplication>
#include <QScreen>
#include <QFontDatabase>
#include <QRandomGenerator>
#include <QStyle>

namespace s21 {

SplashScreen::SplashScreen(QWidget* parent)
    : QWidget(parent), animation_step_(0) {

      setFocusPolicy(Qt::StrongFocus);
  InitUI();


  // Добавляем яркие цвета для анимации
  colors_ << "#FF5252" << "#FF4081" << "#E040FB" << "#7C4DFF"
          << "#536DFE" << "#448AFF" << "#40C4FF" << "#18FFFF"
          << "#64FFDA" << "#69F0AE" << "#B2FF59" << "#EEFF41"
          << "#FFFF00" << "#FFD740" << "#FFAB40" << "#FF6E40";

  // Запускаем анимацию
  animation_timer_ = new QTimer(this);
  connect(animation_timer_, &QTimer::timeout, this, &SplashScreen::AnimateTitle);
  animation_timer_->start(150);  // Обновляем каждые 150 мс
}

void SplashScreen::InitUI() {
  // Устанавливаем размер окна заставки
  QScreen* screen = QApplication::primaryScreen();
  setFixedSize(800, 800);

  // Центрируем окно на экране
  setGeometry(
      QStyle::alignedRect(
          Qt::LeftToRight,
          Qt::AlignCenter,
          size(),
          screen->geometry()));

  // Создаем компоненты UI
  layout_ = new QVBoxLayout(this);
  layout_->setAlignment(Qt::AlignCenter);
  layout_->setSpacing(30);

  // Загружаем шрифт (можно заменить на любой другой)
  int font_id = QFontDatabase::addApplicationFont(":/fonts/digital.otf");
  QString font_family = QFontDatabase::applicationFontFamilies(font_id).at(0);
  QFont digital_font(font_family, 48);

  // Создаем заголовок
  title_label_ = new QLabel("SNAKE GAME", this);
  title_label_->setFont(digital_font);
  title_label_->setStyleSheet("color: #64FFDA; font-weight: bold;");
  title_label_->setAlignment(Qt::AlignCenter);


  // Создаем кнопку старта
  start_button_ = new QPushButton("PRESS ENTER TO START", this);
  start_button_->setFont(QFont(font_family, 16));
  start_button_->setStyleSheet(
      "QPushButton {"
      "  background-color: #7C4DFF;"
      "  color: white;"
      "  padding: 15px 30px;"
      "  border-radius: 10px;"
      "  border: 2px solid #651FFF;"
      "}"
      "QPushButton:hover {"
      "  background-color: #651FFF;"
      "  border: 2px solid #6200EA;"
      "}"
      "QPushButton:pressed {"
      "  background-color: #6200EA;"
      "}");

  // Добавляем компоненты в layout
  layout_->addStretch();
  layout_->addWidget(title_label_);
  layout_->addWidget(author_label_);
  layout_->addStretch();
  layout_->addWidget(start_button_);
  layout_->addStretch();

  // Подключаем сигнал кнопки
  connect(start_button_, &QPushButton::clicked, this, &SplashScreen::OnStartButtonClicked);

  // Устанавливаем фокус на кнопку
  start_button_->setFocus();
}

void SplashScreen::AnimateTitle() {
  // Меняем цвет заголовка
  int color_index = animation_step_ % colors_.size();
  QString color = colors_[color_index];

  title_label_->setStyleSheet(
      QString("color: %1; font-weight: bold;").arg(color));

  // Пульсирующая кнопка
  if (animation_step_ % 10 < 5) {
    start_button_->setStyleSheet(
        "QPushButton {"
        "  background-color: #7C4DFF;"
        "  color: white;"
        "  padding: 15px 30px;"
        "  border-radius: 10px;"
        "  border: 2px solid #651FFF;"
        "  font-size: 16px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #651FFF;"
        "  border: 2px solid #6200EA;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #6200EA;"
        "}");
  } else {
    start_button_->setStyleSheet(
        "QPushButton {"
        "  background-color: #651FFF;"
        "  color: white;"
        "  padding: 15px 30px;"
        "  border-radius: 10px;"
        "  border: 2px solid #7C4DFF;"
        "  font-size: 17px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #651FFF;"
        "  border: 2px solid #6200EA;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #6200EA;"
        "}");
  }

  animation_step_++;
}

void SplashScreen::keyPressEvent(QKeyEvent* event) {
      qDebug() << "SplashScreen: Key pressed:" << event->key();
  if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        qDebug() << "SplashScreen: Enter key pressed, emitting StartGameRequested signal";
    OnStartButtonClicked();
  } else {
    QWidget::keyPressEvent(event);
  }
}

void SplashScreen::paintEvent(QPaintEvent* event) {
  QPainter painter(this);

  // Создаем градиентный фон
  QLinearGradient gradient(0, 0, width(), height());
  gradient.setColorAt(0, QColor(25, 25, 35));
  gradient.setColorAt(1, QColor(55, 55, 70));

  painter.fillRect(rect(), gradient);

  // Рисуем сетку как на игровом поле
  painter.setPen(QPen(QColor(70, 70, 90, 100), 1, Qt::DotLine));

  int cell_size = 30;
  for (int x = 0; x <= width(); x += cell_size) {
    painter.drawLine(x, 0, x, height());
  }
  for (int y = 0; y <= height(); y += cell_size) {
    painter.drawLine(0, y, width(), y);
  }

  // Рисуем случайные "змейки" и "яблоки" на фоне
  painter.setPen(Qt::NoPen);

  // Рисуем только при первой отрисовке
  static bool first_paint = true;
  static QVector<QRect> snake_parts;
  static QVector<QRect> apples;

  if (first_paint) {
    // Создаем несколько случайных змеек
    for (int i = 0; i < 5; i++) {
      int x = QRandomGenerator::global()->bounded(width() / cell_size) * cell_size;
      int y = QRandomGenerator::global()->bounded(height() / cell_size) * cell_size;

      // Длина змейки
      int length = QRandomGenerator::global()->bounded(3, 8);

      for (int j = 0; j < length; j++) {
        snake_parts.append(QRect(x, y + j * cell_size, cell_size - 2, cell_size - 2));
      }
    }

    // Создаем несколько случайных яблок
    for (int i = 0; i < 8; i++) {
      int x = QRandomGenerator::global()->bounded(width() / cell_size) * cell_size;
      int y = QRandomGenerator::global()->bounded(height() / cell_size) * cell_size;

      apples.append(QRect(x, y, cell_size - 2, cell_size - 2));
    }

    first_paint = false;
  }

  // Рисуем змеек
  for (const QRect& part : snake_parts) {
    QRadialGradient gradient(part.center(), cell_size / 2);
    gradient.setColorAt(0, QColor(100, 255, 100, 50));
    gradient.setColorAt(1, QColor(0, 180, 0, 50));

    painter.setBrush(gradient);
    painter.drawRoundedRect(part, 5, 5);
  }

  // Рисуем яблоки
  for (const QRect& apple : apples) {
    QRadialGradient gradient(apple.center(), cell_size / 2);
    gradient.setColorAt(0, QColor(255, 100, 100, 50));
    gradient.setColorAt(1, QColor(180, 0, 0, 50));

    painter.setBrush(gradient);
    painter.drawEllipse(apple);
  }

  QWidget::paintEvent(event);
}

void SplashScreen::OnStartButtonClicked() {
  emit StartGameRequested();
}

}  // namespace s21
