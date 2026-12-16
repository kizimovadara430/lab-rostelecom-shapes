#include "shapes.h"

#include <QPainter>
#include <QPen>
#include <QPolygonF>

Shape::Shape(int id, int width, int height,
             const QColor &color)
    : m_id(id),
      m_width(width),
      m_height(height),
      m_color(color)
{
    setFlags(ItemIsMovable |
             ItemIsSelectable |
             ItemSendsGeometryChanges);

    setZValue(1);
}

int Shape::id() const
{
    return m_id;
}

int Shape::width() const
{
    return m_width;
}

int Shape::height() const
{
    return m_height;
}

QRectF Shape::figureRect() const
{
    return QRectF(-m_width / 2.0,
                  -m_height / 2.0,
                  m_width, m_height);
}

QRectF Shape::boundingRect() const
{
    return figureRect().adjusted(-3, -3, 3, 3);
}

QPainterPath Shape::shape() const
{
    return geometry();
}

void Shape::paint(QPainter *painter,
                  const QStyleOptionGraphicsItem *,
                  QWidget *)
{
    QPen pen(QColor("#374151"), 2);

    if (isSelected()) {
        pen.setColor(QColor("#2563eb"));
        pen.setStyle(Qt::DashLine);
    }

    painter->setPen(pen);
    painter->setBrush(m_color);
    painter->drawPath(geometry());

    painter->setPen(Qt::black);
    painter->drawText(figureRect(),
                      Qt::AlignCenter,
                      QString::number(m_id));
}

RectangleShape::RectangleShape(int id, int width, int height)
    : Shape(id, width, height, QColor("#B8D8F8"))
{
}

QString RectangleShape::typeName() const
{
    return "Прямоугольник";
}

QPainterPath RectangleShape::geometry() const
{
    QPainterPath path;
    path.addRect(figureRect());
    return path;
}

EllipseShape::EllipseShape(int id, int width, int height)
    : Shape(id, width, height, QColor("#BDE5C8"))
{
}

QString EllipseShape::typeName() const
{
    return "Эллипс";
}

QPainterPath EllipseShape::geometry() const
{
    QPainterPath path;
    path.addEllipse(figureRect());
    return path;
}

PolygonShape::PolygonShape(int id, int width, int height)
    : Shape(id, width, height, QColor("#DAC4F2"))
{
}

QString PolygonShape::typeName() const
{
    return "Многоугольник";
}

QPainterPath PolygonShape::geometry() const
{
    double w = width();
    double h = height();

    QPolygonF polygon;
    polygon << QPointF(0, -h / 2)
            << QPointF(w / 2, -h * 0.1)
            << QPointF(w * 0.3, h / 2)
            << QPointF(-w * 0.3, h / 2)
            << QPointF(-w / 2, -h * 0.1);

    QPainterPath path;
    path.addPolygon(polygon);
    path.closeSubpath();

    return path;
}

void Shape::setPositionChanged(
    const std::function<void()> &callback)
{
    positionChanged = callback;
}

QVariant Shape::itemChange(GraphicsItemChange change,
                           const QVariant &value)
{
    QVariant result = QGraphicsItem::itemChange(change, value);

    if (change == ItemPositionHasChanged && positionChanged)
        positionChanged();

    return result;
}
