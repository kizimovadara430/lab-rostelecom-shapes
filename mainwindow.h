#pragma once

#include <QMainWindow>
#include <QList>

class Connection;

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

    int nextId = 1;

    void setupUi();
    void addShape();
    void connectShapes();
    void deleteShape();
    void updateConnections();

    QList<Connection *> connections;
};
