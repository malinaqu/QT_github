#include "figure.h"

Figure::Figure(const QString &name)
{
    figureName = name;

    setFlags(QGraphicsItem::ItemIsMovable |
             QGraphicsItem::ItemIsSelectable |
             QGraphicsItem::ItemIsFocusable);
}

Figure::~Figure()
{
}

double Figure::area() const
{
    return 0;
}

double Figure::perimeter() const
{
    return 0;
}

QPointF Figure::localCenter() const
{
    return boundingRect().center();
}

QPointF Figure::centerMass() const
{
    return mapToScene(localCenter());
}

void Figure::moveCenterTo(const QPointF &newCenter)
{
    QPointF oldCenter = centerMass();
    QPointF difference = newCenter - oldCenter;
    moveBy(difference.x(), difference.y());
}

QString Figure::typeName() const
{
    return figureName;
}

QString Figure::infoString() const
{
    QPointF center = centerMass();

    QString text;

    text += "Тип фигуры: " + typeName() + "\n";
    text += "Площадь: " + QString::number(area(), 'f', 2) + "\n";
    text += "Периметр: " + QString::number(perimeter(), 'f', 2) + "\n";
    text += "Центр масс: X = " + QString::number(center.x(), 'f', 2)
            + ", Y = " + QString::number(center.y(), 'f', 2) + "\n";

    return text;
}
