#include "square.h"

Square::Square()
    : Poly(QPolygonF()
               << QPointF(-50, -50)
               << QPointF(50, -50)
               << QPointF(50, 50)
               << QPointF(-50, 50),
           "Квадрат",
           QColor(160, 160, 70))
{
}
