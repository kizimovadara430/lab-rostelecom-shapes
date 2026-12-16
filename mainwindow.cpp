#include "mainwindow.h"
#include "shapes.h"
#include "connection.h"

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
    connect(addButton, &QPushButton::clicked,
            this, &MainWindow::addShape);

    connect(connectButton, &QPushButton::clicked,
            this, &MainWindow::connectShapes);

    connect(deleteButton, &QPushButton::clicked,
            this, &MainWindow::deleteShape);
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

void MainWindow::addShape()
{
    int w = widthBox->value();
    int h = heightBox->value();

    Shape *figure = nullptr;

    switch (typeBox->currentIndex()) {
    case 0:
        figure = new RectangleShape(nextId, w, h);
        break;
    case 1:
        figure = new EllipseShape(nextId, w, h);
        break;
    case 2:
        figure = new PolygonShape(nextId, w, h);
        break;
    }

    if (!figure)
        return;

    int offset = ((nextId - 1) % 8) * 25;

    figure->setPositionChanged([this]() {
        updateConnections();
    });

    scene->addItem(figure);
    figure->setPos(250 + offset, 200 + offset / 2);
    figure->setToolTip(figure->typeName());

    scene->clearSelection();
    figure->setSelected(true);

    statusBar()->showMessage(
        QString("Добавлена фигура №%1").arg(nextId));

    ++nextId;
}

void MainWindow::connectShapes()
{
    auto selected = scene->selectedItems();

    if (selected.size() != 2) {
        statusBar()->showMessage(
            "Выберите две фигуры с помощью Ctrl");
        return;
    }

    auto *first = dynamic_cast<Shape *>(selected[0]);
    auto *second = dynamic_cast<Shape *>(selected[1]);

    if (!first || !second)
        return;

    for (auto *line : connections) {
        if (line->contains(first) &&
            line->contains(second)) {
            statusBar()->showMessage(
                "Эти фигуры уже соединены");
            return;
        }
    }

    auto *line = new Connection(first, second);

    connections.append(line);
    scene->addItem(line);

    statusBar()->showMessage(
        QString("Создана связь между фигурами %1 и %2")
            .arg(first->id()).arg(second->id()));
}

void MainWindow::updateConnections()
{
    for (auto *line : connections)
        line->updatePosition();
}

void MainWindow::deleteShape()
{
    auto selected = scene->selectedItems();

    if (selected.size() != 1) {
        statusBar()->showMessage(
            "Выберите одну фигуру для удаления");
        return;
    }

    auto *figure = dynamic_cast<Shape *>(selected.first());

    if (!figure)
        return;

    int id = figure->id();

    for (int i = connections.size() - 1; i >= 0; --i) {
        if (connections[i]->contains(figure)) {
            auto *line = connections.takeAt(i);
            scene->removeItem(line);
            delete line;
        }
    }

    scene->removeItem(figure);
    delete figure;

    statusBar()->showMessage(
        QString("Фигура №%1 и её связи удалены").arg(id));
}
