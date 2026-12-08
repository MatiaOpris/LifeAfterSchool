#include "adminWindow.h"
#include "../domain/exceptions.h"
#include <QKeySequence>
#include <QMessageBox>
#include <QShortcut>

AdminWindow::AdminWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    ui.setupUi(this);
    connectSignals();
    populateList();
}

void AdminWindow::connectSignals() {
    connect(ui.filterEdit, &QLineEdit::textChanged, this, &AdminWindow::onFilterChanged);
    connect(ui.eventsListWidget, &QListWidget::currentRowChanged, this, &AdminWindow::onItemSelected);
    connect(ui.addButton, &QPushButton::clicked, this, &AdminWindow::onAddClicked);
    connect(ui.deleteButton, &QPushButton::clicked, this, &AdminWindow::onDeleteClicked);
    connect(ui.updateButton, &QPushButton::clicked, this, &AdminWindow::onUpdateClicked);
    connect(ui.undoButton, &QPushButton::clicked, this, &AdminWindow::onUndoClicked);
    connect(ui.redoButton, &QPushButton::clicked, this, &AdminWindow::onRedoClicked);
    connect(ui.chartButton, &QPushButton::clicked, this, &AdminWindow::onChartClicked);
    connect(ui.closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &AdminWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &AdminWindow::onRedoClicked);
}

void AdminWindow::populateList() {
    ui.eventsListWidget->clear();
    displayedEvents = services.filterEvents(ui.filterEdit->text().toStdString());
    for (const Event& event : displayedEvents) {
        ui.eventsListWidget->addItem(QString::fromStdString(event.toString()));
    }
    ui.undoButton->setEnabled(services.canUndo());
    ui.redoButton->setEnabled(services.canRedo());
    if (chartWindow && chartWindow->isVisible()) {
        chartWindow->refresh();
    }
}

Event AdminWindow::readEventFromForm() const {
    bool ok = false;
    int people = ui.peopleEdit->text().toInt(&ok);
    if (!ok) {
        throw ValidationException("Number of people must be a valid integer");
    }
    return Event(
        ui.typeEdit->text().toStdString(),
        ui.descriptionEdit->text().toStdString(),
        ui.dateEdit->text().toStdString(),
        ui.timeEdit->text().toStdString(),
        people,
        ui.linkEdit->text().toStdString()
    );
}

void AdminWindow::onFilterChanged(const QString& text) {
    Q_UNUSED(text);
    populateList();
}

void AdminWindow::onItemSelected(int row) {
    if (row < 0 || row >= static_cast<int>(displayedEvents.size())) {
        return;
    }
    const Event& e = displayedEvents[static_cast<size_t>(row)];
    ui.typeEdit->setText(QString::fromStdString(e.getType()));
    ui.descriptionEdit->setText(QString::fromStdString(e.getDescription()));
    ui.dateEdit->setText(QString::fromStdString(e.getDate()));
    ui.timeEdit->setText(QString::fromStdString(e.getTime()));
    ui.peopleEdit->setText(QString::number(e.getNumberOfPeople()));
    ui.linkEdit->setText(QString::fromStdString(e.getLink()));
}

void AdminWindow::onAddClicked() {
    try {
        Event event = readEventFromForm();
        services.addElement(event);
        populateList();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.what()));
    }
}

void AdminWindow::onDeleteClicked() {
    int row = ui.eventsListWidget->currentRow();
    if (row < 0 || row >= static_cast<int>(displayedEvents.size())) {
        QMessageBox::information(this, "Delete", "Please select an event to delete.");
        return;
    }
    try {
        int repoPos = services.findPosition(displayedEvents[static_cast<size_t>(row)]);
        if (repoPos == -1) {
            throw RepositoryException("Selected event no longer exists in repository");
        }
        services.deleteElement(static_cast<size_t>(repoPos));
        populateList();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.what()));
    }
}

void AdminWindow::onUpdateClicked() {
    int row = ui.eventsListWidget->currentRow();
    if (row < 0 || row >= static_cast<int>(displayedEvents.size())) {
        QMessageBox::information(this, "Update", "Please select an event to update.");
        return;
    }
    try {
        int repoPos = services.findPosition(displayedEvents[static_cast<size_t>(row)]);
        if (repoPos == -1) {
            throw RepositoryException("Selected event no longer exists in repository");
        }
        Event updated = readEventFromForm();
        services.updateElement(updated, static_cast<size_t>(repoPos));
        populateList();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.what()));
    }
}

void AdminWindow::onUndoClicked() {
    try {
        services.undo();
        populateList();
    } catch (const std::exception& ex) {
        QMessageBox::information(this, "Undo", QString::fromStdString(ex.what()));
    }
}

void AdminWindow::onRedoClicked() {
    try {
        services.redo();
        populateList();
    } catch (const std::exception& ex) {
        QMessageBox::information(this, "Redo", QString::fromStdString(ex.what()));
    }
}

void AdminWindow::onChartClicked() {
    if (!chartWindow) {
        chartWindow = new ChartWindow(services);
    }
    chartWindow->refresh();
    chartWindow->show();
    chartWindow->raise();
}
