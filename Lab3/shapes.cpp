#include "shapes.h"
#include <QPen>

Shapes::~Shapes(){}
Shapes::Shapes(QPoint sp, QPoint ep){
    startPoint = sp;
    lastPoint = ep;
}


PointShape::PointShape(QPoint sp) : Shapes(sp, sp){}
void PointShape::draw(QPainter *painter){
    painter->setPen(QPen(shapeColor, shapeWidth, Qt::SolidLine));
    painter->drawPoint(startPoint);
}


LineShape::LineShape(QPoint sp, QPoint ep) : Shapes(sp, ep){}
void LineShape::draw(QPainter *painter){
    painter->setPen(QPen(shapeColor, shapeWidth, Qt::SolidLine));
    painter->drawLine(startPoint, lastPoint);
}


QPoint EllipseShape::rightBottomPoint(QPoint sp, QPoint ep){
    QPoint newSp((sp.rx() - (ep.rx() - sp.rx())), (sp.ry() - (ep.ry() - sp.ry())));
    return newSp;
}
RectShape::RectShape(QPoint sp, QPoint ep):Shapes(sp, ep){}
void RectShape::draw(QPainter *painter){
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(shapeColor, shapeWidth, Qt::SolidLine));
    painter->drawRect((QRectF(startPoint, lastPoint)).normalized());
}


EllipseShape::EllipseShape(QPoint sp, QPoint ep) : Shapes(rightBottomPoint(sp, ep), ep){}
void EllipseShape::draw(QPainter *painter){
    painter->setBrush(QColor(157, 199, 129));
    painter->setPen(QPen(shapeColor, shapeWidth, Qt::SolidLine));
    painter->drawEllipse((QRectF(lastPoint, startPoint)).normalized());
}