#pragma once

#include <QMainWindow>
#include <QApplication>
#include "drawarea.h"
#include <QActionGroup>

class ObjectMenu : public QMainWindow { 
    public:
    ObjectMenu(QWidget *parent = nullptr);
    
    private:
    
    DrawingShapes *drawingShapes; 

    void createMenus();
    void createActions();

    QMenu *file;

    QActionGroup *ObjectGroup;
    QAction *point;
    QAction *line;
    QAction *rect;
    QAction *ellipse;
};



