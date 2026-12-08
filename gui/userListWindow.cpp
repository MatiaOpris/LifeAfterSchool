#include "userListWindow.h"
#include "../domain/exceptions.h"
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequence>
#include <QMessageBox>
#include <QShortcut>
#include <QVBoxLayout>

UserListWindow::UserListWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    setWindowTitle("User Event List (Model-View)");
    resize(780, 420);
    setupUI();
    connectSignals();
}

void UserListWindow::setupUI() {
    auto* mainLayout = new QVBoxLayout(this);

    model = new UserEventsModel(services, this);
    linkDelegate = new LinkButtonDelegate(this);

    tableView = new QTableView(this);
    tableView->setModel(model);
    tableView->setItemDelegateForColumn(5, linkDelegate);
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setAlternatingRowColors(true);
    tableView->setShowGrid(false);
    mainLayout->addWidget(tableView);

    auto* buttonsLayout = new QHBoxLayout();
    undoButton = new QPushButton("Undo (Ctrl+Z)", this);
    redoButton = new QPushButton("Redo (Ctrl+Y)", this);
    refreshButton = new QPushButton("Refresh", this);
    refreshButton->setProperty("variant", "primary");
    closeButton = new QPushButton("Close", this);

    buttonsLayout->addWidget(undoButton);
    buttonsLayout->addWidget(redoButton);
    buttonsLayout->addWidget(refreshButton);
    buttonsLayout->addWidget(closeButton);
    mainLayout->addLayout(buttonsLayout);
}

void UserListWindow::connectSignals() {
    connect(undoButton, &QPushButton::clicked, this, &UserListWindow::onUndoClicked);
    connect(redoButton, &QPushButton::clicked, this, &UserListWindow::onRedoClicked);
    connect(refreshButton, &QPushButton::clicked, this, &UserListWindow::refresh);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &UserListWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &UserListWindow::onRedoClicked);
}

void UserListWindow::refresh() {
    model->refresh();
    undoButton->setEnabled(services.canUserUndo());
    redoButton->setEnabled(services.canUserRedo());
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
