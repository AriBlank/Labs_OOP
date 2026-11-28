#pragma once

#include <iostream>
#include <string>
#include <QWidget>
#include <QPoint>
#include <QColor>
#include <QList>
#include <QPainter>


class Shapes{
    protected:
    QColor shapeColor = Qt::black;
    int shapeWidth = 2;
    QPoint startPoint;
    QPoint lastPoint;
    public:
    virtual void draw(QPainter *painter)=0;
    Shapes(QPoint sp, QPoint ep);
    virtual ~Shapes();
};

class PointShape : public Shapes {
    public:
    void draw(QPainter *painter) override;
    PointShape(QPoint sp);
};

class LineShape : public Shapes {
   public:
    void draw(QPainter *painter) override;
    LineShape(QPoint sp, QPoint ep);
};

class RectShape : public Shapes {
    public:
    void draw(QPainter *painter) override;
    RectShape(QPoint sp, QPoint ep);
};

class EllipseShape : public Shapes {
    public:
    void draw(QPainter *painter) override;
    EllipseShape(QPoint sp, QPoint ep);
    static QPoint rightBottomPoint(QPoint sp, QPoint ep);
};