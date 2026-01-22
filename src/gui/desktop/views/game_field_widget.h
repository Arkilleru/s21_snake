#ifndef S21_GAME_FIELD_WIDGET_H_
#define S21_GAME_FIELD_WIDGET_H_

#include <QWidget>

#include "../models/game_model.h"

namespace s21 {

class GameFieldWidget : public QWidget {
    Q_OBJECT

public:
    explicit GameFieldWidget(GameModel* model, QWidget* parent = nullptr);
    ~GameFieldWidget() = default;

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void UpdateField();

private:
    GameModel* model_;

    int cell_size_;
};

}  // namespace s21

#endif  // S21_GAME_FIELD_WIDGET_H_
