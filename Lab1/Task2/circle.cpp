#include "circle.h"
#include <QtMath>

Circle::Circle()
    : Figure("Круг")
{
    radius = 50;
}

QRectF Circle::boundingRect() const
{
    return QRectF(-radius, -radius, radius * 2, radius * 2);
}

void Circle::paint(QPainter *painter,
                   const QStyleOptionGraphicsItem *option,
                   QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    QPen pen(Qt::black);
    pen.setWidth(2);

    painter->setPen(pen);
    painter->setBrush(QBrush(Qt::blue));
    painter->drawEllipse(boundingRect());
}

double Circle::area() const
{
    return M_PI * radius * radius;
}

double Circle::perimeter() const
{
    return 2 * M_PI * radius;
}

QPointF Circle::localCenter() const
{
    return QPointF(0, 0);
}
