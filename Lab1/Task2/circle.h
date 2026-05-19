#ifndef CIRCLE_H
#define CIRCLE_H

#include "figure.h"

class Circle : public Figure
{
public:
    Circle();

    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

    double area() const override;
    double perimeter() const override;
    QPointF localCenter() const override;

private:
    double radius;
};

#endif // CIRCLE_H
