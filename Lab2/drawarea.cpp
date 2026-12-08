#include "drawarea.h"
#include <Qt>
#include <QPainter>
#include <QPen>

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
            if(objects.size()<107){
                PointShape *obj = new PointShape(startPoint);
                objects.append(obj);
                dragging = false;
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
        switch(currentTool){
            case Tool::LineTool:
                if(objects.size()<107){
                    LineShape *obj = new LineShape(startPoint, lastPoint);
                    objects.append(obj);
                }
                break;

            case Tool::RectangleTool:
                if(objects.size()<107){
                    RectShape *obj = new RectShape(startPoint, lastPoint);
                    objects.append(obj);
                }
                break;

            case Tool::EllipseTool:
                if(objects.size()<107){
                    EllipseShape *obj = new EllipseShape(startPoint, lastPoint);
                    objects.append(obj);
                }
                break;
            
            case Tool::EllipseLineTool:
                if (objects.size()<107){
                    EllipseLineShape *obj = new EllipseLineShape(startPoint, lastPoint);
                    objects.append(obj);
                }
                break;

            case Tool::CubeTool:
                if (objects.size()<107){
                    CubeShape *obj = new CubeShape(startPoint, lastPoint);
                    objects.append(obj);
                }
                break;
        }
        update();
    }
}

void DrawingShapes::paintEvent(QPaintEvent *event){
    QPainter painter(this);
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

