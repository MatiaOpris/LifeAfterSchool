#pragma once
#include "../service/services.h"
#include "chartWindow.h"
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>
#include <vector>

class AdminWindow : public QWidget {
    Q_OBJECT

private:
    Services& services;
    ChartWindow* chartWindow = nullptr;
    std::vector<Event> displayedEvents;

    QLineEdit* filterEdit;
    QListWidget* eventsListWidget;

    QLineEdit* typeEdit;
    QLineEdit* descriptionEdit;
    QLineEdit* dateEdit;
    QLineEdit* timeEdit;
    QLineEdit* peopleEdit;
    QLineEdit* linkEdit;

    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* updateButton;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* chartButton;
    QPushButton* closeButton;

    void setupUI();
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
