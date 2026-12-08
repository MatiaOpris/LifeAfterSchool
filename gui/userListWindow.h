#pragma once
#include "../service/services.h"
#include "linkDelegate.h"
#include "ui_userListWindow.h"
#include "userEventsModel.h"
#include <QWidget>

class UserListWindow : public QWidget {
    Q_OBJECT

private:
    Ui::UserListWindowClass ui;
    Services& services;
    UserEventsModel* model;
    LinkButtonDelegate* linkDelegate;

    void connectSignals();

public:
    explicit UserListWindow(Services& services, QWidget* parent = nullptr);
    void refresh();

private slots:
    void onUndoClicked();
    void onRedoClicked();
};
