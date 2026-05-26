#include "line.h"
#include <cmath>

Line::Line()
    : Figure("Линия")
{
    p1 = QPointF(-70, 0);
    p2 = QPointF(70, 0);
}

QRectF Line::boundingRect() const
{
    return QRectF(-75, -5, 150, 10);
}

void Line::paint(QPainter *painter,
                 const QStyleOptionGraphicsItem *option,
                 QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPen pen(Qt::black);
    pen.setWidth(3);

    painter->setPen(pen);
    painter->drawLine(p1, p2);
}

double Line::area() const
{
    return 0;
}

double Line::perimeter() const
{
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();

    return std::sqrt(dx * dx + dy * dy);
}

QPointF Line::localCenter() const
{
    return QPointF((p1.x() + p2.x()) / 2.0,
                   (p1.y() + p2.y()) / 2.0);
}
