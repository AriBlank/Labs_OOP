#include "table.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QVBoxLayout>

Table::Table(QWidget *parent) : QDialog(parent){
    setWindowTitle("Object table");
    resize(650,400);

    tablewidget = new QTableWidget(this);

    tablewidget->setColumnCount(5);
    QStringList headers;

    headers << "Object" << "x1" << "y1" << "x2" << "y2";
    tablewidget->setHorizontalHeaderLabels(headers);

    QVBoxLayout *layout = new QVBoxLayout(this); //розташовує об'єкти вертикально один під одним
    layout->addWidget(tablewidget);
}

void Table::addObj(const QString &shape, const QPoint &spt, const QPoint &ept){
    int row = tablewidget->rowCount();
    tablewidget->insertRow(row);

    tablewidget->setItem(row, 0, new QTableWidgetItem(shape));
    tablewidget->setItem(row, 1, new QTableWidgetItem(QString::number(spt.x())));
    tablewidget->setItem(row, 2, new QTableWidgetItem(QString::number(spt.y())));
    tablewidget->setItem(row, 3, new QTableWidgetItem(QString::number(ept.x())));
    tablewidget->setItem(row, 4, new QTableWidgetItem(QString::number(ept.y())));
}

void Table::saveToCsv(){
    QString filename = QFileDialog::getSaveFileName(this,
    "Saving file - choose name and directory",
    "objects.csv",
    "CSV Files (*.csv)");

    if(filename.isEmpty()){
        return;
    } 
    
    if (!filename.endsWith(".csv", Qt::CaseInsensitive)){
        filename+= ".csv";
    }

    QFile file(filename);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        qDebug() << "errrr";
        return;
    }

    QTextStream out(&file);

    out << "Object,x1,y1,x2,y2\n";

    for(int row = 0; row < tablewidget->rowCount(); row++){
        for(int column = 0; column < tablewidget->columnCount(); column++){
            QTableWidgetItem *item = tablewidget->item(row, column);

            if(column > 0){
                out << ",";
            }

            if(item != nullptr){
                out << item->text();
            }
        }
        out << "\n";
    }
    file.close();
}

void Table::loadFromCsv(){
    QString filename =QFileDialog::getOpenFileName(this, "Load CSV - choose name and directory", "", "CSV Files (*.csv)");

    if(filename.isEmpty()){
        return;
    }

    QFile file(filename);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return;
    }

    QTextStream in(&file);
    in.readLine();

    tablewidget->setRowCount(0);
    emit objectsCleared();

    while (!in.atEnd()) {
        QStringList data = in.readLine().split(',');

        if(data.size() !=5){
            continue;
        }
        bool ok1, ok2, ok3, ok4;

        QPoint spt(data[1].toInt(&ok1), data[2].toInt(&ok2));
        QPoint ept(data[3].toInt(&ok3), data[4].toInt(&ok4));

        if (!ok1 || !ok2 || !ok3 || !ok4){
            continue;
        }
            
        QString shape = data[0].trimmed();
        addObj(shape, spt, ept);
        emit objectsLoaded(shape, spt, ept);
    }

    file.close();
}
