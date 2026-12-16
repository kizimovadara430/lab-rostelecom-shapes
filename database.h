#pragma once

#include <QSqlDatabase>
#include <QString>
#include <QVariant>

class Database
{
public:
    bool open();

    int addShape(const QString &type, int w, int h,
                 double x, double y);

    bool addConnection(int first, int second);
    bool removeShape(int id);
    bool updatePosition(int id, double x, double y);

    QSqlDatabase connection() const;
    QString error() const;

private:
    QSqlDatabase db;
    QString lastError;

    bool execute(const QString &sql,
                 const QVariantList &values = {},
                 int *newId = nullptr);

    bool change(const QString &sql,
                const QVariantList &values,
                int *newId = nullptr);

    bool refreshSummary();
};
