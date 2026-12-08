#pragma once
#include "../service/services.h"
#include "chartWindow.h"
#include "ui_adminWindow.h"
#include <QWidget>
#include <vector>

class AdminWindow : public QWidget {
    Q_OBJECT

private:
    Ui::AdminWindowClass ui;
    Services& services;
    ChartWindow* chartWindow = nullptr;
    std::vector<Event> displayedEvents;

    void connectSignals();
    void populateList();
    Event readEventFromForm() const;

public:
    explicit AdminWindow(Services& services, QWidget* parent = nullptr);
    ~AdminWindow() override = default;

private slots:
    void onFilterChanged(const QString& text);
    void onItemSelected(int row);
    void onAddClicked();
    void onDeleteClicked();
    void onUpdateClicked();
    void onUndoClicked();
    void onRedoClicked();
    void onChartClicked();
};
