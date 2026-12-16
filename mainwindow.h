#pragma once

#include <QMainWindow>
#include <QPointF>
#include "database.h"
#include <QList>

class Connection;
class Shape;
class QSqlTableModel;

class QGraphicsScene;
class QGraphicsView;
class QComboBox;
class QSpinBox;
class QPushButton;
class QTableView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QGraphicsScene *scene;
    QGraphicsView *graphicsView;
    QComboBox *typeBox;
    QSpinBox *widthBox;
    QSpinBox *heightBox;
    QPushButton *addButton;
    QPushButton *connectButton;
    QPushButton *deleteButton;
    QTableView *tableView;

    Database database;
    QSqlTableModel *model = nullptr;

    bool setupDatabase();
    bool loadScene();
    void refreshTable();
    void applyFilters();

    QSpinBox *filterId;
    QComboBox *filterType;
    QSpinBox *filterCount;
    void attachShape(Shape *figure,
                     const QPointF &position);

    void setupUi();
    void addShape();
    void connectShapes();
    void deleteShape();
    void updateConnections();

    QList<Connection *> connections;
};
