#include <QApplication>
#define QT_NO_DEBUG_OUTPUT

#include "views/main_window.h"

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);

    s21::MainWindow window;

    window.show();

    return app.exec();
}
