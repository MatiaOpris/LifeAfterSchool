#include "userWindow.h"
#include "../domain/exceptions.h"
#include <QDesktopServices>
#include <QKeySequence>
#include <QMessageBox>
#include <QShortcut>
#include <QUrl>

UserWindow::UserWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    ui.setupUi(this);
    connectSignals();
    onLoadMonthClicked();
    populateUserList();
}

void UserWindow::connectSignals() {
    connect(ui.loadMonthButton, &QPushButton::clicked, this, &UserWindow::onLoadMonthClicked);
    connect(ui.nextEventButton, &QPushButton::clicked, this, &UserWindow::onNextEventClicked);
    connect(ui.participateButton, &QPushButton::clicked, this, &UserWindow::onParticipateClicked);
    connect(ui.openLinkButton, &QPushButton::clicked, this, &UserWindow::onOpenLinkClicked);
    connect(ui.removeEventButton, &QPushButton::clicked, this, &UserWindow::onRemoveEventClicked);
    connect(ui.undoButton, &QPushButton::clicked, this, &UserWindow::onUndoClicked);
    connect(ui.redoButton, &QPushButton::clicked, this, &UserWindow::onRedoClicked);
    connect(ui.openFileButton, &QPushButton::clicked, this, &UserWindow::onOpenFileClicked);
    connect(ui.tableViewButton, &QPushButton::clicked, this, &UserWindow::onTableViewClicked);
    connect(ui.closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &UserWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &UserWindow::onRedoClicked);
}

void UserWindow::updateCurrentEventDisplay() {
    if (monthlyEvents.empty()) {
        ui.currentEventLabel->setText("No events found for the selected month.");
        ui.nextEventButton->setEnabled(false);
        ui.participateButton->setEnabled(false);
        ui.openLinkButton->setEnabled(false);
        return;
    }

    if (currentIndex >= monthlyEvents.size()) {
        currentIndex = 0;
    }

    const Event& e = monthlyEvents[currentIndex];
    ui.currentEventLabel->setText(
        QString("[%1] %2 (Event %3 of %4)\nDate: %5 at %6  •  Attendees: %7\nLink: %8")
            .arg(QString::fromStdString(e.getType()))
            .arg(QString::fromStdString(e.getDescription()))
            .arg(currentIndex + 1)
            .arg(monthlyEvents.size())
            .arg(QString::fromStdString(e.getDate()))
            .arg(QString::fromStdString(e.getTime()))
            .arg(e.getNumberOfPeople())
            .arg(QString::fromStdString(e.getLink()))
    );
    ui.nextEventButton->setEnabled(true);
    ui.participateButton->setEnabled(true);
    ui.openLinkButton->setEnabled(true);
}

void UserWindow::populateUserList() {
    ui.userEventsWidget->clear();
    for (const Event& e : services.displayUserEvents()) {
        ui.userEventsWidget->addItem(QString::fromStdString(e.toString()));
    }
    ui.undoButton->setEnabled(services.canUserUndo());
    ui.redoButton->setEnabled(services.canUserRedo());
    if (userListWindow && userListWindow->isVisible()) {
        userListWindow->refresh();
    }
}

void UserWindow::onLoadMonthClicked() {
    bool ok = false;
    int month = ui.monthEdit->text().toInt(&ok);
    if (!ok || month < 0 || month > 12) {
        QMessageBox::warning(this, "Invalid Month", "Please enter a month between 0 and 12.");
        return;
    }
    monthlyEvents = services.getMonthEvents(month);
    currentIndex = 0;
    updateCurrentEventDisplay();
}

void UserWindow::onNextEventClicked() {
    if (monthlyEvents.empty()) return;
    currentIndex = (currentIndex + 1) % monthlyEvents.size();
    updateCurrentEventDisplay();
}

void UserWindow::onParticipateClicked() {
    if (monthlyEvents.empty()) return;
    try {
        Event selected = monthlyEvents[currentIndex];
        services.addUserEvent(selected);
        monthlyEvents[currentIndex] = selected;
        updateCurrentEventDisplay();
        populateUserList();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Participate", QString::fromStdString(ex.what()));
    }
}

void UserWindow::onOpenLinkClicked() {
    if (monthlyEvents.empty()) return;
    QDesktopServices::openUrl(QUrl(QString::fromStdString(monthlyEvents[currentIndex].getLink())));
}

void UserWindow::onRemoveEventClicked() {
    int row = ui.userEventsWidget->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Remove", "Please select an event from your list.");
        return;
    }
    try {
        services.deleteUserEvent(static_cast<size_t>(row));
        populateUserList();
        onLoadMonthClicked();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.what()));
    }
}

void UserWindow::onUndoClicked() {
    try {
        services.userUndo();
        populateUserList();
        onLoadMonthClicked();
    } catch (const std::exception& ex) {
        QMessageBox::information(this, "Undo", QString::fromStdString(ex.what()));
    }
}

void UserWindow::onRedoClicked() {
    try {
        services.userRedo();
        populateUserList();
        onLoadMonthClicked();
    } catch (const std::exception& ex) {
        QMessageBox::information(this, "Redo", QString::fromStdString(ex.what()));
    }
}

void UserWindow::onOpenFileClicked() {
    try {
        services.displayUserEventsFile();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.what()));
    }
}

void UserWindow::onTableViewClicked() {
    if (!userListWindow) {
        userListWindow = new UserListWindow(services);
    }
    userListWindow->refresh();
    userListWindow->show();
    userListWindow->raise();
}
