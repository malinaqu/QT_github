#ifndef FIGURE_H
#define FIGURE_H

#include <QGraphicsItem>
#include <QPainter>
#include <QString>
#include <QPointF>

class Figure : public QGraphicsItem
{
public:
    Figure(const QString &name = "Figure");
    virtual ~Figure();

    virtual double area() const;
    virtual double perimeter() const;
    virtual QPointF localCenter() const;

    QPointF centerMass() const;
    void moveCenterTo(const QPointF &newCenter);

    QString typeName() const;
    virtual QString infoString() const;

protected:
    QString figureName;
};

#endif // FIGURE_H
