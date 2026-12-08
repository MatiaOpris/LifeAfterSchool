#pragma once
#include "../service/services.h"
#include "ui_userWindow.h"
#include "userListWindow.h"
#include <QWidget>
#include <vector>

class UserWindow : public QWidget {
    Q_OBJECT

private:
    Ui::UserWindowClass ui;
    Services& services;
    UserListWindow* userListWindow = nullptr;
    std::vector<Event> monthlyEvents;
    size_t currentIndex = 0;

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
