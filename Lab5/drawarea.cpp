#include "drawarea.h"
#include <Qt>
#include <QPainter>
#include <QPen>
#include <QStyle>
#include <QStyleOption>

const int amObjects = 107;

DrawingShapes::DrawingShapes(QWidget *parent) : QWidget(parent){
    setAttribute(Qt::WA_StaticContents);
}
DrawingShapes::~DrawingShapes(){
    for (int i {0}; i < objects.size(); i++){
        delete objects[i];
    }
}

void DrawingShapes::mousePressEvent(QMouseEvent *event){
    if (event->button() == Qt::LeftButton) {
        dragging = true;
        startPoint = event->position().toPoint();
        lastPoint = startPoint;
        switch(currentTool){
        case Tool::PointTool:
            if(objects.size()<amObjects){
                PointShape *obj = new PointShape(startPoint);
                objects.append(obj);
                dragging = false;

                emit objCreated("Point", startPoint, startPoint);

                update();
            }
            break;

        case Tool::LineTool:
            update();
            break;

        case Tool::RectangleTool:
            update();
            break;

        case Tool::EllipseTool:
            update();
            break;

        case Tool::EllipseLineTool:
            update();
            break;

        case Tool::CubeTool:
            update();
            break;
        }   
    }
}

void DrawingShapes::mouseMoveEvent(QMouseEvent *event){
    if ((event->buttons() & Qt::LeftButton) && dragging){
        lastPoint = event->position().toPoint();
        update();
    }
}

void DrawingShapes::mouseReleaseEvent(QMouseEvent *event){
    if (event->button() == Qt::LeftButton && dragging) {
        lastPoint = event->position().toPoint();
        dragging = false;
        if (objects.size()>=amObjects){
            return;
        }

        Shapes *obj = nullptr; 

        QString shapeName;
        switch(currentTool){
            case Tool::LineTool:
                obj = new LineShape(startPoint, lastPoint);
                shapeName = "Line";
                break;

            case Tool::RectangleTool:
                obj = new RectShape(startPoint, lastPoint);
                shapeName = "Rectangle";
                break;

            case Tool::EllipseTool:
                obj = new EllipseShape(startPoint, lastPoint);
                shapeName="Ellipse";
                break;
            
            case Tool::EllipseLineTool:
                obj = new EllipseLineShape(startPoint, lastPoint);
                shapeName="Line Segment";
                break;

            case Tool::CubeTool:
                obj = new CubeShape(startPoint, lastPoint);
                shapeName="Cube";
                break;
        }
        if (obj != nullptr) {
            objects.append(obj);

            emit objCreated(shapeName, startPoint, lastPoint);
        }
        update();
    }
}

void DrawingShapes::paintEvent(QPaintEvent *event){
    QStyleOption widgetSettings; //створює об'єкт класа який відповідає за збереження параметрів для QStyle функцій
    widgetSettings.initFrom(this);//записує в параметри характеристики віджету

    QPainter painter(this);

    style()->drawPrimitive(QStyle::PE_Widget, &widgetSettings, &painter, this);

    for(int i {0}; i < objects.size(); i++){
        objects[i]->draw(&painter);
    }
    if (dragging){
        switch(currentTool){
        case Tool::LineTool:
            painter.setPen(QPen(Qt::black, 2, Qt::DashLine));
            painter.drawLine(startPoint, lastPoint);
            break;

        case Tool::RectangleTool:
            painter.setPen(QPen(Qt::black, 2, Qt::DashLine));
            painter.setBrush(Qt::NoBrush);
            painter.drawRect(QRectF(startPoint, lastPoint).normalized());
            break;

        case Tool::EllipseTool:
            painter.setPen(QPen(Qt::black, 2, Qt::DashLine));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(QRectF(EllipseShape::rightBottomPoint(startPoint, lastPoint), lastPoint).normalized());
            break;

        case Tool::EllipseLineTool:{
            EllipseLineShape temp(startPoint, lastPoint);
            temp.setPenStyle(Qt::DashLine);
            temp.draw(&painter);
            break;
        }

        case Tool::CubeTool:
            CubeShape temp(startPoint, lastPoint);
            temp.setPenStyle(Qt::DashLine);
            temp.draw(&painter);
            break;
        }
    }
}
Tool DrawingShapes::getTool(Tool newTool){ 
    Tool oldTool = currentTool;
    currentTool = newTool;
    return  oldTool;
}

void DrawingShapes::clearObj(){
    for (Shapes *obj : objects) {
        delete obj;
    }

    objects.clear();
    update();
}

void DrawingShapes::addObjectFromData(const QString &shape, const QPoint &spt, const QPoint &ept){
    Shapes *obj = nullptr;
    
    if (shape == "Point")
        obj = new PointShape(spt);
    else if (shape == "Line")
        obj = new LineShape(spt, ept);
    else if (shape == "Rectangle")
        obj = new RectShape(spt, ept);
    else if (shape == "Ellipse")
        obj = new EllipseShape(spt, ept);
    else if (shape == "Line Segment")
        obj = new EllipseLineShape(spt, ept);
    else if (shape == "Cube")
        obj = new CubeShape(spt, ept);

    if (obj != nullptr) {
        objects.append(obj);
        update();
    }
}

