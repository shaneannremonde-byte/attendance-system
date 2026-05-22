#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <QString>
#include <QtSql/QSqlDatabase>

class Attendance
{
public:
    Attendance(const QString& path = "attendance.db");
    ~Attendance();

    bool initDatabase();
    bool insertRecord(const QString& id, const QString& name, const QString& status);
    QString viewAllRecords();

private:
    QSqlDatabase db;
    QString dbPath;
};

#endif // ATTENDANCE_H
