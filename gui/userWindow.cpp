#include "userWindow.h"
#include "../domain/exceptions.h"
#include <QDesktopServices>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QMessageBox>
#include <QShortcut>
#include <QUrl>
#include <QVBoxLayout>

UserWindow::UserWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    setWindowTitle("User Mode - Life After School");
    resize(850, 540);
    setupUI();
    connectSignals();
    onLoadMonthClicked();
    populateUserList();
}

void UserWindow::setupUI() {
    auto* mainLayout = new QVBoxLayout(this);

    // Top: monthly one-by-one event browser
    auto* browseGroup = new QGroupBox("Browse Monthly Events (One-by-One)", this);
    auto* browseLayout = new QVBoxLayout(browseGroup);

    auto* filterLayout = new QHBoxLayout();
    filterLayout->addWidget(new QLabel("Month (0 = all, 1-12):", this));
    monthEdit = new QLineEdit("0", this);
    loadMonthButton = new QPushButton("Load Events", this);
    loadMonthButton->setProperty("variant", "primary");
    filterLayout->addWidget(monthEdit);
    filterLayout->addWidget(loadMonthButton);
    browseLayout->addLayout(filterLayout);

    auto* spotlightCard = new QFrame(this);
    spotlightCard->setObjectName("spotlightCard");
    auto* spotlightLayout = new QVBoxLayout(spotlightCard);
    currentEventLabel = new QLabel("No event loaded.", this);
    currentEventLabel->setWordWrap(true);
    currentEventLabel->setMinimumHeight(82);
    spotlightLayout->addWidget(currentEventLabel);
    browseLayout->addWidget(spotlightCard);

    auto* browseButtonsLayout = new QHBoxLayout();
    nextEventButton = new QPushButton("Next Event →", this);
    participateButton = new QPushButton("+ Participate (Add to List)", this);
    participateButton->setProperty("variant", "success");
    openLinkButton = new QPushButton("Open Event Link", this);
    openLinkButton->setProperty("variant", "primary");
    browseButtonsLayout->addWidget(nextEventButton);
    browseButtonsLayout->addWidget(participateButton);
    browseButtonsLayout->addWidget(openLinkButton);
    browseLayout->addLayout(browseButtonsLayout);

    mainLayout->addWidget(browseGroup);

    // Bottom: personal list + undo/redo + file/table view
    auto* listGroup = new QGroupBox("My Event Schedule", this);
    auto* listLayout = new QVBoxLayout(listGroup);

    userEventsWidget = new QListWidget(this);
    userEventsWidget->setAlternatingRowColors(true);
    listLayout->addWidget(userEventsWidget);

    auto* listActionsLayout = new QHBoxLayout();
    removeEventButton = new QPushButton("Remove Selected", this);
    removeEventButton->setProperty("variant", "danger");
    undoButton = new QPushButton("Undo (Ctrl+Z)", this);
    redoButton = new QPushButton("Redo (Ctrl+Y)", this);
    openFileButton = new QPushButton("Open Exported File", this);
    tableViewButton = new QPushButton("Open Table View", this);
    tableViewButton->setProperty("variant", "primary");
    closeButton = new QPushButton("Close", this);

    listActionsLayout->addWidget(removeEventButton);
    listActionsLayout->addWidget(undoButton);
    listActionsLayout->addWidget(redoButton);
    listActionsLayout->addWidget(openFileButton);
    listActionsLayout->addWidget(tableViewButton);
    listActionsLayout->addWidget(closeButton);
    listLayout->addLayout(listActionsLayout);

    mainLayout->addWidget(listGroup);
}

void UserWindow::connectSignals() {
    connect(loadMonthButton, &QPushButton::clicked, this, &UserWindow::onLoadMonthClicked);
    connect(nextEventButton, &QPushButton::clicked, this, &UserWindow::onNextEventClicked);
    connect(participateButton, &QPushButton::clicked, this, &UserWindow::onParticipateClicked);
    connect(openLinkButton, &QPushButton::clicked, this, &UserWindow::onOpenLinkClicked);
    connect(removeEventButton, &QPushButton::clicked, this, &UserWindow::onRemoveEventClicked);
    connect(undoButton, &QPushButton::clicked, this, &UserWindow::onUndoClicked);
    connect(redoButton, &QPushButton::clicked, this, &UserWindow::onRedoClicked);
    connect(openFileButton, &QPushButton::clicked, this, &UserWindow::onOpenFileClicked);
    connect(tableViewButton, &QPushButton::clicked, this, &UserWindow::onTableViewClicked);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &UserWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &UserWindow::onRedoClicked);
}

void UserWindow::updateCurrentEventDisplay() {
    if (monthlyEvents.empty()) {
        currentEventLabel->setText("No events found for the selected month.");
        nextEventButton->setEnabled(false);
        participateButton->setEnabled(false);
        openLinkButton->setEnabled(false);
        return;
    }

    if (currentIndex >= monthlyEvents.size()) {
        currentIndex = 0;
    }

    const Event& e = monthlyEvents[currentIndex];
    currentEventLabel->setText(
        QString("Event %1 of %2:\n%3")
            .arg(currentIndex + 1)
            .arg(monthlyEvents.size())
            .arg(QString::fromStdString(e.toString()))
    );
    nextEventButton->setEnabled(true);
    participateButton->setEnabled(true);
    openLinkButton->setEnabled(true);
}

void UserWindow::populateUserList() {
    userEventsWidget->clear();
    for (const Event& e : services.displayUserEvents()) {
        userEventsWidget->addItem(QString::fromStdString(e.toString()));
    }
    undoButton->setEnabled(services.canUserUndo());
    redoButton->setEnabled(services.canUserRedo());
    if (userListWindow && userListWindow->isVisible()) {
        userListWindow->refresh();
    }
}

void UserWindow::onLoadMonthClicked() {
    bool ok = false;
    int month = monthEdit->text().toInt(&ok);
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
    int row = userEventsWidget->currentRow();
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
