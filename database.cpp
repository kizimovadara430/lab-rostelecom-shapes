#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QStandardPaths>

bool Database::open()
{
    QString path = QStandardPaths::writableLocation(
        QStandardPaths::AppLocalDataLocation);

    if (!QDir().mkpath(path)) {
        lastError = "Не удалось создать каталог БД";
        return false;
    }

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path + "/shapes.db");

    if (!db.open()) {
        lastError = db.lastError().text();
        return false;
    }

    return execute("PRAGMA foreign_keys = ON")
        && execute(R"SQL(
            CREATE TABLE IF NOT EXISTS shapes (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                type TEXT NOT NULL,
                width INTEGER NOT NULL,
                height INTEGER NOT NULL,
                x REAL NOT NULL,
                y REAL NOT NULL,
                linked_ids TEXT DEFAULT '',
                type_count INTEGER DEFAULT 1
            )
        )SQL")
        && execute(R"SQL(
            CREATE TABLE IF NOT EXISTS connections (
                first_id INTEGER NOT NULL,
                second_id INTEGER NOT NULL,
                PRIMARY KEY (first_id, second_id),
                FOREIGN KEY (first_id)
                    REFERENCES shapes(id) ON DELETE CASCADE,
                FOREIGN KEY (second_id)
                    REFERENCES shapes(id) ON DELETE CASCADE,
                CHECK (first_id < second_id)
            )
        )SQL");
}

bool Database::execute(const QString &sql,
                       const QVariantList &values,
                       int *newId)
{
    QSqlQuery query(db);
    bool ok;

    if (values.isEmpty()) {
        ok = query.exec(sql);
    } else {
        ok = query.prepare(sql);

        if (ok) {
            for (const auto &value : values)
                query.addBindValue(value);

            ok = query.exec();
        }
    }

    if (!ok) {
        lastError = query.lastError().text();
        return false;
    }

    if (newId)
        *newId = query.lastInsertId().toInt();

    return true;
}

bool Database::refreshSummary()
{
    return execute(R"SQL(
        UPDATE shapes
        SET type_count = (
            SELECT COUNT(*)
            FROM shapes AS s
            WHERE s.type = shapes.type
        ),
        linked_ids = COALESCE((
            SELECT group_concat(
                CASE
                    WHEN c.first_id = shapes.id
                    THEN c.second_id
                    ELSE c.first_id
                END, ', '
            )
            FROM connections AS c
            WHERE c.first_id = shapes.id
               OR c.second_id = shapes.id
        ), '')
    )SQL");
}

bool Database::change(const QString &sql,
                      const QVariantList &values,
                      int *newId)
{
    if (!db.transaction()) {
        lastError = db.lastError().text();
        return false;
    }

    if (!execute(sql, values, newId) ||
        !refreshSummary()) {
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        lastError = db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

int Database::addShape(const QString &type,
                       int w, int h,
                       double x, double y)
{
    int id = -1;

    if (!change(
        "INSERT INTO shapes "
        "(type, width, height, x, y) "
        "VALUES (?, ?, ?, ?, ?)",
        {type, w, h, x, y}, &id))
        return -1;

    return id;
}

bool Database::addConnection(int first, int second)
{
    return change(
        "INSERT INTO connections "
        "(first_id, second_id) VALUES (?, ?)",
        {qMin(first, second), qMax(first, second)});
}

bool Database::removeShape(int id)
{
    return change(
        "DELETE FROM shapes WHERE id = ?", {id});
}

bool Database::updatePosition(int id,
                              double x, double y)
{
    return execute(
        "UPDATE shapes SET x = ?, y = ? WHERE id = ?",
        {x, y, id});
}

QSqlDatabase Database::connection() const
{
    return db;
}

QString Database::error() const
{
    return lastError;
}
