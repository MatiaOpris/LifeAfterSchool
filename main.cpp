#include "gui/mainWindow.h"
#include "tests/tests.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    Tests::runAll();

    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
