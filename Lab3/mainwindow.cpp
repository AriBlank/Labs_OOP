#include "mainwindow.h"
#include "drawarea.h"
#include <QMenu>
#include <QMenuBar>

ObjectMenu::ObjectMenu(QWidget *parent) : QMainWindow(parent), 
drawingShapes(new DrawingShapes(this)){ 
    setCentralWidget(drawingShapes);
    drawingShapes->setStyleSheet("background-color:white;");
    createActions();
    createMenus();
    createMenus2();
};

void ObjectMenu::createActions(){
    ObjectGroup = new QActionGroup(this);
    ObjectGroup->setExclusive(true);

    point = new QAction (QIcon(":/icons/dotImage.png"), "Point", ObjectGroup);
    point->setCheckable(true);
    point->setIconVisibleInMenu(false);
    //point->setToolTip("Pointttt");

    line = new QAction (QIcon(":/icons/lineImage.png"), "Line", ObjectGroup);
    line->setCheckable(true);
    line->setIconVisibleInMenu(false);

    rect = new QAction (QIcon(":/icons/rectImage.png"),"Rectangle", ObjectGroup);
    rect->setCheckable(true);
    rect->setIconVisibleInMenu(false);

    ellipse = new QAction (QIcon(":/icons/ellipseImage.png"),"Ellipses", ObjectGroup);
    ellipse->setCheckable(true);
    ellipse->setIconVisibleInMenu(false);


    connect(point, &QAction::triggered, [this](){drawingShapes->getTool(Tool::PointTool); this->setWindowTitle("Lab2 - Point"); });
    connect(line, &QAction::triggered, [this](){drawingShapes->getTool(Tool::LineTool); this->setWindowTitle("Lab2 - Line");});
    connect(rect, &QAction::triggered, [this](){drawingShapes->getTool(Tool::RectangleTool); this->setWindowTitle("Lab2 - Rectangle");});
    connect(ellipse, &QAction::triggered, [this](){drawingShapes->getTool(Tool::EllipseTool); this->setWindowTitle("Lab2 - Ellipse");});
}

void ObjectMenu::createMenus(){
    menuBar()->addMenu("File");
    file = menuBar()->addMenu("Objects");
    menuBar()->addMenu("Help");

    file->addAction(point);
    file->addAction(line);
    file->addAction(rect);
    file->addAction(ellipse);
}

void ObjectMenu::createMenus2(){
    iconbar = addToolBar("ToolBar");
    iconbar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    iconbar->addAction(point);
    iconbar->addAction(line);
    iconbar->addAction(rect);
    iconbar->addAction(ellipse);

}