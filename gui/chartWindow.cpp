#include "chartWindow.h"
#include <QPainter>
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

    painter.fillRect(rect(), QColor("#0F172A"));

    const auto counts = services.getEventCountsByType();
    if (counts.empty()) {
        painter.setPen(QColor("#94A3B8"));
        painter.drawText(rect(), Qt::AlignCenter, "No events to display.");
        return;
    }

    int maxCount = 1;
    for (const auto& [type, count] : counts) {
        maxCount = std::max(maxCount, count);
    }

    const int leftMargin = 54;
    const int rightMargin = 30;
    const int topMargin = 50;
    const int bottomMargin = 62;
    const int chartWidth = width() - leftMargin - rightMargin;
    const int chartHeight = height() - topMargin - bottomMargin;

    painter.setPen(QColor("#F8FAFC"));
    QFont titleFont = painter.font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(0, 12, width(), 28, Qt::AlignCenter, "Events Distribution by Category");

    QFont labelFont = painter.font();
    labelFont.setPointSize(9);
    labelFont.setBold(false);
    painter.setFont(labelFont);

    for (int step = 0; step <= maxCount; ++step) {
        int gy = topMargin + chartHeight - static_cast<int>((static_cast<double>(step) / maxCount) * (chartHeight - 10));
        painter.setPen(QPen(QColor("#1E293B"), 1));
        painter.drawLine(leftMargin, gy, leftMargin + chartWidth, gy);
        painter.setPen(QColor("#64748B"));
        painter.drawText(8, gy - 9, leftMargin - 14, 18, Qt::AlignRight | Qt::AlignVCenter, QString::number(step));
    }

    painter.setPen(QPen(QColor("#475569"), 2));
    painter.drawLine(leftMargin, topMargin, leftMargin, topMargin + chartHeight);
    painter.drawLine(leftMargin, topMargin + chartHeight, leftMargin + chartWidth, topMargin + chartHeight);

    const std::vector<QColor> palette = {
        QColor("#38BDF8"), QColor("#34D399"), QColor("#FBBF24"),
        QColor("#F87171"), QColor("#A78BFA"), QColor("#2DD4BF")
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
    ui.setupUi(this);

    auto* placeholderLayout = new QVBoxLayout(ui.chartPlaceholder);
    placeholderLayout->setContentsMargins(0, 0, 0, 0);
    chartWidget = new ChartWidget(services, ui.chartPlaceholder);
    placeholderLayout->addWidget(chartWidget);

    connect(ui.closeButton, &QPushButton::clicked, this, &QWidget::close);
}

void ChartWindow::refresh() {
    chartWidget->update();
}
