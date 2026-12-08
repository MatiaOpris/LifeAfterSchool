#include "userListWindow.h"
#include "../domain/exceptions.h"
#include <QHeaderView>
#include <QKeySequence>
#include <QMessageBox>
#include <QShortcut>

UserListWindow::UserListWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    ui.setupUi(this);

    model = new UserEventsModel(services, this);
    linkDelegate = new LinkButtonDelegate(this);

    ui.tableView->setModel(model);
    ui.tableView->setItemDelegateForColumn(5, linkDelegate);
    ui.tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui.tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    connectSignals();
}

void UserListWindow::connectSignals() {
    connect(ui.undoButton, &QPushButton::clicked, this, &UserListWindow::onUndoClicked);
    connect(ui.redoButton, &QPushButton::clicked, this, &UserListWindow::onRedoClicked);
    connect(ui.refreshButton, &QPushButton::clicked, this, &UserListWindow::refresh);
    connect(ui.closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &UserListWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &UserListWindow::onRedoClicked);
}

void UserListWindow::refresh() {
    model->refresh();
    ui.undoButton->setEnabled(services.canUserUndo());
    ui.redoButton->setEnabled(services.canUserRedo());
}

void UserListWindow::onUndoClicked() {
    try {
        services.userUndo();
        refresh();
    } catch (const RepositoryException& ex) {
        QMessageBox::information(this, "Undo", QString::fromStdString(ex.what()));
    }
}

void UserListWindow::onRedoClicked() {
    try {
        services.userRedo();
        refresh();
    } catch (const RepositoryException& ex) {
        QMessageBox::information(this, "Redo", QString::fromStdString(ex.what()));
    }
}
