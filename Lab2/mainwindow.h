#pragma once

#include <QMainWindow>
#include <QApplication>
#include "drawarea.h"
#include <QActionGroup>
#include <QToolBar>

class ObjectMenu : public QMainWindow { 
    public:
    ObjectMenu(QWidget *parent = nullptr);
    
    private:
    
    DrawingShapes *drawingShapes; 

    void createMenus();
    void createActions();
    void createMenus2();

    QMenu *file;
    QToolBar *iconbar;

    QActionGroup *ObjectGroup;
    QAction *point;
    QAction *line;
    QAction *rect;
    QAction *ellipse;
    QAction *ellipseLine;
    QAction *cube;
};



