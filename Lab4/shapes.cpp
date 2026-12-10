#include "shapes.h"
#include <QPen>

Shapes::~Shapes(){}
Shapes::Shapes(QPoint sp, QPoint ep){
    startPoint = sp;
    lastPoint = ep;
}
void Shapes::setPenStyle(Qt::PenStyle style){
    penStyle = style;
}

PointShape::PointShape(QPoint sp) : Shapes(sp, sp){}
void PointShape::draw(QPainter *painter){
    painter->setPen(QPen(shapeColor, shapeWidth, penStyle));
    painter->drawPoint(startPoint);
}


LineShape::LineShape(QPoint sp, QPoint ep) : Shapes(sp, ep){}
void LineShape::draw(QPainter *painter){
    painter->setPen(QPen(shapeColor, shapeWidth, penStyle));
    painter->drawLine(startPoint, lastPoint);
}


QPoint EllipseShape::rightBottomPoint(QPoint sp, QPoint ep){
    QPoint newSp((sp.rx() - (ep.rx() - sp.rx())), (sp.ry() - (ep.ry() - sp.ry())));
    return newSp;
}
RectShape::RectShape(QPoint sp, QPoint ep):Shapes(sp, ep){}
void RectShape::draw(QPainter *painter){
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(shapeColor, shapeWidth, penStyle));
    painter->drawRect((QRectF(startPoint, lastPoint)).normalized());
}


EllipseShape::EllipseShape(QPoint sp, QPoint ep) : Shapes(rightBottomPoint(sp, ep), ep){}
void EllipseShape::draw(QPainter *painter){
    painter->setBrush(QColor(157, 199, 129));
    painter->setPen(QPen(shapeColor, shapeWidth, penStyle));
    painter->drawEllipse((QRectF(lastPoint, startPoint)).normalized());
}

EllipseLineShape::EllipseLineShape(QPoint sp, QPoint ep):Shapes(sp, ep), EllipseShape(sp, ep), LineShape(sp, ep){}
void EllipseLineShape::draw(QPainter *painter){
    QPoint radius(5,5);

    QPoint sp = startPoint;
    QPoint ep = lastPoint;

    LineShape::draw(painter);

    startPoint = sp - radius;
    lastPoint = sp + radius;
    EllipseShape::draw(painter);

    startPoint = ep - radius;
    lastPoint = ep + radius;
    EllipseShape::draw(painter);

    startPoint = sp; 
    lastPoint = ep;
}

CubeShape::CubeShape(QPoint sp, QPoint ep):Shapes(sp, ep), RectShape(sp,ep), LineShape(sp, ep){}
void CubeShape::draw(QPainter *painter){
    QPoint sp = startPoint;
    QPoint ep = lastPoint;

    QPoint offset(20, -20);

    RectShape::draw(painter); //малювання переднього прямокутника

    startPoint = sp + offset;
    lastPoint = ep + offset;

    RectShape::draw(painter); //малювання заднього прямокутника

    lastPoint = startPoint;
    startPoint = sp;

    LineShape::draw(painter);//малювання лінії між лівими верхніми кутами прямокутників

    QPoint temporary(ep.x(), sp.y());

    startPoint = temporary;
    lastPoint = temporary +offset;

    LineShape::draw(painter); //малювання лінії мід верхніми правими кутами прямокутників

    startPoint = ep;
    lastPoint = ep + offset; 

    LineShape::draw(painter);//малювання лінії між нижніми правими кутами прямокутників

    QPoint temporary2(sp.x(), ep.y());
    
    startPoint = temporary2;
    lastPoint = temporary2 + offset;

    LineShape::draw(painter); //малювання лінії між лівими нижніми кутами

    lastPoint = ep;
    startPoint = sp;
}