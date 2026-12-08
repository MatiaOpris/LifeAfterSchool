#pragma once
#include "../repository/eventRepository.h"
#include "../repository/userRepository.h"
#include "../service/services.h"
#include "adminWindow.h"
#include "chartWindow.h"
#include "ui_mainWindow.h"
#include "userListWindow.h"
#include "userWindow.h"
#include <QMainWindow>

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    Ui::MainWindowClass ui;
    EventRepository eventRepo;
    UserRepository userRepo;
    Services services;

    AdminWindow* adminWindow = nullptr;
    UserWindow* userWindow = nullptr;
    UserListWindow* userListWindow = nullptr;
    ChartWindow* chartWindow = nullptr;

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
