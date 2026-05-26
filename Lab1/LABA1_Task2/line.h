#ifndef LINE_H
#define LINE_H

#include "figure.h"

class Line : public Figure
{
public:
    Line();

    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

    double area() const override;
    double perimeter() const override;
    QPointF localCenter() const override;

private:
    QPointF p1;
    QPointF p2;
};

#endif // LINE_H
