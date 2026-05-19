#ifndef PLANE_H
#define PLANE_H

#include "rect.h"

class Plane : public Rect
{
public:
    Plane();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void showChassis();
    void hideChassis();

    bool isChassisVisible() const;
    void setChassisVisible(bool value);

protected:
    void advance(int phase) override;

private:
    bool chassis;
};

#endif // PLANE_H
