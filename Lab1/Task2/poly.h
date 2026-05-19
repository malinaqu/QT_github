#ifndef POLY_H
#define POLY_H

#include "figure.h"
#include <QPolygonF>
#include <QColor>

class Poly : public Figure
{
public:
    Poly();
    Poly(const QPolygonF &points, const QString &name, const QColor &color);

    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

    double area() const override;
    double perimeter() const override;
    QPointF localCenter() const override;

protected:
    QPolygonF polygon;
    QColor fillColor;
};

#endif // POLY_H
