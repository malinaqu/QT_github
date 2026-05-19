#ifndef RECT_H
#define RECT_H

#include <QGraphicsItem>
#include <QPainter>
#include <QGraphicsScene>

class Rect : public QGraphicsItem
{
public:
    Rect();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setSpeed(qreal value);
    qreal getSpeed() const;

protected:
    void advance(int phase) override;

    qreal speed;

    void DoCollision();
};

#endif // RECT_H
