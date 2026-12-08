#pragma once
#include "../service/services.h"
#include "ui_chartWindow.h"
#include <QWidget>

class ChartWidget : public QWidget {
    Q_OBJECT

private:
    const Services& services;

public:
    explicit ChartWidget(const Services& services, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
};

class ChartWindow : public QWidget {
    Q_OBJECT

private:
    Ui::ChartWindowClass ui;
    ChartWidget* chartWidget;

public:
    explicit ChartWindow(const Services& services, QWidget* parent = nullptr);
    void refresh();
};
