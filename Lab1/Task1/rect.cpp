#include "rect.h"

Rect::Rect()
{
    speed = 5;
}

QRectF Rect::boundingRect() const
{
    return QRectF(-60, -30, 120, 60);
}

void Rect::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    QPen pen(Qt::black);
    pen.setWidth(2);
    painter->setPen(pen);

    painter->setBrush(QBrush(Qt::green));
    painter->drawRect(-50, -25, 100, 50);
}

void Rect::advance(int phase)
{
    if (!phase)
        return;

    setPos(mapToParent(speed, 0));

    if (scene() && !scene()->collidingItems(this).isEmpty())
    {
        DoCollision();
    }
}

void Rect::DoCollision()
{
    setPos(0, 0);
}

void Rect::setSpeed(qreal value)
{
    speed = value;
}

qreal Rect::getSpeed() const
{
    return speed;
}
