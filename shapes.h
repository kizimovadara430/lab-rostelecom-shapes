#pragma once

#include <QGraphicsItem>
#include <QPainterPath>
#include <QColor>
#include <QString>
#include <functional>
#include <QVariant>

class Shape : public QGraphicsItem
{
public:
    Shape(int id, int width, int height, const QColor &color);

    void setPositionChanged(
        const std::function<void()> &callback);

    int id() const;
    int width() const;
    int height() const;

    virtual QString typeName() const = 0;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

protected:
    QVariant itemChange(GraphicsItemChange change,
                        const QVariant &value) override;

    virtual QPainterPath geometry() const = 0;
    QRectF figureRect() const;

private:
    int m_id;
    int m_width;
    int m_height;
    QColor m_color;
    std::function<void()> positionChanged;
};

class RectangleShape : public Shape
{
public:
    RectangleShape(int id, int width, int height);
    QString typeName() const override;

protected:
    QPainterPath geometry() const override;
};

class EllipseShape : public Shape
{
public:
    EllipseShape(int id, int width, int height);
    QString typeName() const override;

protected:
    QPainterPath geometry() const override;
};

class PolygonShape : public Shape
{
public:
    PolygonShape(int id, int width, int height);
    QString typeName() const override;

protected:
    QPainterPath geometry() const override;
};
