#include "userEventsModel.h"

UserEventsModel::UserEventsModel(Services& services, QObject* parent)
    : QAbstractTableModel(parent), services(services) {}

int UserEventsModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return static_cast<int>(services.displayUserEvents().size());
}

int UserEventsModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return 6;
}

QVariant UserEventsModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid()) return {};
    const auto& events = services.displayUserEvents();
    if (index.row() < 0 || index.row() >= static_cast<int>(events.size())) return {};

    const Event& event = events[static_cast<size_t>(index.row())];
    if (role == Qt::DisplayRole || role == Qt::UserRole) {
        switch (index.column()) {
            case 0: return QString::fromStdString(event.getType());
            case 1: return QString::fromStdString(event.getDescription());
            case 2: return QString::fromStdString(event.getDate());
            case 3: return QString::fromStdString(event.getTime());
            case 4: return event.getNumberOfPeople();
            case 5: return QString::fromStdString(event.getLink());
            default: return {};
        }
    }
    return {};
}

QVariant UserEventsModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return {};
    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Type";
            case 1: return "Description";
            case 2: return "Date";
            case 3: return "Time";
            case 4: return "People";
            case 5: return "Link";
            default: return {};
        }
    }
    return section + 1;
}

void UserEventsModel::refresh() {
    beginResetModel();
    endResetModel();
}
