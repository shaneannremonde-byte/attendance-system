#include "attendance.h"
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QDebug>

Attendance::Attendance(const QString& path) : dbPath(path) {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);
}

Attendance::~Attendance() {
    if (db.isOpen()) db.close();
}

bool Attendance::initDatabase() {
    if (!db.open()) return false;

    QSqlQuery query;
    QString createTable = R"(
        CREATE TABLE IF NOT EXISTS attendance(
            id TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            status TEXT NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";
    if (!query.exec(createTable)) {
        qDebug() << "DB Error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Attendance::insertRecord(const QString& id, const QString& name, const QString& status) {
    if (!db.isOpen()) return false;

    QSqlQuery query;
    query.prepare("INSERT OR REPLACE INTO attendance (id, name, status) VALUES (?, ?, ?)");
    query.addBindValue(id);
    query.addBindValue(name);
    query.addBindValue(status);

    if (!query.exec()) {
        qDebug() << "Insert Error:" << query.lastError().text();
        return false;
    }
    return true;
}

QString Attendance::viewAllRecords() {
    if (!db.isOpen()) return "";

    QSqlQuery query("SELECT id, name, status, timestamp FROM attendance ORDER BY timestamp DESC");
    QString result;

    while (query.next()) {
        result += query.value(0).toString() + "\t" +
                  query.value(1).toString() + "\t" +
                  query.value(2).toString() + "\t" +
                  query.value(3).toString() + "\n";
    }
    return result;
}
