#pragma once
#include "../repository/eventRepository.h"
#include "../repository/userRepository.h"
#include "../service/services.h"
#include "adminWindow.h"
#include "chartWindow.h"
#include "userListWindow.h"
#include "userWindow.h"
#include <QMainWindow>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    EventRepository eventRepo;
    UserRepository userRepo;
    Services services;

    AdminWindow* adminWindow = nullptr;
    UserWindow* userWindow = nullptr;
    UserListWindow* userListWindow = nullptr;
    ChartWindow* chartWindow = nullptr;

    QPushButton* htmlFileButton;
    QPushButton* csvFileButton;
    QPushButton* adminButton;
    QPushButton* userButton;
    QPushButton* userTableViewButton;
    QPushButton* chartButton;
    QPushButton* exitButton;

    void setupUI();
    void connectSignals();

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onHtmlClicked();
    void onCsvClicked();
    void onAdminClicked();
    void onUserClicked();
    void onUserTableViewClicked();
    void onChartClicked();
};
