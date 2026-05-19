#include "rectan.h"

Rectan::Rectan()
    : Poly(QPolygonF()
               << QPointF(-75, -40)
               << QPointF(75, -40)
               << QPointF(75, 40)
               << QPointF(-75, 40),
           "Прямоугольник",
           QColor(100, 200, 100))
{
}
