#include "gui/mainWindow.h"
#include "tests/tests.h"
#include <QApplication>

namespace {
const char* kAppStyleSheet = R"(
    QMainWindow, QWidget {
        background-color: #0B0C10;
        color: #F5F5F7;
        font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
        font-size: 13px;
    }
    QLabel {
        background-color: transparent;
    }
    QGroupBox {
        background-color: #161822;
        border: 1px solid #262938;
        border-radius: 12px;
        margin-top: 14px;
        padding: 14px 12px 12px 12px;
        font-weight: 600;
        color: #8E92A4;
    }
    QGroupBox::title {
        subcontrol-origin: margin;
        subcontrol-position: top left;
        left: 14px;
        padding: 0 6px;
        color: #F3E7C9;
    }
    QFrame#spotlightCard {
        background-color: #11131B;
        border: 1px solid #4F5BD5;
        border-radius: 12px;
        padding: 12px;
    }
    QLabel#titleLabel {
        color: #F5F5F7;
        font-size: 22px;
        font-weight: 700;
        letter-spacing: 1px;
    }
    QLabel#subtitleLabel {
        color: #8E92A4;
        font-size: 13px;
    }
    QLabel#statusLabel {
        color: #F3E7C9;
        font-size: 12px;
        font-weight: 600;
    }
    QLineEdit {
        background-color: #11131B;
        color: #F5F5F7;
        border: 1px solid #262938;
        border-radius: 8px;
        padding: 8px 10px;
    }
    QLineEdit:focus {
        border: 1px solid #F3E7C9;
    }
    QListWidget, QTableView {
        background-color: #11131B;
        color: #F5F5F7;
        border: 1px solid #262938;
        border-radius: 10px;
        padding: 4px;
        alternate-background-color: #161822;
    }
    QListWidget::item {
        padding: 9px 10px;
        border-radius: 8px;
        margin: 2px 0;
    }
    QListWidget::item:hover {
        background-color: #1E202C;
    }
    QListWidget::item:selected, QTableView::item:selected {
        background-color: #4F5BD5;
        color: #FFFFFF;
    }
    QHeaderView::section {
        background-color: #161822;
        color: #F3E7C9;
        padding: 8px;
        border: none;
        border-bottom: 1px solid #262938;
        font-weight: 600;
    }
    QPushButton {
        background-color: #1E202C;
        color: #F5F5F7;
        border: 1px solid #2E3244;
        border-radius: 10px;
        padding: 8px 14px;
        font-weight: 600;
    }
    QPushButton:hover {
        background-color: #282B3A;
        border-color: #3E435B;
    }
    QPushButton:disabled {
        background-color: #161822;
        color: #4A4E63;
        border-color: #262938;
    }
    QPushButton[variant="primary"] {
        background-color: #F3E7C9;
        border-color: #F3E7C9;
        color: #0B0C10;
    }
    QPushButton[variant="primary"]:hover {
        background-color: #FAF0D7;
    }
    QPushButton[variant="success"] {
        background-color: #4F5BD5;
        border-color: #4F5BD5;
        color: #FFFFFF;
    }
    QPushButton[variant="success"]:hover {
        background-color: #636FF0;
    }
    QPushButton[variant="danger"] {
        background-color: #E8799B;
        border-color: #E8799B;
        color: #0B0C10;
    }
    QPushButton[variant="danger"]:hover {
        background-color: #F291AE;
    }
)";
} // namespace

int main(int argc, char* argv[]) {
    Tests::runAll();

    QApplication app(argc, argv);
    app.setStyleSheet(kAppStyleSheet);
    MainWindow window;
    window.show();
    return app.exec();
}
