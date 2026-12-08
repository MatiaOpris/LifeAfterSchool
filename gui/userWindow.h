#pragma once
#include "../service/services.h"
#include "userListWindow.h"
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>
#include <vector>

class UserWindow : public QWidget {
    Q_OBJECT

private:
    Services& services;
    UserListWindow* userListWindow = nullptr;
    std::vector<Event> monthlyEvents;
    size_t currentIndex = 0;

    QLineEdit* monthEdit;
    QPushButton* loadMonthButton;
    QLabel* currentEventLabel;
    QPushButton* nextEventButton;
    QPushButton* participateButton;
    QPushButton* openLinkButton;

    QListWidget* userEventsWidget;
    QPushButton* removeEventButton;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* openFileButton;
    QPushButton* tableViewButton;
    QPushButton* closeButton;

    void setupUI();
    void connectSignals();
    void updateCurrentEventDisplay();
    void populateUserList();

public:
    explicit UserWindow(Services& services, QWidget* parent = nullptr);
    ~UserWindow() override = default;

private slots:
    void onLoadMonthClicked();
    void onNextEventClicked();
    void onParticipateClicked();
    void onOpenLinkClicked();
    void onRemoveEventClicked();
    void onUndoClicked();
    void onRedoClicked();
    void onOpenFileClicked();
    void onTableViewClicked();
};
