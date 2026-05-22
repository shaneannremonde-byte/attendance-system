#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QComboBox>
#include "attendance.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Attendance db;
    if (!db.initDatabase()) {
        qFatal("Failed to initialize database");
        return -1;
    }

    QWidget window;
    window.setWindowTitle("Attendance System");

    QVBoxLayout *mainLayout = new QVBoxLayout;

    QHBoxLayout *formLayout = new QHBoxLayout;
    QLineEdit *idEdit = new QLineEdit;
    idEdit->setPlaceholderText("Student ID");
    QLineEdit *nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText("Student Name");
    QComboBox *statusCombo = new QComboBox;
    statusCombo->addItems({"Present", "Absent"});
    QPushButton *markButton = new QPushButton("Mark Attendance");

    formLayout->addWidget(idEdit);
    formLayout->addWidget(nameEdit);
    formLayout->addWidget(statusCombo);
    formLayout->addWidget(markButton);

    QTextEdit *recordsView = new QTextEdit;
    recordsView->setReadOnly(true);

    QPushButton *viewButton = new QPushButton("View All Records");

    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(markButton);
    mainLayout->addWidget(viewButton);
    mainLayout->addWidget(recordsView);

    window.setLayout(mainLayout);
    window.resize(600, 400);
    window.show();

    QObject::connect(markButton, &QPushButton::clicked, [&]() {
        db.insertRecord(idEdit->text(), nameEdit->text(), statusCombo->currentText());
        idEdit->clear();
        nameEdit->clear();
    });

    QObject::connect(viewButton, &QPushButton::clicked, [&]() {
        recordsView->setText(db.viewAllRecords());
    });

    return app.exec();
}
