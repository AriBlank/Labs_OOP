#pragma once

#include <QMainWindow>
#include <QApplication>
#include "drawarea.h"
#include "table.h"
#include <QActionGroup>
#include <QToolBar>

class ObjectMenu : public QMainWindow { 
    public:
    static ObjectMenu& instance(); //метод для звертання до приватного конструктора

    ObjectMenu(const ObjectMenu&) = delete; //видалення копій конструктора
    ObjectMenu &operator=(const ObjectMenu&) = delete; //видалення об'єктів які присвоєні до єдиного об'єкта
    
    private:
    ObjectMenu(QWidget* parent =nullptr); // приватний конструктор у якого за замовчуванням немає батьківського вікна. ззвоні класу не можна створити об'єкт
    DrawingShapes *drawingShapes; 
    Table *tablewidget;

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

    QAction *showtable;

    QAction *saveCsv;

    QMenu *filemenu;

    QAction *loadCsv;
};



