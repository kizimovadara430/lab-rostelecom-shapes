#include "mainwindow.h"
#include "shapes.h"
#include "connection.h"
#include "shapedelegate.h"
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QHash>
#include <QLabel>
#include <QStringList>
#include <QSignalBlocker>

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

    if (!setupDatabase()) {
        addButton->setEnabled(false);
        connectButton->setEnabled(false);
        deleteButton->setEnabled(false);
        return;
    }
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

    auto *filterLayout = new QHBoxLayout();

    filterId = new QSpinBox();
    filterId->setRange(0, 2147483647);
    filterId->setSpecialValueText("Все");

    filterType = new QComboBox();
    filterType->addItems({
        "Все типы",
        "Прямоугольник",
        "Эллипс",
        "Многоугольник"
    });

    filterCount = new QSpinBox();
    filterCount->setRange(0, 2147483647);
    filterCount->setSpecialValueText("Все");

    auto *resetButton = new QPushButton(
        "Сбросить фильтры");

    filterLayout->addWidget(new QLabel("ID:"));
    filterLayout->addWidget(filterId);
    filterLayout->addWidget(new QLabel("Тип:"));
    filterLayout->addWidget(filterType);
    filterLayout->addWidget(new QLabel("Количество:"));
    filterLayout->addWidget(filterCount);
    filterLayout->addWidget(resetButton);
    filterLayout->addStretch();

    databaseLayout->addLayout(filterLayout);
    databaseLayout->addWidget(tableView);

    connect(filterId, &QSpinBox::valueChanged,
            this, &MainWindow::applyFilters);

    connect(filterType, &QComboBox::currentIndexChanged,
            this, &MainWindow::applyFilters);

    connect(filterCount, &QSpinBox::valueChanged,
            this, &MainWindow::applyFilters);

    connect(resetButton, &QPushButton::clicked,
            this, [this]() {
        QSignalBlocker b1(filterId);
        QSignalBlocker b2(filterType);
        QSignalBlocker b3(filterCount);

        filterId->setValue(0);
        filterType->setCurrentIndex(0);
        filterCount->setValue(0);

        applyFilters();
    });
    mainLayout->addWidget(databaseGroup, 1);

    statusBar()->showMessage("Приложение готово к работе");
}


static Shape *createShape(int id, const QString &type,
                          int w, int h)
{
    if (type == "Прямоугольник")
        return new RectangleShape(id, w, h);

    if (type == "Эллипс")
        return new EllipseShape(id, w, h);

    if (type == "Многоугольник")
        return new PolygonShape(id, w, h);

    return nullptr;
}

bool MainWindow::setupDatabase()
{
    if (!database.open()) {
        QMessageBox::critical(this, "Ошибка БД",
                              database.error());
        return false;
    }

    model = new QSqlTableModel(
        this, database.connection());

    model->setTable("shapes");

    if (!model->select()) {
        QMessageBox::critical(this, "Ошибка БД",
                              model->lastError().text());
        return false;
    }

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Тип фигуры");
    model->setHeaderData(6, Qt::Horizontal, "Связанные фигуры");
    model->setHeaderData(7, Qt::Horizontal, "Количество");

    tableView->setModel(model);

    tableView->setItemDelegateForColumn(
        7, new ShapeDelegate(tableView));

    tableView->verticalHeader()->setDefaultSectionSize(34);

    for (int column = 2; column <= 5; ++column)
        tableView->hideColumn(column);

    tableView->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    tableView->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    connect(tableView, &QTableView::clicked,
            this, [this](const QModelIndex &index) {
        int id = model->data(
            model->index(index.row(), 0)).toInt();

        scene->clearSelection();

        for (auto *item : scene->items()) {
            auto *figure = dynamic_cast<Shape *>(item);

            if (figure && figure->id() == id) {
                figure->setSelected(true);
                break;
            }
        }
    });

    if (!loadScene())
        return false;

    statusBar()->showMessage("База данных подключена");

    return true;
}

void MainWindow::refreshTable()
{
    if (model && !model->select())
        QMessageBox::critical(this, "Ошибка БД",
                              model->lastError().text());
}

void MainWindow::attachShape(Shape *figure,
                             const QPointF &position)
{
    scene->addItem(figure);
    figure->setPos(position);
    figure->setToolTip(figure->typeName());

    figure->setPositionChanged([this, figure]() {
        updateConnections();

        if (!database.updatePosition(
                figure->id(), figure->x(), figure->y()))
            statusBar()->showMessage(database.error());
    });
}

bool MainWindow::loadScene()
{
    QHash<int, Shape *> figures;

    QSqlQuery query(database.connection());

    if (!query.exec(
            "SELECT id, type, width, height, x, y "
            "FROM shapes")) {
        QMessageBox::critical(this, "Ошибка БД",
                              query.lastError().text());
        return false;
    }

    while (query.next()) {
        int id = query.value(0).toInt();

        auto *figure = createShape(
            id,
            query.value(1).toString(),
            query.value(2).toInt(),
            query.value(3).toInt());

        if (!figure)
            continue;

        attachShape(figure, QPointF(
            query.value(4).toDouble(),
            query.value(5).toDouble()));

        figures.insert(id, figure);
    }

    query.finish();

    if (!query.exec(
            "SELECT first_id, second_id FROM connections")) {
        QMessageBox::critical(this, "Ошибка БД",
                              query.lastError().text());
        return false;
    }

    while (query.next()) {
        auto *first = figures.value(query.value(0).toInt());
        auto *second = figures.value(query.value(1).toInt());

        if (first && second) {
            auto *line = new Connection(first, second);
            connections.append(line);
            scene->addItem(line);
        }
    }

    return true;
}

void MainWindow::addShape()
{
    int w = widthBox->value();
    int h = heightBox->value();

    QString type = typeBox->currentText();

    int offset = (scene->items().size() % 8) * 25;

    QPointF position(250 + offset, 200 + offset / 2);

    int id = database.addShape(
        type, w, h, position.x(), position.y());

    if (id < 0) {
        QMessageBox::critical(this, "Ошибка БД",
                              database.error());
        return;
    }

    auto *figure = createShape(id, type, w, h);

    if (!figure)
        return;

    attachShape(figure, position);

    scene->clearSelection();
    figure->setSelected(true);

    refreshTable();

    statusBar()->showMessage(
        QString("Добавлена фигура №%1").arg(id));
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

    if (!database.addConnection(first->id(), second->id())) {
        QMessageBox::critical(this, "Ошибка БД",
                              database.error());
        return;
    }

    auto *line = new Connection(first, second);

    connections.append(line);
    scene->addItem(line);
    refreshTable();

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

    if (!database.removeShape(id)) {
        QMessageBox::critical(this, "Ошибка БД",
                              database.error());
        return;
    }

    for (int i = connections.size() - 1; i >= 0; --i) {
        if (connections[i]->contains(figure)) {
            auto *line = connections.takeAt(i);
            scene->removeItem(line);
            delete line;
        }
    }

    scene->removeItem(figure);
    delete figure;
    refreshTable();

    statusBar()->showMessage(
        QString("Фигура №%1 и её связи удалены").arg(id));
}

void MainWindow::applyFilters()
{
    if (!model)
        return;

    QStringList conditions;

    if (filterId->value() > 0) {
        conditions << QString("id = %1")
                      .arg(filterId->value());
    }

    if (filterType->currentIndex() > 0) {
        conditions << QString("type = '%1'")
                      .arg(filterType->currentText());
    }

    if (filterCount->value() > 0) {
        conditions << QString("type_count = %1")
                      .arg(filterCount->value());
    }

    model->setFilter(conditions.join(" AND "));

    statusBar()->showMessage(
        "Фильтрация данных выполнена");
}
