#pragma once

#include <QDialog>
#include <QTableWidget>
#include <QPoint>
#include <QString>

class Table : public QDialog{
    Q_OBJECT
    public:
    Table (QWidget *parent = nullptr);
    void addObj(const QString& shape, const QPoint &spt, const QPoint &ept);
    void saveToCsv();
    void loadFromCsv();

    private:
    QTableWidget *tablewidget;

    signals:
    void objectsCleared();
    void objectsLoaded(const QString &shape, const QPoint &spt, const QPoint &ept);
};