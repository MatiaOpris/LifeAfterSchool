#include "mainWindow.h"
#include <QStyle>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      eventRepo("repository.txt"),
      userRepo(),
      services(eventRepo, userRepo) {
    ui.setupUi(this);
    services.initialiseTenElements();
    services.clearUserEventFiles();
    ui.statusLabel->setText(
        QString("Loaded %1 events • Export format: HTML").arg(services.getAllEvents().size())
    );
    connectSignals();
}

void MainWindow::connectSignals() {
    connect(ui.htmlFileButton, &QPushButton::clicked, this, &MainWindow::onHtmlClicked);
    connect(ui.csvFileButton, &QPushButton::clicked, this, &MainWindow::onCsvClicked);
    connect(ui.adminButton, &QPushButton::clicked, this, &MainWindow::onAdminClicked);
    connect(ui.userButton, &QPushButton::clicked, this, &MainWindow::onUserClicked);
    connect(ui.userTableViewButton, &QPushButton::clicked, this, &MainWindow::onUserTableViewClicked);
    connect(ui.chartButton, &QPushButton::clicked, this, &MainWindow::onChartClicked);
    connect(ui.exitButton, &QPushButton::clicked, this, &QWidget::close);
}

void MainWindow::onHtmlClicked() {
    services.setFileType("html");
    ui.htmlFileButton->setText("HTML (Active)");
    ui.csvFileButton->setText("CSV");
    ui.htmlFileButton->setProperty("variant", "primary");
    ui.csvFileButton->setProperty("variant", "");
    ui.htmlFileButton->style()->polish(ui.htmlFileButton);
    ui.csvFileButton->style()->polish(ui.csvFileButton);
    ui.statusLabel->setText(
        QString("Loaded %1 events • Export format: HTML").arg(services.getAllEvents().size())
    );
}

void MainWindow::onCsvClicked() {
    services.setFileType("csv");
    ui.csvFileButton->setText("CSV (Active)");
    ui.htmlFileButton->setText("HTML");
    ui.csvFileButton->setProperty("variant", "primary");
    ui.htmlFileButton->setProperty("variant", "");
    ui.htmlFileButton->style()->polish(ui.htmlFileButton);
    ui.csvFileButton->style()->polish(ui.csvFileButton);
    ui.statusLabel->setText(
        QString("Loaded %1 events • Export format: CSV").arg(services.getAllEvents().size())
    );
}

void MainWindow::onAdminClicked() {
    if (!adminWindow) {
        adminWindow = new AdminWindow(services);
    }
    adminWindow->show();
    adminWindow->raise();
}

void MainWindow::onUserClicked() {
    if (!services.isFileTypeSet()) {
        services.setFileType("html");
    }
    if (!userWindow) {
        userWindow = new UserWindow(services);
    }
    userWindow->show();
    userWindow->raise();
}

void MainWindow::onUserTableViewClicked() {
    if (!userListWindow) {
        userListWindow = new UserListWindow(services);
    }
    userListWindow->refresh();
    userListWindow->show();
    userListWindow->raise();
}

void MainWindow::onChartClicked() {
    if (!chartWindow) {
        chartWindow = new ChartWindow(services);
    }
    chartWindow->refresh();
    chartWindow->show();
    chartWindow->raise();
}
