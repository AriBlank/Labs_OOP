#pragma once

#include "shapes.h"

#include <iostream>
#include <string>
#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <QColor>
#include <QList>
#include <QPainter>
#include <QObject>

enum class Tool {
    NoTool,
    PointTool,
    LineTool,
    RectangleTool,
    EllipseTool,
    EllipseLineTool,
    CubeTool
};

class DrawingShapes : public QWidget {

    Q_OBJECT

    public:
    DrawingShapes(QWidget *parent = nullptr);
    Tool getTool(Tool newTool);
    ~DrawingShapes();
    void clearObj();
    void addObjectFromData(const QString &shape, const QPoint &spt, const QPoint &ept);
    
    protected:
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);

    private:
    QPoint startPoint;
    QPoint lastPoint;
    Tool currentTool = Tool::NoTool;
    bool dragging = false; 
    QColor penColor;
    QList <Shapes*> objects;

    signals:
    void objCreated(const QString &shape, const QPoint &spt, const QPoint &ept);
    
};