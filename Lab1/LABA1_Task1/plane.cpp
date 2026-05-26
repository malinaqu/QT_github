#include "plane.h"

Plane::Plane()
    : Rect()
{
    chassis = false;
    speed = 5;
}

QRectF Plane::boundingRect() const
{
    return QRectF(-130, -80, 260, 160);
}

void Plane::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    QPen pen(Qt::black);
    pen.setWidth(2);
    painter->setPen(pen);

    // корпус самолёта
    QPolygonF body;
    body << QPointF(-100, 0)
         << QPointF(-60, -25)
         << QPointF(60, -25)
         << QPointF(120, 0)
         << QPointF(60, 25)
         << QPointF(-60, 25);

    painter->setBrush(QBrush(Qt::cyan));
    painter->drawPolygon(body);

    // нос самолёта
    QPolygonF nose;
    nose << QPointF(60, -25)
         << QPointF(120, 0)
         << QPointF(60, 25);

    painter->setBrush(QBrush(Qt::blue));
    painter->drawPolygon(nose);

    // верхнее крыло
    QPolygonF wingTop;
    wingTop << QPointF(-20, -20)
            << QPointF(25, -20)
            << QPointF(0, -70);

    painter->setBrush(QBrush(Qt::gray));
    painter->drawPolygon(wingTop);

    // нижнее крыло
    QPolygonF wingBottom;
    wingBottom << QPointF(-20, 20)
               << QPointF(25, 20)
               << QPointF(0, 70);

    painter->setBrush(QBrush(Qt::gray));
    painter->drawPolygon(wingBottom);

    // хвост
    QPolygonF tail;
    tail << QPointF(-90, -20)
         << QPointF(-115, -55)
         << QPointF(-65, -25);

    painter->setBrush(QBrush(Qt::darkBlue));
    painter->drawPolygon(tail);

    // окна
    painter->setBrush(QBrush(Qt::white));
    painter->drawEllipse(QPointF(-30, -8), 6, 6);
    painter->drawEllipse(QPointF(-5, -8), 6, 6);
    painter->drawEllipse(QPointF(20, -8), 6, 6);

    // шасси
    if (chassis)
    {
        QPen chassisPen(Qt::black);
        chassisPen.setWidth(3);
        painter->setPen(chassisPen);

        painter->drawLine(QPointF(-35, 25), QPointF(-35, 45));
        painter->drawLine(QPointF(35, 25), QPointF(35, 45));

        painter->setBrush(QBrush(Qt::black));
        painter->drawEllipse(QPointF(-35, 50), 8, 8);
        painter->drawEllipse(QPointF(35, 50), 8, 8);
    }
}

void Plane::advance(int phase)
{
    if (!phase)
        return;

    if (x() > 250)
    {
        showChassis();
        setPos(mapToParent(speed, 1));
    }
    else
    {
        setPos(mapToParent(speed, 0));
    }

    if (scene() && !scene()->collidingItems(this).isEmpty())
    {
        setPos(0, 0);
        hideChassis();
    }
}

void Plane::showChassis()
{
    chassis = true;
    update();
}

void Plane::hideChassis()
{
    chassis = false;
    update();
}

bool Plane::isChassisVisible() const
{
    return chassis;
}

void Plane::setChassisVisible(bool value)
{
    chassis = value;
    update();
}
