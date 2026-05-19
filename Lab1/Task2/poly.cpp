#include "poly.h"
#include <cmath>
#include <QtMath>

Poly::Poly()
    : Figure("Шестиугольник")
{
    fillColor = QColor(255, 170, 0);

    const double radius = 55;

    for (int i = 0; i < 6; i++)
    {
        double angle = qDegreesToRadians(60.0 * i - 30.0);
        polygon << QPointF(std::cos(angle) * radius,
                           std::sin(angle) * radius);
    }
}

Poly::Poly(const QPolygonF &points, const QString &name, const QColor &color)
    : Figure(name)
{
    polygon = points;
    fillColor = color;
}

QRectF Poly::boundingRect() const
{
    return polygon.boundingRect().adjusted(-3, -3, 3, 3);
}

void Poly::paint(QPainter *painter,
                 const QStyleOptionGraphicsItem *option,
                 QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    QPen pen(Qt::black);
    pen.setWidth(2);

    painter->setPen(pen);
    painter->setBrush(QBrush(fillColor));
    painter->drawPolygon(polygon);
}

double Poly::area() const
{
    if (polygon.size() < 3)
        return 0;

    double result = 0;

    for (int i = 0; i < polygon.size(); i++)
    {
        QPointF p1 = polygon[i];
        QPointF p2 = polygon[(i + 1) % polygon.size()];

        result += p1.x() * p2.y() - p2.x() * p1.y();
    }

    return std::abs(result) / 2.0;
}

double Poly::perimeter() const
{
    if (polygon.size() < 2)
        return 0;

    double result = 0;

    for (int i = 0; i < polygon.size(); i++)
    {
        QPointF p1 = polygon[i];
        QPointF p2 = polygon[(i + 1) % polygon.size()];

        double dx = p2.x() - p1.x();
        double dy = p2.y() - p1.y();

        result += std::sqrt(dx * dx + dy * dy);
    }

    return result;
}

QPointF Poly::localCenter() const
{
    if (polygon.isEmpty())
        return QPointF(0, 0);

    double signedArea = 0;
    double cx = 0;
    double cy = 0;

    for (int i = 0; i < polygon.size(); i++)
    {
        QPointF p1 = polygon[i];
        QPointF p2 = polygon[(i + 1) % polygon.size()];

        double factor = p1.x() * p2.y() - p2.x() * p1.y();

        signedArea += factor;
        cx += (p1.x() + p2.x()) * factor;
        cy += (p1.y() + p2.y()) * factor;
    }

    signedArea *= 0.5;

    if (std::abs(signedArea) < 0.0001)
    {
        QPointF sum(0, 0);

        for (const QPointF &point : polygon)
            sum += point;

        return sum / polygon.size();
    }

    cx = cx / (6.0 * signedArea);
    cy = cy / (6.0 * signedArea);

    return QPointF(cx, cy);
}
