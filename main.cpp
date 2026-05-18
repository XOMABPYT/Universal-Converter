#include "MainWindow.h"

#include <QApplication>

// Точка входа Qt-приложения (§14 ТЗ).
// Сборка: qmake && make  или  Qt Creator -> UniversalConverter.pro
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
