#include "linkDelegate.h"
#include <QDesktopServices>
#include <QMouseEvent>
#include <QPainter>
#include <QUrl>

LinkButtonDelegate::LinkButtonDelegate(QObject* parent) : QStyledItemDelegate(parent) {}

void LinkButtonDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const {
    Q_UNUSED(index);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect, option.palette.highlight());
    }

    QRect btnRect = option.rect.adjusted(6, 4, -6, -4);
    QColor bg = (option.state & QStyle::State_MouseOver) ? QColor("#FAF0D7") : QColor("#F3E7C9");
    painter->setBrush(bg);
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(btnRect, 8, 8);

    painter->setPen(QColor("#0B0C10"));
    QFont font = painter->font();
    font.setBold(true);
    painter->setFont(font);
    painter->drawText(btnRect, Qt::AlignCenter, "Open Link ↗");
    painter->restore();
}

bool LinkButtonDelegate::editorEvent(QEvent* event, QAbstractItemModel* model,
                                     const QStyleOptionViewItem& option, const QModelIndex& index) {
    Q_UNUSED(model);
    if (event->type() == QEvent::MouseButtonRelease) {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);
        if (option.rect.adjusted(6, 4, -6, -4).contains(mouseEvent->pos())) {
            const QString urlStr = index.data(Qt::UserRole).toString();
            if (!urlStr.isEmpty()) {
                QDesktopServices::openUrl(QUrl(urlStr));
            }
            return true;
        }
    }
    return false;
}

QSize LinkButtonDelegate::sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const {
    Q_UNUSED(option);
    Q_UNUSED(index);
    return QSize(110, 34);
}
