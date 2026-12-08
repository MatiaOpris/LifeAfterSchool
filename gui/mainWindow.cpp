#include "mainWindow.h"
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      eventRepo("repository.txt"),
      userRepo(),
      services(eventRepo, userRepo) {
    services.initialiseTenElements();
    services.clearUserEventFiles();
    setupUI();
    connectSignals();
    setWindowTitle("Life After School - Event Management");
    resize(460, 460);
}

void MainWindow::setupUI() {
    auto* centralWidget = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(centralWidget);

    auto* titleLabel = new QLabel("LIFE AFTER SCHOOL", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    auto* subtitleLabel = new QLabel("Manage your events efficiently", this);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(subtitleLabel);

    auto* fileGroup = new QGroupBox("Select Export File Format", this);
    auto* fileLayout = new QHBoxLayout(fileGroup);
    htmlFileButton = new QPushButton("HTML (Default)", this);
    csvFileButton = new QPushButton("CSV", this);
    fileLayout->addWidget(htmlFileButton);
    fileLayout->addWidget(csvFileButton);
    mainLayout->addWidget(fileGroup);

    auto* modeGroup = new QGroupBox("Application Modes & Views", this);
    auto* modeLayout = new QVBoxLayout(modeGroup);
    adminButton = new QPushButton("Admin Mode", this);
    userButton = new QPushButton("User Mode", this);
    userTableViewButton = new QPushButton("User Event List (Table View)", this);
    chartButton = new QPushButton("Events Chart", this);
    exitButton = new QPushButton("Exit", this);

    modeLayout->addWidget(adminButton);
    modeLayout->addWidget(userButton);
    modeLayout->addWidget(userTableViewButton);
    modeLayout->addWidget(chartButton);
    modeLayout->addWidget(exitButton);
    mainLayout->addWidget(modeGroup);

    setCentralWidget(centralWidget);
}

void MainWindow::connectSignals() {
    connect(htmlFileButton, &QPushButton::clicked, this, &MainWindow::onHtmlClicked);
    connect(csvFileButton, &QPushButton::clicked, this, &MainWindow::onCsvClicked);
    connect(adminButton, &QPushButton::clicked, this, &MainWindow::onAdminClicked);
    connect(userButton, &QPushButton::clicked, this, &MainWindow::onUserClicked);
    connect(userTableViewButton, &QPushButton::clicked, this, &MainWindow::onUserTableViewClicked);
    connect(chartButton, &QPushButton::clicked, this, &MainWindow::onChartClicked);
    connect(exitButton, &QPushButton::clicked, this, &QWidget::close);
}

void MainWindow::onHtmlClicked() {
    services.setFileType("html");
    QMessageBox::information(this, "File Format", "User events will be exported to HTML.");
}

void MainWindow::onCsvClicked() {
    services.setFileType("csv");
    QMessageBox::information(this, "File Format", "User events will be exported to CSV.");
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
