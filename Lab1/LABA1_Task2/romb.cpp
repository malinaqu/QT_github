#include "romb.h"

Romb::Romb()
    : Poly(QPolygonF()
               << QPointF(0, -65)
               << QPointF(85, 0)
               << QPointF(0, 65)
               << QPointF(-85, 0),
           "Ромб",
           QColor(210, 120, 255))
{
}
