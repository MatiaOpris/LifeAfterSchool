#pragma once
#include "../service/services.h"
#include <QAbstractTableModel>

class UserEventsModel : public QAbstractTableModel {
    Q_OBJECT

private:
    Services& services;

public:
    explicit UserEventsModel(Services& services, QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void refresh();
};
