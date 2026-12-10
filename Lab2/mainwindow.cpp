#include "mainwindow.h"
#include "drawarea.h"
#include <QMenu>
#include <QMenuBar>

ObjectMenu::ObjectMenu(QWidget *parent) : QMainWindow(parent), 
drawingShapes(new DrawingShapes(this)), tablewidget(new Table(this)){ 
    setCentralWidget(drawingShapes);
    drawingShapes->setStyleSheet("background-color:white;");
    createActions();
    createMenus();
    createMenus2();

    connect(drawingShapes, &DrawingShapes::objCreated, tablewidget, &Table::addObj); //QObject::connect(const QObject *sender, const QMetaMethod &signal, const QObject *receiver, const QMetaMethod &method, Qt::ConnectionType type = Qt::AutoConnection)
    connect(tablewidget, &Table::objectsCleared, drawingShapes, &DrawingShapes::clearObj);
    connect(tablewidget, &Table::objectsLoaded, drawingShapes, &DrawingShapes::addObjectFromData);
};

ObjectMenu& ObjectMenu::instance() {//оголошення методу для звертання до єдиного об'єкта вікна
    static ObjectMenu editor;// створення єдиного екземляру
    return editor;  //повернення єдиного екземпляра
}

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

    ellipseLine = new QAction (QIcon(":/icons/ellipseLine.png"), "Line Segment", ObjectGroup);
    ellipseLine->setCheckable(true);
    ellipseLine->setIconVisibleInMenu(false);

    cube = new QAction (QIcon(":/icons/cube.png"), "Cube", ObjectGroup);
    cube->setCheckable(true);
    cube->setIconVisibleInMenu(false);

    showtable = new QAction ("Show Table", this);

    saveCsv = new QAction ("Save CSV", this);
    loadCsv = new QAction ("Load CSV", this);

    connect(point, &QAction::triggered, [this](){drawingShapes->getTool(Tool::PointTool); this->setWindowTitle("Lab2 - Point"); });
    connect(line, &QAction::triggered, [this](){drawingShapes->getTool(Tool::LineTool); this->setWindowTitle("Lab2 - Line");});
    connect(rect, &QAction::triggered, [this](){drawingShapes->getTool(Tool::RectangleTool); this->setWindowTitle("Lab2 - Rectangle");});
    connect(ellipse, &QAction::triggered, [this](){drawingShapes->getTool(Tool::EllipseTool); this->setWindowTitle("Lab2 - Ellipse");});
    connect(ellipseLine, &QAction::triggered, [this](){drawingShapes->getTool(Tool::EllipseLineTool); this->setWindowTitle("Lab2 - Line Segment");});
    connect(cube, &QAction::triggered, [this](){drawingShapes->getTool(Tool::CubeTool); this->setWindowTitle("Lab 2 - Cube");});
    connect(showtable, &QAction::triggered, [this](){tablewidget->show();});

    connect(saveCsv, &QAction::triggered, [this](){tablewidget->saveToCsv();});
    connect(loadCsv, &QAction::triggered, tablewidget, &Table::loadFromCsv);
}

void ObjectMenu::createMenus(){
    filemenu = menuBar()->addMenu("File");
    filemenu->addAction(saveCsv);
    filemenu->addAction(loadCsv);

    file = menuBar()->addMenu("Objects");
    menuBar()->addMenu("Help");
    menuBar()->addAction(showtable);

    file->addAction(point);
    file->addAction(line);
    file->addAction(rect);
    file->addAction(ellipse);
    file->addAction(ellipseLine);
    file->addAction(cube);
}

void ObjectMenu::createMenus2(){
    iconbar = addToolBar("ToolBar");
    iconbar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    iconbar->addAction(point);
    iconbar->addAction(line);
    iconbar->addAction(rect);
    iconbar->addAction(ellipse);
    iconbar->addAction(ellipseLine);
    iconbar->addAction(cube);
}