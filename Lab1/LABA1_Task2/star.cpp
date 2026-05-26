#include "star.h"
#include <QtMath>
#include <cmath>

QPolygonF Star::createStar()
{
    QPolygonF points;

    const int rays = 5;
    const double outerRadius = 70;
    const double innerRadius = 30;

    for (int i = 0; i < rays * 2; i++)
    {
        double radius;

        if (i % 2 == 0)
            radius = outerRadius;
        else
            radius = innerRadius;

        double angle = qDegreesToRadians(-90.0 + i * 36.0);

        points << QPointF(std::cos(angle) * radius,
                          std::sin(angle) * radius);
    }

    return points;
}

Star::Star()
    : Poly(createStar(),
           "Пятиконечная звезда",
           QColor(255, 230, 0))
{
}
