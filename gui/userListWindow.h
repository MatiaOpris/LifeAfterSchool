#pragma once
#include "../service/services.h"
#include "linkDelegate.h"
#include "userEventsModel.h"
#include <QPushButton>
#include <QTableView>
#include <QWidget>

class UserListWindow : public QWidget {
    Q_OBJECT

private:
    Services& services;
    UserEventsModel* model;
    LinkButtonDelegate* linkDelegate;
    QTableView* tableView;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* refreshButton;
    QPushButton* closeButton;

    void setupUI();
    void connectSignals();

public:
    explicit UserListWindow(Services& services, QWidget* parent = nullptr);
    void refresh();

private slots:
    void onUndoClicked();
    void onRedoClicked();
};
