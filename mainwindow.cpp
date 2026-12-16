#include "mainwindow.h"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QPainter>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
}

void MainWindow::setupUi()
{
    setWindowTitle("Редактор графических фигур");
    resize(1100, 750);

    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *mainLayout = new QVBoxLayout(central);
    auto *topLayout = new QHBoxLayout();

    auto *controls = new QGroupBox("Управление фигурами");
    controls->setFixedWidth(250);

    auto *controlsLayout = new QVBoxLayout(controls);
    auto *form = new QFormLayout();

    typeBox = new QComboBox();
    typeBox->addItems({
        "Прямоугольник",
        "Эллипс",
        "Многоугольник"
    });

    widthBox = new QSpinBox();
    widthBox->setRange(20, 500);
    widthBox->setValue(100);

    heightBox = new QSpinBox();
    heightBox->setRange(20, 500);
    heightBox->setValue(80);

    form->addRow("Тип фигуры:", typeBox);
    form->addRow("Ширина:", widthBox);
    form->addRow("Высота:", heightBox);

    controlsLayout->addLayout(form);

    addButton = new QPushButton("Добавить фигуру");
    connectButton = new QPushButton("Соединить фигуры");
    deleteButton = new QPushButton("Удалить фигуру");

    controlsLayout->addWidget(addButton);
    controlsLayout->addWidget(connectButton);
    controlsLayout->addWidget(deleteButton);
    controlsLayout->addStretch();

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 800, 450);

    graphicsView = new QGraphicsView(scene);
    graphicsView->setRenderHint(QPainter::Antialiasing);
    graphicsView->setBackgroundBrush(Qt::white);

    topLayout->addWidget(controls);
    topLayout->addWidget(graphicsView, 1);

    mainLayout->addLayout(topLayout, 3);

    auto *databaseGroup = new QGroupBox("База данных фигур");
    auto *databaseLayout = new QVBoxLayout(databaseGroup);

    tableView = new QTableView();
    tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    databaseLayout->addWidget(tableView);
    mainLayout->addWidget(databaseGroup, 1);

    statusBar()->showMessage("Приложение готово к работе");
}
