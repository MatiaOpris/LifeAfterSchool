#include "adminWindow.h"
#include "../domain/exceptions.h"
#include <QFormLayout>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QMessageBox>
#include <QShortcut>
#include <QVBoxLayout>

AdminWindow::AdminWindow(Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    setWindowTitle("Admin Mode - Life After School");
    resize(850, 520);
    setupUI();
    connectSignals();
    populateList();
}

void AdminWindow::setupUI() {
    auto* mainLayout = new QHBoxLayout(this);

    // Left: filter + list
    auto* leftLayout = new QVBoxLayout();
    filterEdit = new QLineEdit(this);
    filterEdit->setPlaceholderText("Search by type, description, or date...");
    leftLayout->addWidget(new QLabel("Events:", this));
    leftLayout->addWidget(filterEdit);

    eventsListWidget = new QListWidget(this);
    eventsListWidget->setAlternatingRowColors(true);
    leftLayout->addWidget(eventsListWidget);
    mainLayout->addLayout(leftLayout, 3);

    // Right: form + action buttons
    auto* rightLayout = new QVBoxLayout();
    auto* formLayout = new QFormLayout();

    typeEdit = new QLineEdit(this);
    descriptionEdit = new QLineEdit(this);
    dateEdit = new QLineEdit(this);
    dateEdit->setPlaceholderText("YYYY-MM-DD");
    timeEdit = new QLineEdit(this);
    timeEdit->setPlaceholderText("HH:MM");
    peopleEdit = new QLineEdit(this);
    linkEdit = new QLineEdit(this);
    linkEdit->setPlaceholderText("https://...");

    formLayout->addRow("Type:", typeEdit);
    formLayout->addRow("Description:", descriptionEdit);
    formLayout->addRow("Date:", dateEdit);
    formLayout->addRow("Time:", timeEdit);
    formLayout->addRow("People:", peopleEdit);
    formLayout->addRow("Link:", linkEdit);
    rightLayout->addLayout(formLayout);

    auto* crudLayout = new QHBoxLayout();
    addButton = new QPushButton("Add Event", this);
    addButton->setProperty("variant", "success");
    updateButton = new QPushButton("Update", this);
    updateButton->setProperty("variant", "primary");
    deleteButton = new QPushButton("Delete", this);
    deleteButton->setProperty("variant", "danger");
    crudLayout->addWidget(addButton);
    crudLayout->addWidget(updateButton);
    crudLayout->addWidget(deleteButton);
    rightLayout->addLayout(crudLayout);

    auto* undoRedoLayout = new QHBoxLayout();
    undoButton = new QPushButton("Undo (Ctrl+Z)", this);
    redoButton = new QPushButton("Redo (Ctrl+Y)", this);
    undoRedoLayout->addWidget(undoButton);
    undoRedoLayout->addWidget(redoButton);
    rightLayout->addLayout(undoRedoLayout);

    auto* bottomLayout = new QHBoxLayout();
    chartButton = new QPushButton("Show Chart", this);
    closeButton = new QPushButton("Close", this);
    bottomLayout->addWidget(chartButton);
    bottomLayout->addWidget(closeButton);
    rightLayout->addLayout(bottomLayout);

    rightLayout->addStretch();
    mainLayout->addLayout(rightLayout, 2);
}

void AdminWindow::connectSignals() {
    connect(filterEdit, &QLineEdit::textChanged, this, &AdminWindow::onFilterChanged);
    connect(eventsListWidget, &QListWidget::currentRowChanged, this, &AdminWindow::onItemSelected);
    connect(addButton, &QPushButton::clicked, this, &AdminWindow::onAddClicked);
    connect(deleteButton, &QPushButton::clicked, this, &AdminWindow::onDeleteClicked);
    connect(updateButton, &QPushButton::clicked, this, &AdminWindow::onUpdateClicked);
    connect(undoButton, &QPushButton::clicked, this, &AdminWindow::onUndoClicked);
    connect(redoButton, &QPushButton::clicked, this, &AdminWindow::onRedoClicked);
    connect(chartButton, &QPushButton::clicked, this, &AdminWindow::onChartClicked);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    auto* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    connect(undoShortcut, &QShortcut::activated, this, &AdminWindow::onUndoClicked);

    auto* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    connect(redoShortcut, &QShortcut::activated, this, &AdminWindow::onRedoClicked);
}

void AdminWindow::populateList() {
    eventsListWidget->clear();
    displayedEvents = services.filterEvents(filterEdit->text().toStdString());
    for (const Event& event : displayedEvents) {
        eventsListWidget->addItem(QString::fromStdString(event.toString()));
    }
    undoButton->setEnabled(services.canUndo());
    redoButton->setEnabled(services.canRedo());
    if (chartWindow && chartWindow->isVisible()) {
        chartWindow->refresh();
    }
}

Event AdminWindow::readEventFromForm() const {
    bool ok = false;
    int people = peopleEdit->text().toInt(&ok);
    if (!ok) {
        throw ValidationException("Number of people must be a valid integer");
    }
    return Event(
        typeEdit->text().toStdString(),
        descriptionEdit->text().toStdString(),
        dateEdit->text().toStdString(),
        timeEdit->text().toStdString(),
        people,
        linkEdit->text().toStdString()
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
    typeEdit->setText(QString::fromStdString(e.getType()));
    descriptionEdit->setText(QString::fromStdString(e.getDescription()));
    dateEdit->setText(QString::fromStdString(e.getDate()));
    timeEdit->setText(QString::fromStdString(e.getTime()));
    peopleEdit->setText(QString::number(e.getNumberOfPeople()));
    linkEdit->setText(QString::fromStdString(e.getLink()));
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
    int row = eventsListWidget->currentRow();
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
    int row = eventsListWidget->currentRow();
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
