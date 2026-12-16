#pragma once

#include <QGraphicsLineItem>

class Shape;

class Connection : public QGraphicsLineItem
{
public:
    Connection(Shape *first, Shape *second);

    Shape *first() const;
    Shape *second() const;

    void updatePosition();
    bool contains(Shape *figure) const;

private:
    Shape *m_first;
    Shape *m_second;
};
