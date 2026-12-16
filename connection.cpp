#include "connection.h"
#include "shapes.h"

#include <QPen>

Connection::Connection(Shape *first, Shape *second)
    : m_first(first), m_second(second)
{
    setPen(QPen(QColor("#64748B"), 2));
    setZValue(0);
    updatePosition();
}

Shape *Connection::first() const
{
    return m_first;
}

Shape *Connection::second() const
{
    return m_second;
}

void Connection::updatePosition()
{
    setLine(QLineF(m_first->scenePos(),
                   m_second->scenePos()));
}

bool Connection::contains(Shape *figure) const
{
    return m_first == figure || m_second == figure;
}
