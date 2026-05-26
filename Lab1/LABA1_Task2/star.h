#ifndef STAR_H
#define STAR_H

#include "poly.h"

class Star : public Poly
{
public:
    Star();

private:
    static QPolygonF createStar();
};

#endif // STAR_H
