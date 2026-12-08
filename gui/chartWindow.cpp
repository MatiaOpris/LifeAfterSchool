#include "chartWindow.h"
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>
#include <vector>

ChartWidget::ChartWidget(const Services& services, QWidget* parent)
    : QWidget(parent), services(services) {
    setMinimumSize(520, 360);
}

void ChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor("#1E1E1E"));

    const auto counts = services.getEventCountsByType();
    if (counts.empty()) {
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "No events to display.");
        return;
    }

    int maxCount = 1;
    for (const auto& [type, count] : counts) {
        maxCount = std::max(maxCount, count);
    }

    const int leftMargin = 50;
    const int rightMargin = 30;
    const int topMargin = 45;
    const int bottomMargin = 60;
    const int chartWidth = width() - leftMargin - rightMargin;
    const int chartHeight = height() - topMargin - bottomMargin;

    painter.setPen(Qt::white);
    QFont titleFont = painter.font();
    titleFont.setPointSize(13);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(0, 10, width(), 28, Qt::AlignCenter, "Events Distribution by Type");

    QFont labelFont = painter.font();
    labelFont.setPointSize(9);
    labelFont.setBold(false);
    painter.setFont(labelFont);

    // Axes
    painter.setPen(QPen(QColor("#CCCCCC"), 2));
    painter.drawLine(leftMargin, topMargin, leftMargin, topMargin + chartHeight);
    painter.drawLine(leftMargin, topMargin + chartHeight, leftMargin + chartWidth, topMargin + chartHeight);

    const std::vector<QColor> palette = {
        QColor("#4FC3F7"), QColor("#81C784"), QColor("#FFB74D"),
        QColor("#E57373"), QColor("#BA68C8"), QColor("#4DB6AC")
    };

    const int n = static_cast<int>(counts.size());
    const int slotWidth = std::max(20, chartWidth / n);
    const int barWidth = std::max(16, static_cast<int>(slotWidth * 0.6));

    int idx = 0;
    for (const auto& [type, count] : counts) {
        int barHeight = static_cast<int>((static_cast<double>(count) / maxCount) * (chartHeight - 10));
        int x = leftMargin + idx * slotWidth + (slotWidth - barWidth) / 2;
        int y = topMargin + chartHeight - barHeight;

        QColor barColor = palette[static_cast<size_t>(idx) % palette.size()];
        painter.setBrush(barColor);
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(x, y, barWidth, barHeight, 4, 4);

        painter.setPen(Qt::white);
        painter.drawText(x, y - 20, barWidth, 18, Qt::AlignCenter, QString::number(count));
        painter.drawText(leftMargin + idx * slotWidth, topMargin + chartHeight + 6,
                         slotWidth, 40, Qt::AlignHCenter | Qt::TextWordWrap,
                         QString::fromStdString(type));
        ++idx;
    }
}

ChartWindow::ChartWindow(const Services& services, QWidget* parent) : QWidget(parent) {
    setWindowTitle("Event Statistics Chart");
    resize(560, 440);

    auto* layout = new QVBoxLayout(this);
    chartWidget = new ChartWidget(services, this);
    auto* closeButton = new QPushButton("Close", this);

    layout->addWidget(chartWidget);
    layout->addWidget(closeButton);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);
}

void ChartWindow::refresh() {
    chartWidget->update();
}
