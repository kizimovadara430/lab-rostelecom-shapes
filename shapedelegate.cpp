#include "shapedelegate.h"

#include <QPainter>
#include <QApplication>
#include <QStyle>
#include <QPolygonF>

ShapeDelegate::ShapeDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void ShapeDelegate::paint(
    QPainter *painter,
    const QStyleOptionViewItem &option,
    const QModelIndex &index) const
{
    int count = index.data().toInt();

    QString type = index.siblingAtColumn(1)
                       .data().toString();

    int icons = 0;

    if (count >= 1 && count <= 3)
        icons = 1;
    else if (count >= 4 && count <= 10)
        icons = 2;
    else if (count > 10)
        icons = 3;

    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);
    opt.text.clear();

    QStyle *style = opt.widget
        ? opt.widget->style()
        : QApplication::style();

    style->drawControl(
        QStyle::CE_ItemViewItem,
        &opt, painter, opt.widget);

    if (icons == 0)
        return;

    painter->save();
    painter->setClipRect(option.rect);
    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(QPen(QColor("#374151"), 1.5));

    int totalWidth = icons * 24 + (icons - 1) * 8;
    int x = option.rect.center().x() - totalWidth / 2;
    int y = option.rect.center().y() - 10;

    for (int i = 0; i < icons; ++i) {
        QRectF rect(x + i * 32, y, 24, 20);

        if (type == "Прямоугольник") {
            painter->setBrush(QColor("#B8D8F8"));
            painter->drawRect(rect);
        }
        else if (type == "Эллипс") {
            painter->setBrush(QColor("#BDE5C8"));
            painter->drawEllipse(rect);
        }
        else if (type == "Многоугольник") {
            painter->setBrush(QColor("#DAC4F2"));

            QPolygonF polygon;
            polygon
                << QPointF(rect.center().x(), rect.top())
                << QPointF(rect.right(), rect.top() + 8)
                << QPointF(rect.right() - 5, rect.bottom())
                << QPointF(rect.left() + 5, rect.bottom())
                << QPointF(rect.left(), rect.top() + 8);

            painter->drawPolygon(polygon);
        }
    }

    painter->restore();
}

QSize ShapeDelegate::sizeHint(
    const QStyleOptionViewItem &option,
    const QModelIndex &index) const
{
    QSize size = QStyledItemDelegate::sizeHint(
        option, index);

    return QSize(qMax(size.width(), 110),
                 qMax(size.height(), 32));
}
