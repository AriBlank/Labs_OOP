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
    Qt::PenStyle penStyle = Qt::SolidLine;
    int shapeWidth = 2;
    QPoint startPoint;
    QPoint lastPoint;
    public:
    virtual void draw(QPainter *painter)=0;
    Shapes(QPoint sp, QPoint ep);
    virtual ~Shapes();
    void setPenStyle(Qt::PenStyle style);
};

class PointShape : public Shapes {
    public:
    void draw(QPainter *painter) override;
    PointShape(QPoint sp);
};

class LineShape : virtual public Shapes {
   public:
    void draw(QPainter *painter) override;
    LineShape(QPoint sp, QPoint ep);
};

class RectShape : virtual public Shapes {
    public:
    void draw(QPainter *painter) override;
    RectShape(QPoint sp, QPoint ep);
};

class EllipseShape : virtual public Shapes {
    public:
    void draw(QPainter *painter) override;
    EllipseShape(QPoint sp, QPoint ep);
    static QPoint rightBottomPoint(QPoint sp, QPoint ep);
};

class EllipseLineShape : public EllipseShape, public LineShape{
    public:
    EllipseLineShape(QPoint sp, QPoint ep);
    void draw(QPainter *painter) override;
};

class CubeShape : public RectShape, public LineShape {
    public:
    CubeShape(QPoint sp, QPoint ep);
    void draw (QPainter *painter) override;
};