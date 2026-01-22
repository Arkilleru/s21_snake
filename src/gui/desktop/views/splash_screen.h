#ifndef S21_SPLASH_SCREEN_H_
#define S21_SPLASH_SCREEN_H_

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QKeyEvent>
#include <QSoundEffect>
#include <QTimer>

namespace s21 {

class SplashScreen : public QWidget {
    Q_OBJECT

public:
    explicit SplashScreen(QWidget* parent = nullptr);
    ~SplashScreen() = default;

signals:
    void StartGameRequested();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private slots:
    void OnStartButtonClicked();
    void AnimateTitle();

private:
    QVBoxLayout* layout_;
    QLabel* title_label_;
    QLabel* author_label_;
    QPushButton* start_button_;
    QSoundEffect* intro_sound_;
    QTimer* animation_timer_;

    int animation_step_;
    QStringList colors_;

    void InitUI();
};

}  // namespace s21

#endif  // S21_SPLASH_SCREEN_H_
