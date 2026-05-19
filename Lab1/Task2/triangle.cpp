#include "triangle.h"

Triangle::Triangle()
    : Poly(QPolygonF()
               << QPointF(0, -60)
               << QPointF(-65, 55)
               << QPointF(65, 55),
           "Треугольник",
           QColor(255, 80, 80))
{
}
